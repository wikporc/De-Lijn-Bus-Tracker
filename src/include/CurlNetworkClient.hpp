#ifndef CURL_NETWORK_CLIENT_HPP
#define CURL_NETWORK_CLIENT_HPP

#include "NetworkInterface.hpp"
#include <curl/curl.h>
#include <string>

class CurlNetworkClient : public NetworkInterface {
public:
    CurlNetworkClient();
    ~CurlNetworkClient();
    std::string get(const std::string& url, const std::string& apiKey) override;

private:
    static size_t writeCallback(void* contents, size_t size, size_t nmemb, void* userp);
    CURL* curl_;
};

#endif // CURL_NETWORK_CLIENT_HPP
