/*
 * Cache Lab Bonus: infer the geometry and replacement behavior from hit bits.
 */
#include "solver.h"


static int batch_fits(uint32_t stride, int blocks)
{
    cache_flush();
    for (int i = 0; i < blocks; ++i)
        cache_load((uint32_t)i * stride);

    for (int i = 0; i < blocks; ++i)
        if (!cache_load((uint32_t)i * stride))
            return 0;
    return 1;
}

static int replacement_policy(uint32_t stride, int ways)
{
    int candidate = POLICY_LRU;

    for (int trial = 0; trial < 48; ++trial) {
        cache_flush();
        for (int i = 0; i < ways; ++i)
            cache_load((uint32_t)i * stride);

        cache_load(0);
        cache_load((uint32_t)ways * stride);

        int victim = 0;
        while (victim < ways && cache_load((uint32_t)victim * stride))
            ++victim;

        if (victim > 1)
            return POLICY_RANDOM;

        int observed = victim == 0 ? POLICY_FIFO : POLICY_LRU;
        if (trial && candidate != observed)
            return POLICY_RANDOM;
        candidate = observed;
    }
    return candidate;
}

void solve(void)
{
    int b = 0;
    cache_flush();
    cache_load(0);
    while (b < 7 && cache_load(UINT32_C(1) << b))
        ++b;

    uint32_t stride = UINT32_C(1) << (b + 9);
    int ways = 1;
    while (ways < 16 && batch_fits(stride, ways + 1))
        ++ways;

    int s = 1;
    while (s < 9 && batch_fits(UINT32_C(1) << (b + s), ways + 1))
        ++s;
    stride = UINT32_C(1) << (b + s);

    int policy = ways == 1 ? POLICY_LRU : replacement_policy(stride, ways);
    cache_flush();
    cache_store(0);
    int write_allocate = cache_load(0);

    report(b, s, ways, policy, write_allocate);
}
