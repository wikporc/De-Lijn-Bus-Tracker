#include "CurlNetworkClient.hpp"
#include <iostream>
#include <vector>

CurlNetworkClient::CurlNetworkClient() {
    curl_global_init(CURL_GLOBAL_ALL);
    curl_ = curl_easy_init();
}

CurlNetworkClient::~CurlNetworkClient() {
    if (curl_) {
        curl_easy_cleanup(curl_);
    }
    curl_global_cleanup();
}

size_t CurlNetworkClient::writeCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    ((std::string*)userp)->append((char*)contents, size * nmemb);
    return size * nmemb;
}

std::string CurlNetworkClient::get(const std::string& url, const std::string& apiKey) {
    if (!curl_) return "";

    std::string readBuffer;
    
    // Set URL
    curl_easy_setopt(curl_, CURLOPT_URL, url.c_str());
    
    // Set headers (Subscription Key)
    struct curl_slist* headers = nullptr;
    std::string authHeader = "Ocp-Apim-Subscription-Key: " + apiKey;
    headers = curl_slist_append(headers, authHeader.c_str());
    curl_easy_setopt(curl_, CURLOPT_HTTPHEADER, headers);
    
    // Set callback
    curl_easy_setopt(curl_, CURLOPT_WRITEFUNCTION, writeCallback);
    curl_easy_setopt(curl_, CURLOPT_WRITEDATA, &readBuffer);
    
    // Perform request
    CURLcode res = curl_easy_perform(curl_);
    
    // Cleanup headers
    curl_slist_free_all(headers);
    
    if (res != CURLE_OK) {
        std::cerr << "curl_easy_perform() failed: " << curl_easy_strerror(res) << std::endl;
        return "";
    }
    
    return readBuffer;
}
