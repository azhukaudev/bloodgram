/* Faults that are made for the sanitizers. The mistake is here, in what a door or a library is told; the wrong access happens inside of
 * it. So a sanitizer that finds it looks into the archives too, and not only at what Blood compiles. */
#include <limits.h>
#include <pthread.h>
#include <stdint.h>
#include <stdlib.h>

int32_t rg_ctr_xor(const uint8_t *key, size_t key_len, uint8_t *state, size_t state_len, uint8_t *data, size_t len);
/* From libavutil. */
const uint32_t *av_crc_get_table(int id);
uint32_t av_crc(const uint32_t *table, uint32_t crc, const uint8_t *data, size_t len);
int av_timecode_adjust_ntsc_framenum2(int frame, int fps);

/* Goes through the bytes one by one, in the door itself. */
static void *cross(void *data) {
    static const uint8_t key[32];
    uint8_t state[33] = {[32] = 1};
    rg_ctr_xor(key, sizeof key, state, sizeof state, data, 12);
    return NULL;
}

int32_t rg_proof_fault(int32_t what) {
    if (!what) return 0;
    if (what == 4) return av_timecode_adjust_ntsc_framenum2(1, INT_MAX / 30 * 30) * 0;
    uint8_t *data = calloc(what == 5 ? 12 : 8, 1);
    if (!data) return 1;
    if (what == 2) free(data);
    if (what == 3) return (int32_t)av_crc(av_crc_get_table(0), 0, data, 12) * 0;
    if (what != 5) return cross(data) != NULL;
    pthread_t two[2];
    for (int i = 0; i < 2; i++) if (pthread_create(&two[i], NULL, cross, data)) abort();
    for (int i = 0; i < 2; i++) pthread_join(two[i], NULL);
    free(data);
    return 0;
}
