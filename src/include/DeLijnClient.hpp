#ifndef DE_LIJN_CLIENT_HPP
#define DE_LIJN_CLIENT_HPP

#include <vector>
#include <string>
#include <map>
#include "NetworkInterface.hpp"

struct ArrivalData {
    std::string line_number;
    std::string destination;
    int eta_minutes;
    bool is_realtime;
};

class DeLijnClient {
public:
    DeLijnClient(NetworkInterface& network) : network_(network) {}
    virtual ~DeLijnClient() = default;
    
    std::vector<ArrivalData> fetchArrivals(const std::string& stop_id, const std::string& entity_id, const std::string& apiKey);

private:
    NetworkInterface& network_;
    std::map<std::string, std::string> line_cache_; // Maps internal line number to public line number
    
    std::string getPublicLineNumber(const std::string& entity_id, const std::string& internal_line, const std::string& apiKey);
};

#endif // DE_LIJN_CLIENT_HPP