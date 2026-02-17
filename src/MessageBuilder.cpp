#include "MessageBuilder.h"

MessageBuilder::MessageBuilder() {
    clear();
}

void MessageBuilder::clear() {
    buffer[0] = '\0';
}

void MessageBuilder::add(const char* fmt, ...) {
    size_t len = strlen(buffer);
    if (len >= BUF_SIZE - 1) return;

    va_list args;
    va_start(args, fmt);
    vsnprintf(buffer + len, BUF_SIZE - len, fmt, args);
    va_end(args);
}

const char* MessageBuilder::c_str() const {
    return buffer;
}
