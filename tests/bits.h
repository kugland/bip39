#include "../src/bits.h"

#include <stdint.h>
#include <string.h>
#include <CUnit/Basic.h>
#include <sodium.h>

/* Reference implementations, reading/writing bits MSB-first one at a time */
static int
ref_bit_get(const uint8_t *buf, int pos)
{
    return (buf[pos >> 3] >> (7 - (pos & 7))) & 1;
}

static void
ref_bit_set(uint8_t *buf, int pos, int bit)
{
    buf[pos >> 3] &= ~(1 << (7 - (pos & 7)));
    buf[pos >> 3] |= (bit & 1) << (7 - (pos & 7));
}

void
test__bits(void)
{
    CU_ASSERT_NOT_EQUAL_FATAL(sodium_init(), -1);

    {
        /* Single-bit reads of alternating patterns, including the last bit */
        uint8_t buf[8];
        memset(buf, 0x55, sizeof(buf));
        for (int i = 0; i < 64; i++)
            CU_ASSERT_EQUAL(bits_get(i, 1, buf), (uintmax_t)(i & 1));

        memset(buf, 0xaa, sizeof(buf));
        for (int i = 0; i < 64; i++)
            CU_ASSERT_EQUAL(bits_get(i, 1, buf), (uintmax_t) !(i & 1));
    }

    {
        /* Setting bits one by one fills the buffer MSB-first */
        uint8_t buf[8] = { 0 };
        uint8_t expect[8] = { 0 };
        for (int i = 0; i < 64; i++) {
            bits_set(i, 1, buf, 1);
            ref_bit_set(expect, i, 1);
            CU_ASSERT_EQUAL(memcmp(buf, expect, sizeof(buf)), 0);
        }
        for (int i = 0; i < 64; i++) {
            bits_set(i, 1, buf, 0);
            ref_bit_set(expect, i, 0);
            CU_ASSERT_EQUAL(memcmp(buf, expect, sizeof(buf)), 0);
        }
    }

    {
        /* Random values: every (start, count) pair with start + count <= 64,
           including count == 64. bits_set must write exactly the requested
           bits and leave the rest of the buffer untouched; bits_get must read
           back the same value. */
        for (int iter = 0; iter < 16; iter++) {
            for (int start = 0; start <= 64; start++) {
                for (int count = 0; start + count <= 64; count++) {
                    uint64_t value;
                    uint8_t buf[8], before[8];
                    randombytes_buf(&value, sizeof(value));
                    randombytes_buf(buf, sizeof(buf));
                    memcpy(before, buf, sizeof(buf));

                    bits_set(start, count, buf, value);

                    const uint64_t mask
                        = count == 64 ? UINT64_MAX : (1ULL << count) - 1;
                    CU_ASSERT_EQUAL(bits_get(start, count, buf), value & mask);

                    for (int i = 0; i < 64; i++) {
                        int expect;
                        if (i < start || i >= start + count)
                            expect = ref_bit_get(before, i);
                        else
                            expect = (value >> (start + count - 1 - i)) & 1;
                        CU_ASSERT_EQUAL(ref_bit_get(buf, i), expect);
                    }
                }
            }
        }
    }
}
