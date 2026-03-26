#ifndef NETWORK_INTERFACE_HPP
#define NETWORK_INTERFACE_HPP

#include <string>

class NetworkInterface {
public:
    virtual ~NetworkInterface() = default;
    virtual std::string get(const std::string& url, const std::string& apiKey) = 0;
};

#endif // NETWORK_INTERFACE_HPP
