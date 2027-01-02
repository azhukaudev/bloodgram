// Expected outputs for the cases of Telegram/SourceFiles/tests/test_mtproto_aes.cpp, made by the same
// reference calls (AES_ige_encrypt, CRYPTO_ctr128_encrypt) and the same mt19937 input generator.
#include <openssl/aes.h>
#include <openssl/bn.h>
#include <openssl/evp.h>
#include <openssl/modes.h>
#include <openssl/sha.h>
#include <algorithm>
#include <cstdio>
#include <random>
#include <string>
#include <vector>
using uchar = unsigned char; using Bytes = std::vector<uchar>; using uint32 = unsigned;
Bytes Generate(int size, uint32 seed) {
  auto g = std::mt19937(seed); Bytes r(size); for (auto &b : r) b = uchar(g() & 0xFF); return r; }
std::string hex(const uchar *p, size_t n) { std::string s; char b[3]; for (size_t i=0;i<n;i++){snprintf(b,3,"%02x",p[i]);s+=b;} return s; }
std::string sha(const Bytes &d) { uchar h[32]; SHA256(d.data(), d.size(), h); return hex(h,32); }
Bytes ige(const Bytes &k, Bytes iv, const Bytes &in, int enc) {
  AES_KEY a; enc ? AES_set_encrypt_key(k.data(),256,&a) : AES_set_decrypt_key(k.data(),256,&a);
  Bytes o(in.size()); AES_ige_encrypt(in.data(), o.data(), in.size(), &a, iv.data(), enc); return o; }
void E(int size, int inPlace) { uint32 s = uint32(size)*2+inPlace;
  printf("E %d %u %s\n", size, s, sha(ige(Generate(32,s*4+1),Generate(32,s*4+2),Generate(size,s*4+3),1)).c_str()); }
void D(int size, int inPlace) { uint32 s = 0xDEC0+uint32(size)*2+inPlace;
  printf("D %d %u %s\n", size, s, sha(ige(Generate(32,s*4+1),Generate(32,s*4+2),Generate(size,s*4+3),0)).c_str()); }
Bytes RandomCounter(uint32 seed) { return Generate(16, 0xC7+seed); }
Bytes Low(uchar low) { auto r = RandomCounter(0x32); r[11]=0x7E; r[12]=r[13]=r[14]=0xFF; r[15]=low; return r; }
Bytes Full(uchar low) { Bytes r(16,0xFF); r.back()=low; return r; }
std::vector<int> Mixed(int total) { auto g = std::mt19937(0x5917); std::vector<int> r; int left=total;
  while (left>0) { int s = std::min(int(g()%5000), left); r.push_back(s); left-=s; } return r; }
void C(const Bytes &counter, const std::vector<int> &sizes, uint32 seed) {
  int total=0; for (int s:sizes) total+=s;
  auto key=Generate(32,seed*2+1), d=Generate(total,seed*2+2); AES_KEY a; AES_set_encrypt_key(key.data(),256,&a);
  Bytes iv=counter; uchar ec[16]={0}; unsigned num=0;
  CRYPTO_ctr128_encrypt(d.data(),d.data(),total,&a,iv.data(),ec,&num,(block128_f)AES_encrypt);
  std::string list; for (int s:sizes) list += (list.empty()?"":",")+std::to_string(s);
  // Bytes ecount[0..num) are already used up, so they are not part of the state.
  if (!num) std::fill(ec,ec+16,0); else std::fill(ec,ec+num,0);
  printf("C %s %u %s %s %s%s%02x\n", hex(counter.data(),16).c_str(), seed, list.c_str(), sha(d).c_str(), hex(iv.data(),16).c_str(), hex(ec,16).c_str(), num); }
int main() {
  for (int p=0;p<2;p++) { for (int b=1;b<=260;b++) { E(b*16,p); D(b*16,p); }
    for (int s: {32832,65600,131136,131152,524368}) E(s,p);
    for (int s: {32832,131136,131152,524368,1048656}) D(s,p); }
  C(RandomCounter(1),{0,5,0,0,11,0,16,0},1); C(RandomCounter(2),{1,15,7,9,3,1,12,5,14},2);
  C(RandomCounter(3),{16,32,5,11,16,48},3); C(RandomCounter(4),{1024,1023,1025,2064,7,1033,4089,128*1024+5},4);
  C(RandomCounter(5),Mixed(256*1024),5); C(RandomCounter(6),{300*1024+7},6); C(RandomCounter(6),Mixed(300*1024+7),6);
  C(Low(0xF0),{200,3,5000,77},7); C(Low(0xFF),{9,4099},8); C(Low(0xC0),{128*1024},9);
  C(Full(0xF0),{33,4096,1},10); C(Full(0xFF),{15,2,1040},11); C(Full(0xC0),{128*1024},12);
  C(RandomCounter(13),{64,131180,73,65628,57,524396,105,32860},13);
  for (int i=0;i<24;i++) { auto m=Generate(256,9000+i*3); m[0]|=0x80; m[255]|=1; auto e=Generate(256,9001+i*3), b=Generate(256,9002+i*3); b[0]&=0x7F;
    if (i==0) { e.assign(256,0); } if (i==1) { b.assign(256,0); b[255]=3; } if (i==2) { b=m; b[255]-=1; }
    BN_CTX*c=BN_CTX_new(); BIGNUM*r=BN_new(); BN_mod_exp(r,BN_bin2bn(b.data(),256,0),BN_bin2bn(e.data(),256,0),BN_bin2bn(m.data(),256,0),c);
    uchar o[256]; BN_bn2binpad(r,o,256); printf("M %s %s %s %s\n",hex(b.data(),256).c_str(),hex(e.data(),256).c_str(),hex(m.data(),256).c_str(),hex(o,256).c_str()); }
}
