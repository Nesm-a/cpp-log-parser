#include <iostream>
#include <map>
#include <regex>
#include <sstream>
#include <string>
#include <vector>

struct Entry { std::string level, module, message; int hour; };

// Line format: 2026-11-29 10:15:02 [WARN] net: connection slow
bool parse_line(const std::string &line, Entry &out) {
    static const std::regex re(R"(^\d{4}-\d{2}-\d{2} (\d{2}):\d{2}:\d{2} \[(\w+)\] (\w+): (.*)$)");
    std::smatch m;
    if (!std::regex_match(line, m, re)) return false;
    out = {m[2], m[3], m[4], std::stoi(m[1])};
    return true;
}

struct Report {
    std::map<std::string, int> by_level;
    std::map<std::string, int> errors_by_module;
    std::map<int, int> by_hour;
    int bad_lines = 0;
};

Report analyze(std::istream &in) {
    Report r;
    std::string line;
    while (std::getline(in, line)) {
        Entry e;
        if (!parse_line(line, e)) { if (!line.empty()) r.bad_lines++; continue; }
        r.by_level[e.level]++;
        r.by_hour[e.hour]++;
        if (e.level == "ERROR") r.errors_by_module[e.module]++;
    }
    return r;
}

#ifndef TESTING
int main() {
    Report r = analyze(std::cin);
    for (auto &[k, v] : r.by_level) std::cout << k << ": " << v << "\n";
    for (auto &[k, v] : r.errors_by_module) std::cout << "errors in " << k << ": " << v << "\n";
    std::cout << "unparsed lines: " << r.bad_lines << "\n";
}
#else
#include <cassert>
int main() {
    std::istringstream in(
        "2026-11-29 10:15:02 [INFO] db: started\n"
        "2026-11-29 10:16:40 [ERROR] net: timeout\n"
        "2026-11-29 11:01:00 [ERROR] net: reset\n"
        "garbage line\n\n"
        "2026-11-29 11:05:00 [WARN] db: slow query\n");
    Report r = analyze(in);
    assert(r.by_level["ERROR"] == 2 && r.by_level["INFO"] == 1 && r.by_level["WARN"] == 1);
    assert(r.errors_by_module["net"] == 2 && r.errors_by_module.count("db") == 0);
    assert(r.by_hour[10] == 2 && r.by_hour[11] == 2);
    assert(r.bad_lines == 1);
    Entry e;
    assert(!parse_line("2026-11-29 10:15 [INFO] x: y", e));
    std::cout << "ok\n";
}
#endif
