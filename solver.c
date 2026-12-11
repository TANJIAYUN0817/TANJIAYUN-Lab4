/*
 * solver.c - Starter for Cache Lab Bonus.
 * solve() is called once per mystery cache. See solver.h and README.md.
 */
#include "solver.h"

void solve(void)
{
    int b = 0;
    int s = 0;
    int E = 0;
    int policy = POLICY_LRU;
    int write_allocate = 1;

    int capacity[11];
    int t, i, j;
    int low, high, mid;
    int hit;
    int rounds = 256;
    int policy_hits = 0;

    uint32_t stride;
    cache_flush();
    cache_load(0);

    while (b < 31 && cache_load(1u << b)) {
        b++;
    }

    for (t = 0; t <= 10; t++) {

        stride = 1u << (b + t);

        low = 0;
        high = (t == 0) ? 8193 : capacity[t - 1] + 1;

        while (low + 1 < high) {
            mid = low + (high - low) / 2;

            cache_flush();

            for (i = 0; i < mid; i++) {
                cache_load((uint32_t)i * stride);
            }

            hit = 1;

            for (i = 0; i < mid; i++) {
                if (!cache_load((uint32_t)i * stride)) {
                    hit = 0;
                    break;
                }
            }

            if (hit) {
                low = mid;
            } else {
                high = mid;
            }
        }

        capacity[t] = low;
    }
    for (t = 1; t <= 9; t++) {
        if (capacity[t] == capacity[t + 1]) {
            s = t;
            E = capacity[t];
            break;
        }
    }

    cache_flush();
    cache_store(0);
    write_allocate = cache_load(0);

    if (E > 1) {
        stride = 1u << (b + s);

        for (i = 0; i < rounds; i++) {
            cache_flush();

            for (j = 0; j < E; j++) {
                cache_load((uint32_t)j * stride);
            }

            cache_load(0);

            cache_load((uint32_t)E * stride);

            policy_hits += cache_load(0);
        }

        if (policy_hits == rounds) {
            policy = POLICY_LRU;
        } else if (policy_hits == 0) {
            policy = POLICY_FIFO;
        } else {
            policy = POLICY_RANDOM;
        }
    }

    report(b, s, E, policy, write_allocate);
}
