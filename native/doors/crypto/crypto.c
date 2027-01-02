/* The C functions behind pkg/native/crypto. 0 is success and -1 failure, unless a comment says more.
 * Built against the pinned OpenSSL by native/build.sh, never by Blood. */
#include <limits.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include <openssl/aes.h>
#include <openssl/bio.h>
#include <openssl/bn.h>
#include <openssl/core_names.h>
#include <openssl/crypto.h>
#include <openssl/evp.h>
#include <openssl/hmac.h>
#include <openssl/kdf.h>
#include <openssl/modes.h>
#include <openssl/params.h>
#include <openssl/pem.h>
#include <openssl/rsa.h>
#include <openssl/sha.h>

enum { BLOCK = 16, CHUNK = 64 * BLOCK, EVP_MAX = 1 << 30 };

/* OpenSSL's own atexit handler frees its state while other threads may still use it (main.cpp:15). */
__attribute__((constructor)) static void no_atexit(void) {
    OPENSSL_init_crypto(OPENSSL_INIT_NO_ATEXIT, NULL);
}

static void xor_n(uint8_t *to, const uint8_t *a, const uint8_t *b, size_t n) {
    for (size_t i = 0; i != n; ++i) to[i] = a[i] ^ b[i];
}

/* c[i] = E(p[i] ^ c[i-1]) ^ p[i-1], done as CBC over p[i] ^ p[i-2], then xor p[i-1].
 * Same trick as EncryptIgeBlocks in mtproto_auth_key.cpp. `iv` is c[-1] | p[-1]. */
int32_t rg_ige_encrypt(const uint8_t *key, size_t key_len, const uint8_t *iv, size_t iv_len,
                       uint8_t *data, size_t len) {
    if (key_len != 32 || iv_len != 32 || (len % BLOCK)) return -1;
    uint8_t two_back[CHUNK + 2 * BLOCK]; /* p[-2] | p[-1] | chunk */
    uint8_t work[CHUNK];
    uint8_t *one_back = two_back + BLOCK, *chunk = one_back + BLOCK;
    memset(two_back, 0, BLOCK);
    memcpy(one_back, iv + BLOCK, BLOCK);
    EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();
    int32_t rc = -1;
    if (!ctx || EVP_EncryptInit_ex(ctx, EVP_aes_256_cbc(), NULL, key, iv) != 1
        || EVP_CIPHER_CTX_set_padding(ctx, 0) != 1) goto done;
    for (size_t at = 0; at < len;) {
        size_t n = len - at < CHUNK ? len - at : CHUNK;
        int written = 0;
        memcpy(chunk, data + at, n);
        xor_n(work, chunk, two_back, n);
        if (EVP_EncryptUpdate(ctx, work, &written, work, (int)n) != 1 || written != (int)n) goto done;
        xor_n(data + at, work, one_back, n);
        memmove(two_back, two_back + n, 2 * BLOCK);
        at += n;
    }
    rc = 0;
done:
    EVP_CIPHER_CTX_free(ctx);
    OPENSSL_cleanse(two_back, sizeof two_back);
    OPENSSL_cleanse(work, sizeof work);
    return rc;
}

/* p[i] = D(c[i] ^ p[i-1]) ^ c[i-1]. Serial by nature. */
int32_t rg_ige_decrypt(const uint8_t *key, size_t key_len, const uint8_t *iv, size_t iv_len,
                       uint8_t *data, size_t len) {
    if (key_len != 32 || iv_len != 32 || (len % BLOCK)) return -1;
    uint8_t prev_c[BLOCK], prev_p[BLOCK], c[BLOCK], b[BLOCK] = {0};
    memcpy(prev_c, iv, BLOCK);
    memcpy(prev_p, iv + BLOCK, BLOCK);
    int32_t rc = -1;
    EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();
    if (!ctx || EVP_DecryptInit_ex(ctx, EVP_aes_256_ecb(), NULL, key, NULL) != 1
        || EVP_CIPHER_CTX_set_padding(ctx, 0) != 1) goto done;
    for (size_t at = 0; at < len; at += BLOCK) {
        int written = 0;
        memcpy(c, data + at, BLOCK);
        xor_n(b, c, prev_p, BLOCK);
        if (EVP_DecryptUpdate(ctx, b, &written, b, BLOCK) != 1 || written != BLOCK) goto done;
        xor_n(prev_p, b, prev_c, BLOCK);
        memcpy(data + at, prev_p, BLOCK);
        memcpy(prev_c, c, BLOCK);
    }
    rc = 0;
done:
    EVP_CIPHER_CTX_free(ctx);
    OPENSSL_cleanse(prev_p, BLOCK);
    OPENSSL_cleanse(b, BLOCK);
    return rc;
}

