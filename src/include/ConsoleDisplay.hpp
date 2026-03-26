#ifndef CONSOLE_DISPLAY_HPP
#define CONSOLE_DISPLAY_HPP

#include "DisplayInterface.hpp"
#include <iostream>
#include <map>
#include <ctime>

class ConsoleDisplay : public DisplayInterface {
public:
    void updateDisplay(const std::map<std::string, std::vector<ArrivalData>>& all_arrivals) override;
    void showStopHeader(const std::string& name, std::time_t last_sync);
    void displayError(const std::string& message) override;
    void displayStatus(const std::string& status) override;

private:
    void clearScreen();
    std::string formatForLCD(const ArrivalData& arrival);
    std::string shortenDestination(const std::string& dest, int maxLength);
};

#endif // CONSOLE_DISPLAY_HPP
