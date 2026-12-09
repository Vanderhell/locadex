#include <stdint.h>
#include <stdio.h>

#define TRACE_MAX_FUNCTIONS 512u
#define TRACE_MAX_DEPTH 32u
#define TRACE_HASH_SIZE 1024u

typedef struct {
    uintptr_t address;
    uint64_t total_cycles;
    uint32_t calls;
    uint32_t min_cycles;
    uint32_t max_cycles;
} trace_stat;

static trace_stat stats[TRACE_MAX_FUNCTIONS];
static uint16_t stat_hash[TRACE_HASH_SIZE];
static uint32_t stats_used;
static uintptr_t active_fn[TRACE_MAX_DEPTH];
static trace_stat *active_stat[TRACE_MAX_DEPTH];
static uint32_t active_start[TRACE_MAX_DEPTH];
static uint32_t depth;
static uint32_t skipped_depth;
static uint32_t dropped;

static __attribute__((no_instrument_function)) uint32_t read_ccount(void) {
    uint32_t value;
    __asm__ volatile("rsr.ccount %0" : "=a"(value));
    return value;
}

static __attribute__((no_instrument_function)) trace_stat *find_stat(uintptr_t fn) {
    uint32_t bucket = (uint32_t)((fn >> 2) & (TRACE_HASH_SIZE - 1u));
    for (uint32_t probe = 0u; probe < TRACE_HASH_SIZE; ++probe) {
        const uint16_t stored = stat_hash[bucket];
        if (stored == 0u) {
            if (stats_used >= TRACE_MAX_FUNCTIONS) { ++dropped; return NULL; }
            const uint32_t index = stats_used++;
            stats[index].address = fn;
            stats[index].min_cycles = UINT32_MAX;
            stat_hash[bucket] = (uint16_t)(index + 1u);
            return &stats[index];
        }
        trace_stat *stat = &stats[(uint32_t)stored - 1u];
        if (stat->address == fn) return stat;
        bucket = (bucket + 1u) & (TRACE_HASH_SIZE - 1u);
    }
    ++dropped;
    return NULL;
}

void __attribute__((no_instrument_function)) __cyg_profile_func_enter(void *fn, void *caller) {
    (void)caller;
    if (skipped_depth != 0u) { ++skipped_depth; return; }
    if (depth >= TRACE_MAX_DEPTH) { ++dropped; skipped_depth = 1u; return; }
    active_fn[depth] = (uintptr_t)fn;
    active_stat[depth] = find_stat((uintptr_t)fn);
    active_start[depth] = read_ccount();
    ++depth;
}

void __attribute__((no_instrument_function)) __cyg_profile_func_exit(void *fn, void *caller) {
    (void)caller;
    const uint32_t end = read_ccount();
    if (skipped_depth != 0u) { --skipped_depth; return; }
    if (depth == 0u) { ++dropped; return; }
    --depth;
    const uint32_t elapsed = end - active_start[depth];
    if (active_fn[depth] != (uintptr_t)fn) { ++dropped; return; }
    trace_stat *stat = active_stat[depth];
    if (stat == NULL) return;
    stat->total_cycles += elapsed;
    ++stat->calls;
    if (elapsed < stat->min_cycles) stat->min_cycles = elapsed;
    if (elapsed > stat->max_cycles) stat->max_cycles = elapsed;
}

void __attribute__((no_instrument_function)) hw_trace_dump(void) {
    uint32_t entries = 0u;
    for (uint32_t i = 0u; i < stats_used; ++i) {
        const trace_stat *s = &stats[i];
        if (s->address == 0u || s->calls == 0u) continue;
        ++entries;
        printf("TRACE|%08lx|calls=%lu|mean=%llu|min=%lu|max=%lu\n",
               (unsigned long)s->address,
               (unsigned long)s->calls,
               (unsigned long long)(s->total_cycles / s->calls),
               (unsigned long)s->min_cycles,
               (unsigned long)s->max_cycles);
    }
    printf("TRACE_SUMMARY|functions=%lu|dropped=%lu\n",
           (unsigned long)entries, (unsigned long)dropped);
}
