#ifndef DISPLAY_INTERFACE_HPP
#define DISPLAY_INTERFACE_HPP

#include "DeLijnClient.hpp"
#include <vector>
#include <string>
#include <map>

class DisplayInterface {
public:
    virtual ~DisplayInterface() = default;
    virtual void updateDisplay(const std::map<std::string, std::vector<ArrivalData>>& all_arrivals) = 0;
    virtual void displayError(const std::string& message) = 0;
    virtual void displayStatus(const std::string& status) = 0;
};

#endif // DISPLAY_INTERFACE_HPP