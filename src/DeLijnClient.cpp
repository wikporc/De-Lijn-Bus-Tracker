#include "DeLijnClient.hpp"
#include <nlohmann/json.hpp>
#include <iostream>
#include <chrono>
#include <iomanip>
#include <sstream>
#include <algorithm>

using json = nlohmann::json;

// Helper to parse ISO8601 and return minutes from now
int calculateMinutesUntil(const std::string& isoTime) {
    if (isoTime.empty()) return 10000; // Far future

    std::tm tm = {};
    std::istringstream ss(isoTime);
    ss >> std::get_time(&tm, "%Y-%m-%dT%H:%M:%S");
    
    if (ss.fail()) return 10000;

    // Note: This assumes the system time and API time are in the same timezone
    auto tp = std::chrono::system_clock::from_time_t(std::mktime(&tm));
    auto now = std::chrono::system_clock::now();
    
    auto duration = std::chrono::duration_cast<std::chrono::minutes>(tp - now);
    return (int)duration.count();
}

std::string DeLijnClient::getPublicLineNumber(const std::string& entity_id, const std::string& internal_line, const std::string& apiKey) {
    std::string cache_key = entity_id + "_" + internal_line;
    if (line_cache_.find(cache_key) != line_cache_.end()) {
        return line_cache_[cache_key];
    }
    
    std::string url = "https://api.delijn.be/DLKernOpenData/api/v1/lijnen/" + entity_id + "/" + internal_line;
    try {
        std::string response = network_.get(url, apiKey);
        if (!response.empty()) {
            json data = json::parse(response);
            if (data.contains("lijnnummerPubliek")) {
                std::string public_line = data["lijnnummerPubliek"].get<std::string>();
                line_cache_[cache_key] = public_line;
                return public_line;
            }
        }
    } catch (...) {
        // Fallback to internal if fetching fails
    }
    
    line_cache_[cache_key] = internal_line; // Cache the internal one if we can't find public
    return internal_line;
}

std::vector<ArrivalData> DeLijnClient::fetchArrivals(const std::string& stop_id, const std::string& entity_id, const std::string& apiKey) {
    std::vector<ArrivalData> arrivals;
    
    // 1. Try Real-Time Data First
    std::string url = "https://api.delijn.be/DLKernOpenData/api/v1/haltes/" + entity_id + "/" + stop_id + "/real-time";
    std::string response = network_.get(url, apiKey);
    
    bool hasData = false;
    
    if (!response.empty()) {
        try {
            json data = json::parse(response);
            if (data.contains("halteDoorkomsten") && data["halteDoorkomsten"].is_array() && !data["halteDoorkomsten"].empty()) {
                hasData = true;
            }
        } catch (...) {}
    }
    
    // 2. Fallback to Schedules (Dienstregelingen) if Real-Time is empty (e.g., at night)
    if (!hasData) {
        url = "https://api.delijn.be/DLKernOpenData/api/v1/haltes/" + entity_id + "/" + stop_id + "/dienstregelingen";
        response = network_.get(url, apiKey);
        if (response.empty()) return arrivals;
    }
    
    try {
        json data = json::parse(response);

        // Check for top-level error messages
        if (data.contains("message") && !data.contains("halteDoorkomsten")) {
            std::cerr << "API Message: " << data["message"] << " (URL: " << url << ")" << std::endl;
            return arrivals;
        }
        
        // Structure: halteDoorkomsten -> [ { doorkomsten: [...] } ]
        if (data.contains("halteDoorkomsten") && data["halteDoorkomsten"].is_array()) {
            for (auto& halte : data["halteDoorkomsten"]) {
                if (halte.contains("doorkomsten") && halte["doorkomsten"].is_array()) {
                    for (auto& entry : halte["doorkomsten"]) {
                        ArrivalData arrival;
                        
                        std::string internal_line = "";
                        if (entry.contains("lijnnummer")) {
                            if (entry["lijnnummer"].is_number()) {
                                internal_line = std::to_string(entry["lijnnummer"].get<int>());
                            } else {
                                internal_line = entry.value("lijnnummer", "");
                            }
                        }

                        arrival.line_number = getPublicLineNumber(entity_id, internal_line, apiKey);
                        arrival.destination = entry.value("bestemmingKort", entry.value("bestemming", "Unknown"));
                        
                        // Parse time based on which endpoint succeeded
                        std::string timeStr = "";
                        if (hasData) { // Real-time
                             timeStr = entry.value("real-timeTijdstip", entry.value("dienstregelingTijdstip", ""));
                             arrival.is_realtime = entry.contains("real-timeTijdstip"); 
                        } else { // Schedule
                             timeStr = entry.value("dienstregelingTijdstip", "");
                             arrival.is_realtime = false;
                        }
                        
                        arrival.eta_minutes = calculateMinutesUntil(timeStr);
                        
                        // Only add if it's in the future
                        if (arrival.eta_minutes >= 0) {
                            arrivals.push_back(arrival);
                        }
                    }
                }
            }
        }

        // Sort by ETA (closest first)
        std::sort(arrivals.begin(), arrivals.end(), [](const ArrivalData& a, const ArrivalData& b) {
            return a.eta_minutes < b.eta_minutes;
        });

        // Limit to next 3
        if (arrivals.size() > 3) {
            arrivals.resize(3);
        }

    } catch (const std::exception& e) {
        std::cerr << "DeLijnClient Error: " << e.what() << std::endl;
    }
    
    return arrivals;
}