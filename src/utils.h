#pragma once
#include <string>
#include <vector>

// Trim leading/trailing whitespace.
std::string trim(const std::string& s);

// Split a string by a delimiter.
std::vector<std::string> split(const std::string& s, char delim);

// Format a number of kilobytes as "X.X GB" / "X.X MB" etc.
std::string format_kb(long kb);

// One process's line from /proc/[pid]/stat.
struct ProcStat {
    int         pid   = 0;
    std::string name;
    long long   ticks = 0;  // utime + stime: CPU time since the process started, in clock ticks
};

// Parses a /proc/[pid]/stat line. The name is in parentheses and may itself contain spaces
// or ')', so the fields are read after the LAST ')'. Returns false for a malformed line.
bool parse_proc_stat_line(const std::string& line, ProcStat& out);

// CPU% of one process over one sample interval, top-style: 100% is one full core, so the
// maximum is 100 * num_cpus. `tick_delta` is the process's CPU ticks during the interval and
// `total_delta` is the interval's ticks summed over all CPUs (the aggregate "cpu" line of /proc/stat).
double process_cpu_pct(long long tick_delta, long long total_delta, int num_cpus);