/* state = ivec[16] | ecount[16] | num (one byte), the same meaning as MTP::CTRState. */
int32_t rg_ctr_xor(const uint8_t *key, size_t key_len, uint8_t *state, size_t state_len,
                   uint8_t *data, size_t len) {
    if (key_len != 32 || state_len != 33 || state[32] >= BLOCK) return -1;
    unsigned int num = state[32];
    for (; len && num; ++data, --len) { *data ^= state[BLOCK + num]; num = (num + 1) % BLOCK; }
    /* As EncryptCtrBlocks: whole blocks go through EVP, the only path with the AES instructions. */
    if (len >= BLOCK) {
        EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();
        int good = ctx && EVP_EncryptInit_ex(ctx, EVP_aes_256_ctr(), NULL, key, state) == 1;
        while (good && len >= BLOCK) {
            size_t n = (len < EVP_MAX ? len : EVP_MAX) / BLOCK * BLOCK;
            int written = 0;
            good = EVP_EncryptUpdate(ctx, data, &written, data, (int)n) == 1 && written == (int)n;
            uint64_t add = n / BLOCK;
            for (int i = BLOCK - 1; i >= 0 && add; --i) { add += state[i]; state[i] = (uint8_t)add; add >>= 8; }
            data += n;
            len -= n;
        }
        EVP_CIPHER_CTX_free(ctx);
        if (!good) return -1;
    }
    if (len) {
        AES_KEY ks;
        if (AES_set_encrypt_key(key, 256, &ks) != 0) return -1;
        CRYPTO_ctr128_encrypt(data, data, len, &ks, state, state + BLOCK, &num, (block128_f)AES_encrypt);
        OPENSSL_cleanse(&ks, sizeof ks);
    }
    state[32] = (uint8_t)num;
    return 0;
}

int32_t rg_cbc(const uint8_t *key, size_t key_len, const uint8_t *iv, size_t iv_len,
               uint32_t encrypt, uint8_t *data, size_t len) {
    if (key_len != 32 || iv_len != 16 || (len % BLOCK) || len > INT_MAX) return -1;
    EVP_CIPHER_CTX *ctx = EVP_CIPHER_CTX_new();
    int written = 0;
    int good = ctx && EVP_CipherInit_ex(ctx, EVP_aes_256_cbc(), NULL, key, iv, encrypt ? 1 : 0) == 1
        && EVP_CIPHER_CTX_set_padding(ctx, 0) == 1
        && EVP_CipherUpdate(ctx, data, &written, data, (int)len) == 1 && written == (int)len;
    EVP_CIPHER_CTX_free(ctx);
    return good ? 0 : -1;
}

int32_t rg_sha1(const uint8_t *d, size_t n, uint8_t *out, size_t out_len) {
    return out_len == SHA_DIGEST_LENGTH && SHA1(d, n, out) ? 0 : -1;
}
int32_t rg_sha256(const uint8_t *d, size_t n, uint8_t *out, size_t out_len) {
    return out_len == SHA256_DIGEST_LENGTH && SHA256(d, n, out) ? 0 : -1;
}
int32_t rg_sha512(const uint8_t *d, size_t n, uint8_t *out, size_t out_len) {
    return out_len == SHA512_DIGEST_LENGTH && SHA512(d, n, out) ? 0 : -1;
}
int32_t rg_hmac_sha256(const uint8_t *key, size_t key_len, const uint8_t *d, size_t n,
                       uint8_t *out, size_t out_len) {
    unsigned int len = SHA256_DIGEST_LENGTH;
    if (out_len != SHA256_DIGEST_LENGTH || key_len > INT_MAX) return -1;
    return HMAC(EVP_sha256(), key, (int)key_len, d, n, out, &len) ? 0 : -1;
}

int32_t rg_pbkdf2(const uint8_t *pw, size_t pw_len, const uint8_t *salt, size_t salt_len,
                  uint32_t iterations, uint32_t sha512, uint8_t *out, size_t out_len) {
    if (!iterations || iterations > INT_MAX || pw_len > INT_MAX || salt_len > INT_MAX || out_len > INT_MAX) return -1;
    return PKCS5_PBKDF2_HMAC((const char *)pw, (int)pw_len, salt, (int)salt_len, (int)iterations,
                             sha512 ? EVP_sha512() : EVP_sha1(), (int)out_len, out) == 1 ? 0 : -1;
}

