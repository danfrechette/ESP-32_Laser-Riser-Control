#pragma once
#include <Arduino.h>
#include <stdarg.h>

class MessageBuilder {
public:
    MessageBuilder();

    void clear();
    void add(const char* fmt, ...);
    const char* c_str() const;

private:
    static const size_t BUF_SIZE = 512;
    char buffer[BUF_SIZE];
};
