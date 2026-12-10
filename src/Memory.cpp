#include "Memory.h"
#include <atomic>
#include <cstdlib>
#include <new>

// The counters are atomic because the GUI runs the engine on a background thread while the
// window thread may allocate too. Relaxed ordering is enough: they are only statistics.
namespace {
    std::atomic<size_t> g_current{0}, g_peak{0};
    constexpr size_t HEADER = 16;          // keeps 16-byte alignment, stores the block size
}

namespace memtrack {
    size_t current()   { return g_current.load(std::memory_order_relaxed); }
    size_t peak()      { return g_peak.load(std::memory_order_relaxed); }
    void   resetPeak() { g_peak.store(g_current.load(std::memory_order_relaxed), std::memory_order_relaxed); }
}

// Define SD1_NO_HEAP_TRACKING to build without replacing operator new/delete
// (the memory columns of the report then show 0).
#ifndef SD1_NO_HEAP_TRACKING

void* operator new(size_t n) {
    void* raw = std::malloc(n + HEADER);
    if (!raw) throw std::bad_alloc();
    *static_cast<size_t*>(raw) = n;
    const size_t now = g_current.fetch_add(n, std::memory_order_relaxed) + n;
    size_t peak = g_peak.load(std::memory_order_relaxed);
    while (now > peak && !g_peak.compare_exchange_weak(peak, now, std::memory_order_relaxed)) {}
    return static_cast<char*>(raw) + HEADER;
}

void operator delete(void* p) noexcept {
    if (!p) return;
    void* raw = static_cast<char*>(p) - HEADER;
    g_current.fetch_sub(*static_cast<size_t*>(raw), std::memory_order_relaxed);
    std::free(raw);
}

void operator delete(void* p, size_t) noexcept { operator delete(p); }

#endif // SD1_NO_HEAP_TRACKING