/* One thread, as CreatePasscodeKey. */
int32_t rg_argon2id(const uint8_t *pw, size_t pw_len, const uint8_t *salt, size_t salt_len,
                    uint32_t memory_kib, uint32_t time, uint32_t lanes, uint8_t *out, size_t out_len) {
    EVP_KDF *kdf = EVP_KDF_fetch(NULL, "ARGON2ID", NULL);
    EVP_KDF_CTX *ctx = kdf ? EVP_KDF_CTX_new(kdf) : NULL;
    uint32_t threads = 1;
    OSSL_PARAM params[] = {
        OSSL_PARAM_construct_octet_string(OSSL_KDF_PARAM_PASSWORD, (void *)pw, pw_len),
        OSSL_PARAM_construct_octet_string(OSSL_KDF_PARAM_SALT, (void *)salt, salt_len),
        OSSL_PARAM_construct_uint32(OSSL_KDF_PARAM_ARGON2_MEMCOST, &memory_kib),
        OSSL_PARAM_construct_uint32(OSSL_KDF_PARAM_ITER, &time),
        OSSL_PARAM_construct_uint32(OSSL_KDF_PARAM_ARGON2_LANES, &lanes),
        OSSL_PARAM_construct_uint32(OSSL_KDF_PARAM_THREADS, &threads),
        OSSL_PARAM_construct_end(),
    };
    int good = ctx && EVP_KDF_derive(ctx, out, out_len, params) == 1;
    EVP_KDF_CTX_free(ctx);
    EVP_KDF_free(kdf);
    return good ? 0 : -1;
}

int32_t rg_scrypt(const uint8_t *pw, size_t pw_len, const uint8_t *salt, size_t salt_len,
                  uint64_t n, uint64_t r, uint64_t p, uint64_t max_mem, uint8_t *out, size_t out_len) {
    return EVP_PBE_scrypt((const char *)pw, pw_len, salt, salt_len, n, r, p, max_mem, out, out_len) == 1 ? 0 : -1;
}

/* A number from big-endian bytes, or NULL. */
static BIGNUM *num(const uint8_t *d, size_t n) {
    return n > INT_MAX ? NULL : BN_bin2bn(d, (int)n, NULL);
}

/* out = base ^ power mod m, left padded. Constant time in `power`: every power here is a secret. */
static int power_mod(const BIGNUM *base, const BIGNUM *power, const BIGNUM *m, BN_CTX *ctx, uint8_t *out, size_t out_len) {
    BIGNUM *r = BN_new();
    int good = r && BN_is_odd(m) && out_len <= INT_MAX
        && BN_mod_exp_mont_consttime(r, base, power, m, ctx, NULL)
        && BN_bn2binpad(r, out, (int)out_len) == (int)out_len;
    BN_clear_free(r);
    return good;
}

int32_t rg_mod_exp(const uint8_t *base, size_t base_len, const uint8_t *power, size_t power_len,
                   const uint8_t *m, size_t m_len, uint8_t *out, size_t out_len) {
    BN_CTX *ctx = BN_CTX_new();
    BIGNUM *b = num(base, base_len), *e = num(power, power_len), *n = num(m, m_len);
    int good = ctx && b && e && n && power_mod(b, e, n, ctx, out, out_len);
    BN_clear_free(b); BN_clear_free(e); BN_clear_free(n);
    BN_CTX_free(ctx);
    return good ? 0 : -1;
}

/* out = (b - k * g_x) mod p: `g_b` of ComputeCheck in core_cloud_password.cpp. */
int32_t rg_srp_base(const uint8_t *b, size_t b_len, const uint8_t *k, size_t k_len,
                    const uint8_t *g_x, size_t g_x_len, const uint8_t *p, size_t p_len,
                    uint8_t *out, size_t out_len) {
    BN_CTX *ctx = BN_CTX_new();
    BIGNUM *vb = num(b, b_len), *vk = num(k, k_len), *vg = num(g_x, g_x_len), *vp = num(p, p_len), *r = BN_new();
    int good = ctx && vb && vk && vg && vp && r && !BN_is_zero(vp) && out_len <= INT_MAX
        && BN_mod_mul(r, vk, vg, vp, ctx) && BN_mod_sub(r, vb, r, vp, ctx)
        && BN_bn2binpad(r, out, (int)out_len) == (int)out_len;
    BN_clear_free(vb); BN_clear_free(vk); BN_clear_free(vg); BN_clear_free(vp); BN_clear_free(r);
    BN_CTX_free(ctx);
    return good ? 0 : -1;
}

