#include <iostream>
#include <thread>
#include <chrono>
#include <vector>
#include <map>

#include "ConfigManager.hpp"
#include "DeLijnClient.hpp"
#include "CurlNetworkClient.hpp"
#include "ConsoleDisplay.hpp"
#include "LoggingUtility.hpp"

int main() {
    Logger::info("De Lijn Bus Tracker Starting...");
    
    // Load Configuration
    AppConfig config = ConfigManager::loadConfig("config.json", ".env");
    if (config.api_key_1.empty() && config.stops.empty()) {
        config = ConfigManager::loadConfig("../config.json", "../.env");
    }
    
    if (config.api_key_1.empty()) {
        Logger::error("No API key found in .env. Please set DELIJN_API_KEY_1.");
        return 1;
    }
    
    if (config.stops.empty()) {
        Logger::error("No stops found in config.json.");
        return 1;
    }
    
    // Initialize Components
    CurlNetworkClient network;
    DeLijnClient client(network);
    ConsoleDisplay display;
    
    Logger::info("Monitoring " + std::to_string(config.stops.size()) + " stop(s).");
    
    std::time_t last_sync_time = 0;
    
    while (true) {
        std::map<std::string, std::vector<ArrivalData>> all_arrivals;
        
        for (const auto& stop : config.stops) {
            display.displayStatus("Updating stop " + stop.id + "...");
            auto arrivals = client.fetchArrivals(stop.id, stop.entity_id, config.api_key_1);
            all_arrivals[stop.id] = arrivals;
        }
        
        last_sync_time = std::time(nullptr);
        
        // --- 16x2 LCD Paging Logic ---
        int poll_remaining = config.poll_interval;
        
        while (poll_remaining > 0) {
            for (const auto& stop : config.stops) {
                // 1. Show Stop Header for configured seconds
                display.showStopHeader(stop.name, last_sync_time);
                std::this_thread::sleep_for(std::chrono::seconds(config.header_display_time));
                poll_remaining -= config.header_display_time;

                // 2. Show Buses (Page 1) for configured seconds
                std::map<std::string, std::vector<ArrivalData>> page;
                page[stop.id] = all_arrivals[stop.id];
                display.updateDisplay(page);
                
                std::this_thread::sleep_for(std::chrono::seconds(config.buses_display_time));
                poll_remaining -= config.buses_display_time;
                
                if (poll_remaining <= 0) break;
            }
        }
    }
    
    return 0;
}