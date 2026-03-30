#ifndef CONFIG_MANAGER_HPP
#define CONFIG_MANAGER_HPP

#include <string>
#include <vector>

struct StopConfig {
    std::string id;
    std::string entity_id;
    std::string name; // Nickname for the LCD
};

struct AppConfig {
    std::string api_key_1;
    std::string api_key_2;
    std::vector<StopConfig> stops;
    int poll_interval;
    int header_display_time;
    int buses_display_time;
    std::string display_type;
};

class ConfigManager {
public:
    static AppConfig loadConfig(const std::string& configPath, const std::string& envPath);
};

#endif // CONFIG_MANAGER_HPP
