#pragma once
#include <cstdio>
class ScopeLogger {
    const char* name_;
public:
    explicit ScopeLogger(const char* name) noexcept : name_(name) { std::printf("[ENTER] %s\n",name_); }
    ~ScopeLogger() noexcept { std::printf("[EXIT] %s\n",name_); }
    ScopeLogger(const ScopeLogger&)=delete;
    ScopeLogger& operator=(const ScopeLogger&)=delete;
};
