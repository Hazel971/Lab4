#include "solver.h"

/* A complete second pass hits exactly when the working set fits. */
static int fits(int count, uint32_t stride)
{
    cache_flush();
    for (int i = 0; i < count; ++i)
        cache_load(i * stride);
    for (int i = 0; i < count; ++i)
        if (!cache_load(i * stride))
            return 0;
    return 1;
}

void solve(void)
{
    int b = 0, s = 0, ways = 1;
    cache_flush();
    cache_load(0);
    while (cache_load(1u << b))
        ++b;

    uint32_t stride = 1u << (b + 9);
    while (fits(ways + 1, stride))
        ++ways;
    while (fits(ways + 1, 1u << (b + s)))
        ++s;

    cache_flush();
    cache_store(0);
    int allocate = cache_load(0);
    int policy = POLICY_LRU;
    if (ways > 1) {
        /* Look for variation in the fate of the oldest, freshly touched line. */
        int hit = 0, miss = 0;
        for (int trial = 0; trial < 64 * ways; ++trial) {
            cache_flush();
            for (int i = 0; i < ways; ++i)
                cache_load(i * stride);
            cache_load(0);
            cache_load(ways * stride);
            if (cache_load(0)) hit = 1;
            else miss = 1;
            if (hit && miss) break;
        }
        policy = hit && miss ? POLICY_RANDOM : (hit ? POLICY_LRU : POLICY_FIFO);
    }
    report(b, s, ways, policy, allocate);
}

