#include "ConsoleDisplay.hpp"
#include <iostream>
#include <iomanip>
#include <ctime>
#include <sstream>

std::string ConsoleDisplay::shortenDestination(const std::string& dest, int maxLength) {
    std::string shortened = dest;
    // Common abbreviations for De Lijn
    size_t pos;
    if ((pos = shortened.find("Sint-Pietersstation")) != std::string::npos) {
        shortened.replace(pos, 19, "S.Pieters");
    }
    if ((pos = shortened.find("Sint-Pieters")) != std::string::npos) {
        shortened.replace(pos, 12, "S.Pieters");
    }
    if ((pos = shortened.find("station")) != std::string::npos) {
        shortened.replace(pos, 7, "st.");
    }
    if ((pos = shortened.find("Gent ")) != std::string::npos) {
        shortened.replace(pos, 5, "G.");
    }
    if ((pos = shortened.find("Kouter")) != std::string::npos) {
        shortened.replace(pos, 6, "Ktr");
    }

    if (shortened.length() > maxLength) {
        return shortened.substr(0, maxLength);
    }
    return shortened;
}

std::string ConsoleDisplay::formatForLCD(const ArrivalData& arrival) {
    // Target Format: "48 G.S.Pieters *5" (Max 16 chars)
    
    std::string lineStr = arrival.line_number;
    if (lineStr.length() > 3) lineStr = lineStr.substr(0, 3);
    
    std::string etaStr = std::to_string(arrival.eta_minutes);
    if (arrival.eta_minutes > 99) etaStr = "99+";
    
    // RT Indicator: '*' takes 1 char, ' ' takes 1 char
    std::string rtIndicator = arrival.is_realtime ? "*" : " ";
    
    // Calculate remaining space: 16 - Line(3) - Space(1) - RT(1) - ETA(max 3) - Space(1)
    int spaces = 2; // " " between components
    int remainingSpace = 16 - lineStr.length() - rtIndicator.length() - etaStr.length() - spaces;
    
    std::string destStr = shortenDestination(arrival.destination, remainingSpace);
    if (destStr.length() > remainingSpace) {
        destStr = destStr.substr(0, remainingSpace);
    }
    
    std::ostringstream formatted;
    formatted << std::left << std::setw(lineStr.length()) << lineStr << " "
              << std::left << std::setw(remainingSpace) << destStr << " "
              << rtIndicator << std::right << std::setw(etaStr.length()) << etaStr;
              
    return formatted.str(); 
}

std::string centerText(const std::string& text, int width) {
    std::string processed = text;
    if (processed.length() > width) {
        processed = processed.substr(0, width);
    }
    
    int left = (width - processed.length()) / 2;
    int right = width - processed.length() - left;
    return std::string(left, ' ') + processed + std::string(right, ' ');
}

void ConsoleDisplay::showStopHeader(const std::string& name, std::time_t last_sync) {
    clearScreen();
    
    std::time_t now = std::time(nullptr);
    std::ostringstream curr_time;
    curr_time << std::put_time(std::localtime(&now), "%H:%M");
    
    std::ostringstream sync_time;
    if (last_sync == 0) {
        sync_time << "--:--";
    } else {
        sync_time << std::put_time(std::localtime(&last_sync), "%H:%M");
    }
    
    std::string timeLine = curr_time.str() + " | " + sync_time.str();

    std::cout << "+----------------+" << std::endl;
    std::cout << "|" << centerText(name, 16) << "|" << std::endl;
    std::cout << "|" << centerText(timeLine, 16) << "|" << std::endl;
    std::cout << "+----------------+" << std::endl;
}

void ConsoleDisplay::updateDisplay(const std::map<std::string, std::vector<ArrivalData>>& all_arrivals) {
    clearScreen();
    
    for (const auto& [stop_id, arrivals] : all_arrivals) {
        std::cout << "+----------------+" << std::endl;
        
        if (arrivals.empty()) {
            std::cout << "|No buses found. |" << std::endl;
            std::cout << "|                |" << std::endl;
        } else {
            // Row 1
            std::cout << "|" << formatForLCD(arrivals[0]) << "|" << std::endl;
            // Row 2
            if (arrivals.size() > 1) {
                std::cout << "|" << formatForLCD(arrivals[1]) << "|" << std::endl;
            } else {
                std::cout << "|                |" << std::endl;
            }
        }
        std::cout << "+----------------+" << std::endl;
    }
}

void ConsoleDisplay::displayError(const std::string& message) {
    std::cerr << "[ERROR]: " << message << std::endl;
}

void ConsoleDisplay::displayStatus(const std::string& status) {
    std::cout << "[STATUS]: " << status << std::endl;
}

void ConsoleDisplay::clearScreen() {
    // Basic console clear
    std::cout << "\033[2J\033[1;1H";
}
