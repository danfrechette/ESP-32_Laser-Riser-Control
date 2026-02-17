#ifndef DEBUGLOGGER_H
#define DEBUGLOGGER_H
    #include <Arduino.h>

    enum class ANSIColor {
        RESET,
        BLACK,
        RED,
        GREEN,
        YELLOW,
        BLUE,
        MAGENTA,
        CYAN,
        WHITE,
        BRIGHT_BLACK,
        BRIGHT_RED,
        BRIGHT_GREEN,
        BRIGHT_YELLOW,
        BRIGHT_BLUE,
        BRIGHT_MAGENTA,
        BRIGHT_CYAN,
        BRIGHT_WHITE
    };

    inline const char* ansi(ANSIColor c) {
        switch (c) {
            case ANSIColor::RESET:          return "\033[0m";
            case ANSIColor::BLACK:          return "\033[30m";
            case ANSIColor::RED:            return "\033[31m";
            case ANSIColor::GREEN:          return "\033[32m";
            case ANSIColor::YELLOW:         return "\033[33m";
            case ANSIColor::BLUE:           return "\033[34m";
            case ANSIColor::MAGENTA:        return "\033[35m";
            case ANSIColor::CYAN:           return "\033[36m";
            case ANSIColor::WHITE:          return "\033[37m";
            case ANSIColor::BRIGHT_BLACK:   return "\033[90m";
            case ANSIColor::BRIGHT_RED:     return "\033[91m";
            case ANSIColor::BRIGHT_GREEN:   return "\033[92m";
            case ANSIColor::BRIGHT_YELLOW:  return "\033[93m";
            case ANSIColor::BRIGHT_BLUE:    return "\033[94m";
            case ANSIColor::BRIGHT_MAGENTA: return "\033[95m";
            case ANSIColor::BRIGHT_CYAN:    return "\033[96m";
            case ANSIColor::BRIGHT_WHITE:   return "\033[97m";
            default:                        return "\033[0m";
        }
    }

    class DebugLogger {
    public:
        DebugLogger();

        void outputState(const String& state);
        void outputMessage(const char* msg);
        void ColMsg(const String& msg, ANSIColor c);
        void debug_ListFS(const char * dirname, uint8_t levels) ;

    private:
        char lastMsg[128];
    };

#endif