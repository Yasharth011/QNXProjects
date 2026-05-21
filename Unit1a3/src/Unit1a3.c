#include <stdio.h>
#include <sys/neutrino.h>
#include <sys/syspage.h>
#include <inttypes.h>

int main(void) {
    // 1. Get Number of CPUs
    // The global pointer _syspage_ptr gives access to the system page
    unsigned int num_cpus = _syspage_ptr->num_cpu;
    printf("Number of CPUs: %d\n", num_cpus);

    // 2. Get Clock Resolution (Tick Size)
    // ClockPeriod gets the base timing resolution of the system
    struct _clockperiod clk_per;
    if (ClockPeriod(CLOCK_REALTIME, NULL, &clk_per, 0) == -1) {
        perror("ClockPeriod failed");
    } else {
        // clk_per.nsec is the tick size in nanoseconds
    	printf("Tick Size: %"PRIu64" ns (%.2f ms)\n",
    	       (uint64_t)clk_per.nsec,  // Cast to 64-bit to match PRIu64
    	       (double)clk_per.nsec / 1000000.0);
    }

    // 3. Get High-Resolution Clock Frequency
    // (Cycles per second for ClockCycles())
    uint64_t cycles_sec = SYSPAGE_ENTRY(qtime)->cycles_per_sec;
    printf("Clock Resolution (Cycles/sec): %" PRIu64 "\n",cycles_sec);

    return 0;
}
