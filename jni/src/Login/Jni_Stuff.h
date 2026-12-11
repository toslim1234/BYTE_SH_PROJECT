#pragma once
#include <stdexcept>
#include <openssl/md5.h>
#include <curl/curl.h>
#include <openssl/rsa.h>
#include <openssl/pem.h>
#include <ctime>
#include <algorithm>
#include <sys/system_properties.h>

using json = nlohmann::ordered_json;

bool bValid = false;
std::string g_Token, g_Auth, EXP, mod_status;

struct MemoryStruct {
    char *memory;
    size_t size;
};

static size_t WriteMemoryCallback(void *contents, size_t size, size_t nmemb, void *userp) {
    size_t realsize = size * nmemb;
    auto *mem = (struct MemoryStruct *) userp;
    char *ptr = (char *) realloc(mem->memory, mem->size + realsize + 1);
    if (ptr == nullptr) return 0;
    
    mem->memory = ptr;
    memcpy(&(mem->memory[mem->size]), contents, realsize);
    mem->size += realsize;
    mem->memory[mem->size] = 0;
    return realsize;
}

std::string performHttpPost(const std::string &url, const std::string &data) {
    CURL *curl = curl_easy_init();
    if (!curl) return "Error: Could not initialize CURL";

    struct MemoryStruct chunk{(char *) malloc(1), 0};
    std::string response;
    
    struct curl_slist *headers = nullptr;
    headers = curl_slist_append(headers, "Content-Type: application/json");
    headers = curl_slist_append(headers, "User-Agent: ReaperMods/1.0");

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_POSTFIELDS, data.c_str());
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteMemoryCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void *)&chunk);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L);
    curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 0L);
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);

    CURLcode res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        response = curl_easy_strerror(res);
    } else {
        response.assign(chunk.memory, chunk.size);
    }

    curl_slist_free_all(headers);
    curl_easy_cleanup(curl);
    free(chunk.memory);
    return response;
}

std::string CalcMD5(const std::string &input) {
    unsigned char digest[MD5_DIGEST_LENGTH];
    MD5((unsigned char*)input.c_str(), input.length(), digest);
    
    char mdString[33];
    for (int i = 0; i < 16; i++)
        sprintf(&mdString[i*2], "%02x", (unsigned int)digest[i]);
    
    return std::string(mdString);
}

bool isExpired(const std::string& expiryDate) {
    time_t now = time(nullptr);
    tm currentTime = *localtime(&now);
    
    tm expTime = {0};
    sscanf(expiryDate.c_str(), "%d-%d-%d", &expTime.tm_year, &expTime.tm_mon, &expTime.tm_mday);
    expTime.tm_year -= 1900;
    expTime.tm_mon -= 1;
    
    time_t exp = mktime(&expTime);
    return difftime(now, exp) > 0;
}

int check_vpn() {
    FILE *fp = popen("ip rule | grep 'tun0'", "r");
    if (!fp) {
        perror("popen failed");
        return -1;
    }
    char buffer[128];
    int vpn_detected = fgets(buffer, sizeof(buffer), fp) ? 1 : 0;
    pclose(fp);
    return vpn_detected;
}

std::string Login(const char *user_key) {
    if (check_vpn()) {
        return "Error: Turn off VPN before continuing.";
    }

    char build_id[64] = {0};
    __system_property_get("ro.build.display.id", build_id);
    char build_hardware[64] = {0};
    __system_property_get("ro.hardware", build_hardware);

    std::string bKeyID = std::string(build_id) + std::string(build_hardware);
    bKeyID.erase(std::remove(bKeyID.begin(), bKeyID.end(), ' '), bKeyID.end());

    json request_json = {
        {"user_key", user_key},
        {"hwid", bKeyID}
    };

    // YOUR INFINITYFREE SERVER ENDPOINT
    std::string api_url = "https://server-shell.vercel.app/api/license";
    std::string postData = request_json.dump();

    std::string response = performHttpPost(api_url, postData);

    // Debug: Print response for troubleshooting
    // std::cout << "Server Response: " << response << std::endl;

    size_t pos = response.find_first_not_of(" \n\r\t");
    if (pos == std::string::npos || response[pos] != '{') {
        return "Error: Invalid server response - " + response;
    }

    try {
        json result = json::parse(response);
        if (result["status"].get<bool>()) {
            std::string expiryDate = result["data"]["EXP"].get<std::string>();
            if (isExpired(expiryDate)) {
                return std::string("Error: License expired (EXP: ") + expiryDate + ")";
            }

            std::string modStatus = result["data"]["mod_status"].get<std::string>();
            if (modStatus == "disabled") {
                return "Error: Module is disabled";
            }

            g_Token = result["data"]["token"].get<std::string>();
            EXP = expiryDate;
            mod_status = modStatus;

            // Enhanced authentication
            std::string auth = std::string(user_key) + "-" + bKeyID + "-reaper_mods_nightmare_edition";
            g_Auth = CalcMD5(auth);
            bValid = (g_Token == g_Auth);

            return bValid ? "OK" : "Error: Invalid token";
        }
        return result["reason"].get<std::string>();
    } catch (json::exception &e) {
        return std::string("Error processing server response: ") + e.what();
    }
}
