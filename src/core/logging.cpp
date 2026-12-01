/*
    logging.cpp is a part of spiral by techhog.

    Copyright (c) 2026 techhog
    https://github.com/TechHog8984/spiral
    See the GPLv3 LICENSE file.
*/

#include "core/logging.hpp"

#include <cstring>
#include <string>

namespace spiral::logging {

static std::vector<Log> log_list;

std::vector<Log> &getLogList() {
    return log_list;
}

void print(const std::string &content) {
    fprintf(stdout, "[spiral] ");
    fwrite(content.c_str(), content.size(), 1, stdout);

    char *buffer = static_cast<char *>(malloc(content.size()));
    if (buffer)
        memcpy(buffer, content.data(), content.size());
    else
        return;

    log_list.push_back({.content = buffer, .len = content.size()});
    return;
}

void cleanup() {
    for (const auto &log : log_list)
        free(log.content);
}

}  // namespace spiral::logging
