#ifndef LOGGING_UTILITY_HPP
#define LOGGING_UTILITY_HPP

#include <iostream>
#include <string>
#include <ctime>

class Logger {
public:
    static void info(const std::string& message) {
        log("INFO", message);
    }

    static void error(const std::string& message) {
        std::cerr << getTimestamp() << " [ERROR] " << message << std::endl;
    }

    static void debug(const std::string& message) {
#ifdef DEBUG
        log("DEBUG", message);
#endif
    }

private:
    static std::string getTimestamp() {
        time_t now = time(0);
        char buf[80];
        struct tm tstruct;
        tstruct = *localtime(&now);
        strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", &tstruct);
        return buf;
    }

    static void log(const std::string& level, const std::string& message) {
        std::cout << getTimestamp() << " [" << level << "] " << message << std::endl;
    }
};

#endif // LOGGING_UTILITY_HPP
