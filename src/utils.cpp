#include "utils.h"
#include <algorithm>
#include <cctype>
#include <sstream>
#include <stdexcept>

std::string trim(const std::string& s) {
    size_t start = 0;
    while (start < s.size() && std::isspace((unsigned char)s[start]))
        ++start;
    size_t end = s.size();
    while (end > start && std::isspace((unsigned char)s[end - 1]))
        --end;
    return s.substr(start, end - start);
}

std::vector<std::string> split(const std::string& s, char delim) {
    std::vector<std::string> tokens;
    std::istringstream ss(s);
    std::string token;
    while (std::getline(ss, token, delim))
        if (!token.empty()) tokens.push_back(token);
    return tokens;
}

std::string format_kb(long kb) {
    if (kb >= 1024L * 1024L) {
        long gb_int  = kb / 1024 / 1024;
        long gb_frac = (kb / 1024 % 1024) * 10 / 1024;
        return std::to_string(gb_int) + "." + std::to_string(gb_frac) + " GB";
    }
    if (kb >= 1024) {
        long mb_int  = kb / 1024;
        long mb_frac = (kb % 1024) * 10 / 1024;
        return std::to_string(mb_int) + "." + std::to_string(mb_frac) + " MB";
    }
    return std::to_string(kb) + " KB";
}
bool parse_proc_stat_line(const std::string& line, ProcStat& out) {
    auto open  = line.find('(');
    auto close = line.rfind(')');
    if (open == std::string::npos || close == std::string::npos || close < open ||
        close + 2 > line.size()) {
        return false;
    }
    try {
        out.pid  = std::stoi(line.substr(0, open));
        out.name = line.substr(open + 1, close - open - 1);

        // After ") ": state(0) ppid(1) pgrp(2) session(3) tty_nr(4) tpgid(5) flags(6)
        // minflt(7) cminflt(8) majflt(9) cmajflt(10) utime(11) stime(12)
        std::istringstream ss(line.substr(close + 2));
        std::vector<std::string> fields;
        std::string field;
        while (fields.size() < 13 && ss >> field) fields.push_back(field);
        if (fields.size() < 13) return false;
        out.ticks = std::stoll(fields[11]) + std::stoll(fields[12]);
    } catch (const std::exception&) {
        return false;
    }
    return true;
}

double process_cpu_pct(long long tick_delta, long long total_delta, int num_cpus) {
    if (total_delta <= 0 || tick_delta <= 0 || num_cpus <= 0) return 0.0;
    double pct = static_cast<double>(tick_delta) / static_cast<double>(total_delta) * 100.0 * num_cpus;
    return std::min(pct, 100.0 * num_cpus);
}