/* out = g_b ^ (a + u * x) mod p: `S` of ComputeCheck. */
int32_t rg_srp_secret(const uint8_t *g_b, size_t g_b_len, const uint8_t *a, size_t a_len,
                      const uint8_t *u, size_t u_len, const uint8_t *x, size_t x_len,
                      const uint8_t *p, size_t p_len, uint8_t *out, size_t out_len) {
    BN_CTX *ctx = BN_CTX_new();
    BIGNUM *vg = num(g_b, g_b_len), *va = num(a, a_len), *vu = num(u, u_len), *vx = num(x, x_len);
    BIGNUM *vp = num(p, p_len), *e = BN_new();
    int good = ctx && vg && va && vu && vx && vp && e
        && BN_mul(e, vu, vx, ctx) && BN_add(e, va, e) && power_mod(vg, e, vp, ctx, out, out_len);
    BN_clear_free(vg); BN_clear_free(va); BN_clear_free(vu); BN_clear_free(vx); BN_clear_free(vp); BN_clear_free(e);
    BN_CTX_free(ctx);
    return good ? 0 : -1;
}

/* 1 prime, 0 not prime, -1 error. 64 rounds, as BigNum::isPrime. */
int32_t rg_is_prime(const uint8_t *p, size_t n) {
    BN_CTX *ctx = BN_CTX_new();
    BIGNUM *b = num(p, n);
    int r = ctx && b ? BN_is_prime_ex(b, 64, ctx, NULL) : -1;
    BN_free(b);
    BN_CTX_free(ctx);
    return r;
}

/* The public half of an X25519 key pair. The original lets OpenSSL draw the 32 secret bytes. */
int32_t rg_x25519_public(const uint8_t *secret, size_t secret_len, uint8_t *out, size_t out_len) {
    if (secret_len != 32 || out_len != 32) return -1;
    EVP_PKEY *key = EVP_PKEY_new_raw_private_key(EVP_PKEY_X25519, NULL, secret, secret_len);
    size_t len = out_len;
    int good = key && EVP_PKEY_get_raw_public_key(key, out, &len) == 1 && len == 32;
    EVP_PKEY_free(key);
    return good ? 0 : -1;
}

/* Reads "BEGIN RSA PUBLIC KEY", or "BEGIN PUBLIC KEY" with `spki`. Writes n, then e, without leading
 * zeros, and returns len(n) << 32 | len(e), or -1. */
int64_t rg_rsa_read_pem(const uint8_t *pem, size_t len, uint32_t spki, uint8_t *out, size_t out_len) {
    BIO *bio = len > INT_MAX ? NULL : BIO_new_mem_buf(pem, (int)len);
    RSA *rsa = !bio ? NULL
        : spki ? PEM_read_bio_RSA_PUBKEY(bio, NULL, NULL, NULL)
        : PEM_read_bio_RSAPublicKey(bio, NULL, NULL, NULL);
    const BIGNUM *n = NULL, *e = NULL;
    int64_t rc = -1;
    if (rsa) {
        RSA_get0_key(rsa, &n, &e, NULL);
        size_t n_len = (size_t)BN_num_bytes(n), e_len = (size_t)BN_num_bytes(e);
        if (n_len + e_len <= out_len) {
            BN_bn2bin(n, out);
            BN_bn2bin(e, out + n_len);
            rc = (int64_t)n_len << 32 | (int64_t)e_len;
        }
    }
    RSA_free(rsa);
    BIO_free(bio);
    return rc;
}

/* The public key on 256 bytes without padding: RSA_public_decrypt with `decrypt`, else RSA_public_encrypt. */
int32_t rg_rsa_raw(const uint8_t *n, size_t n_len, const uint8_t *e, size_t e_len, uint32_t decrypt,
                   const uint8_t *in, size_t in_len, uint8_t *out, size_t out_len) {
    if (in_len != 256 || out_len != 256) return -1;
    RSA *rsa = RSA_new();
    BIGNUM *vn = num(n, n_len), *ve = num(e, e_len);
    if (!rsa || !vn || !ve || RSA_set0_key(rsa, vn, ve, NULL) != 1) {
        BN_free(vn); BN_free(ve); RSA_free(rsa);
        return -1;
    }
    int r = -1;
    if (RSA_size(rsa) == 256) {
        r = decrypt ? RSA_public_decrypt(256, in, out, rsa, RSA_NO_PADDING)
                    : RSA_public_encrypt(256, in, out, rsa, RSA_NO_PADDING);
    }
    RSA_free(rsa);
    return r == 256 ? 0 : -1;
}
