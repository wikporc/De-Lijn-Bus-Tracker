#include "ConfigManager.hpp"
#include <nlohmann/json.hpp>
#include <fstream>
#include <iostream>
#include <cstdlib>
#include <sstream>

using json = nlohmann::json;

AppConfig ConfigManager::loadConfig(const std::string& configPath, const std::string& envPath) {
    AppConfig config;
    
    // Load .env manually to avoid dependencies
    std::ifstream envFile(envPath);
    if (envFile.is_open()) {
        std::string line;
        while (std::getline(envFile, line)) {
            // Basic parsing: KEY=VALUE
            size_t pos = line.find('=');
            if (pos != std::string::npos) {
                std::string key = line.substr(0, pos);
                std::string value = line.substr(pos + 1);
                
                // Trim potential quotes or whitespace
                if (!value.empty() && (value.front() == '"' || value.front() == '\'')) value.erase(0, 1);
                if (!value.empty() && (value.back() == '"' || value.back() == '\'')) value.pop_back();

                if (key == "DELIJN_API_KEY_1") config.api_key_1 = value;
                if (key == "DELIJN_API_KEY_2") config.api_key_2 = value;
            }
        }
    }

    // Fallback: Check actual environment variables if not found in .env file
    if (config.api_key_1.empty()) {
        const char* key1 = std::getenv("DELIJN_API_KEY_1");
        if (key1) config.api_key_1 = key1;
    }
    if (config.api_key_2.empty()) {
        const char* key2 = std::getenv("DELIJN_API_KEY_2");
        if (key2) config.api_key_2 = key2;
    }
    
    // Load JSON config
    std::ifstream f(configPath);
    if (f.is_open()) {
        try {
            json data = json::parse(f);
            if (data.contains("stops") && data["stops"].is_array()) {
                for (auto& stop_item : data["stops"]) {
                    StopConfig sc;
                    if (stop_item.is_string()) {
                        sc.id = stop_item.get<std::string>();
                        sc.entity_id = "2"; // Default
                        sc.name = sc.id; 
                    } else {
                        sc.id = stop_item.value("id", "");
                        sc.entity_id = stop_item.value("entity_id", "2");
                        sc.name = stop_item.value("name", sc.id);
                    }
                    config.stops.push_back(sc);
                }
            }
            config.poll_interval = data.value("poll_interval", 60);
            config.header_display_time = data.value("header_display_time", 2);
            config.buses_display_time = data.value("buses_display_time", 5);
            config.display_type = data.value("display", "console");
        } catch (const json::parse_error& e) {
            std::cerr << "Config Parse Error: " << e.what() << std::endl;
        }
    } else {
        std::cerr << "Warning: Could not open config file: " << configPath << std::endl;
        // Default values
        config.poll_interval = 60;
        config.header_display_time = 2;
        config.buses_display_time = 5;
        config.display_type = "console";
    }
    
    return config;
}
