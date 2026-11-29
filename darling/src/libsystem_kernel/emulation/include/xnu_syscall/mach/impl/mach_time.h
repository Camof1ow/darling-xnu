#ifndef _MACH_TIME_H
#define _MACH_TIME_H

#include <mach/mach_time.h>
#include <mach/kern_return.h>
#include <stdint.h>

kern_return_t mach_timebase_info_trap_impl(mach_timebase_info_t info);
kern_return_t mach_wait_until_impl(uint64_t deadline);

// x86sim-arm64: on arm64, mach time counts Apple silicon's 24 MHz ticks (mach_timebase_info 125/3), as XNU's does
// there, instead of nanoseconds (1/1). Code compiled for arm64 inlines that ratio: libswift_Concurrency's
// swift_dispatchEnqueueWithDeadline turned axassetsd's 3 s Task.sleep deadline into a dispatch_after_f time of 0.024x
// (3/125) the current mach time, long past, so every sleep returned at once and axassetsd spun at 125% CPU. Darling's
// own clocks stay in nanoseconds; these convert where mach time crosses into them (as x86Sim's arm64 JIT does at its
// thunks by default, X86SIM_A64_TIMEBASE in linux/arm64jit/handlers.cpp).
#if defined(__aarch64__)
#define DARLING_MACH_TIMEBASE_NUMER 125
#define DARLING_MACH_TIMEBASE_DENOM 3

static inline uint64_t darling_ns_to_mach(uint64_t ns)
{
	return (uint64_t) ((unsigned __int128) ns * DARLING_MACH_TIMEBASE_DENOM / DARLING_MACH_TIMEBASE_NUMER);
}

static inline uint64_t darling_mach_to_ns(uint64_t ticks)
{
	unsigned __int128 ns = (unsigned __int128) ticks * DARLING_MACH_TIMEBASE_NUMER / DARLING_MACH_TIMEBASE_DENOM;
	return ns > UINT64_MAX ? UINT64_MAX : (uint64_t) ns;
}
#else
#define DARLING_MACH_TIMEBASE_NUMER 1
#define DARLING_MACH_TIMEBASE_DENOM 1

static inline uint64_t darling_ns_to_mach(uint64_t ns) { return ns; }
static inline uint64_t darling_mach_to_ns(uint64_t ticks) { return ticks; }
#endif

#endif // _MACH_TIME_H
