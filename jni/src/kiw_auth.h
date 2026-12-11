#pragma once
#include <string>
#include <vector>
#include <sstream>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iostream>
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <dlfcn.h>
#include <sys/stat.h>
#include <errno.h>

extern void WriteLog(const char* fmt, ...);

// ====================================================================
// KIWMODZ - SUPABASE AUTH SYSTEM (V3 - Raw Socket + BoringSSL)
// Tidak memerlukan curl, wget, atau tools apapun.
// Memanfaatkan libssl.so bawaan Android 100%.
// Enkripsi XOR + Random Prefix (Anti-MITM / Anti-Spoof)
// ====================================================================

// ── Pointer fungsi SSL dari Android's BoringSSL ──
typedef void         SSL_CTX;
typedef void         SSL;
typedef void         SSL_METHOD;
typedef int          (*fn_SSL_library_init)();
typedef long         (*fn_OPENSSL_init_ssl)(uint64_t, void*);
typedef SSL_CTX*     (*fn_SSL_CTX_new)(SSL_METHOD*);
typedef SSL_METHOD*  (*fn_TLS_client_method)();
typedef void         (*fn_SSL_CTX_free)(SSL_CTX*);
typedef SSL*         (*fn_SSL_new)(SSL_CTX*);
typedef void         (*fn_SSL_free)(SSL*);
typedef int          (*fn_SSL_set_fd)(SSL*, int);
typedef int          (*fn_SSL_connect)(SSL*);
typedef int          (*fn_SSL_write)(SSL*, const void*, int);
typedef int          (*fn_SSL_read)(SSL*, void*, int);
typedef void         (*fn_SSL_CTX_set_verify)(SSL_CTX*, int, void*);
typedef int          (*fn_SSL_get_error)(SSL*, int);
// SSL_ctrl dipakai untuk set SNI (Server Name Indication)
typedef long         (*fn_SSL_ctrl)(SSL*, int, long, void*);

namespace KiwAuth {

    // ── KREDENSIAL SUPABASE (obfuscated - runtime assembled) ──
    // Strings dipecah agar tidak terlihat di binary
    // XOR helper for runtime string assembly
    static std::string _XorDec(const unsigned char* e, int n, unsigned char k) {
        std::string r; for (int i=0;i<n;i++) r+=(char)(e[i]^k); return r;
    }
    static std::string _MkHost() {
        
        static const unsigned char e[] = {
            0x67^0x5D,0x77^0x5D,0x6A^0x5D,0x68^0x5D,0x61^0x5D,0x61^0x5D,
            0x71^0x5D,0x61^0x5D,0x76^0x5D,0x6C^0x5D,0x6F^0x5D,0x79^0x5D,
            0x68^0x5D,0x72^0x5D,0x7A^0x5D,0x6A^0x5D,0x74^0x5D,0x71^0x5D,
            0x70^0x5D,0x70^0x5D,0x2E^0x5D,0x73^0x5D,0x75^0x5D,0x70^0x5D,
            0x61^0x5D,0x62^0x5D,0x61^0x5D,0x73^0x5D,0x65^0x5D,0x2E^0x5D,
            0x63^0x5D,0x6F^0x5D
        };
        return _XorDec(e, 32, 0x5D);
    }
    static std::string _MkUrl() {
        
        static const unsigned char e[] = {
            0x68^0x5D,0x74^0x5D,0x74^0x5D,0x70^0x5D,0x73^0x5D,0x3A^0x5D,
            0x2F^0x5D,0x2F^0x5D,0x67^0x5D,0x77^0x5D,0x6A^0x5D,0x68^0x5D,
            0x61^0x5D,0x61^0x5D,0x71^0x5D,0x61^0x5D,0x76^0x5D,0x6C^0x5D,
            0x6F^0x5D,0x79^0x5D,0x68^0x5D,0x72^0x5D,0x7A^0x5D,0x6A^0x5D,
            0x74^0x5D,0x71^0x5D,0x70^0x5D,0x70^0x5D,0x2E^0x5D,0x73^0x5D,
            0x75^0x5D,0x70^0x5D,0x61^0x5D,0x62^0x5D,0x61^0x5D,0x73^0x5D,
            0x65^0x5D,0x2E^0x5D,0x63^0x5D,0x6F^0x5D
        };
        return _XorDec(e, 40, 0x5D);
    }
    static std::string _MkKey() {
      
        static const unsigned char enc[] = {
            0x73^0xAB, 0x62^0xAB, 0x5F^0xAB, 0x70^0xAB, 0x75^0xAB, 0x62^0xAB,
            0x6C^0xAB, 0x69^0xAB, 0x73^0xAB, 0x68^0xAB, 0x61^0xAB, 0x62^0xAB,
            0x6C^0xAB, 0x65^0xAB, 0x5F^0xAB, 0x4A^0xAB, 0x57^0xAB, 0x68^0xAB,
            0x4C^0xAB, 0x44^0xAB, 0x34^0xAB, 0x39^0xAB, 0x59^0xAB, 0x4E^0xAB,
            0x79^0xAB, 0x55^0xAB, 0x6F^0xAB, 0x73^0xAB, 0x50^0xAB, 0x2D^0xAB,
            0x4A^0xAB, 0x39^0xAB, 0x6F^0xAB, 0x6E^0xAB, 0x55^0xAB, 0x51^0xAB,
            0x67^0xAB, 0x5F^0xAB, 0x73^0xAB, 0x71^0xAB, 0x47^0xAB, 0x4C^0xAB,
            0x31^0xAB, 0x5A^0xAB, 0x7A^0xAB, 0x73^0xAB
        };
        std::string r;
        for (auto c : enc) r += (char)(c ^ 0xAB);
        return r;
    }
    static std::string _MkSecret() {
        
        static const unsigned char enc[] = {
            0x4B^0xC7, 0x49^0xC7, 0x57^0xC7, 0x4D^0xC7, 0x4F^0xC7, 0x44^0xC7,
            0x5A^0xC7, 0x32^0xC7, 0x30^0xC7, 0x32^0xC7, 0x36^0xC7, 0x4B^0xC7,
            0x45^0xC7, 0x52^0xC7, 0x4E^0xC7, 0x45^0xC7, 0x4C^0xC7
        };
        std::string r;
        for (auto c : enc) r += (char)(c ^ 0xC7);
        return r;
    }
    const std::string SUPABASE_HOST    = _MkHost();
    const std::string SUPABASE_URL     = _MkUrl();
    const std::string SUPABASE_ANON_KEY = _MkKey();

    // SECRET KEY ENKRIPSI (harus sama persis dengan di SQL)
    const std::string SECRET = _MkSecret();

    // ── HELPER: TRIM WHITESPACE ──
    static std::string Trim(const std::string& str) {
        size_t first = str.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) return "";
        size_t last = str.find_last_not_of(" \t\r\n");
        return str.substr(first, (last - first + 1));
    }

    // ── HELPER: HEX ENCODE/DECODE ──
    static std::string HexEncode(const std::string& input) {
        std::ostringstream ss;
        for (unsigned char c : input)
            ss << std::hex << std::setw(2) << std::setfill('0') << (int)c;
        return ss.str();
    }

    static std::string HexDecode(const std::string& hex) {
        std::string res;
        for (size_t i = 0; i + 1 < hex.length(); i += 2) {
            char byte = (char)strtol(hex.substr(i, 2).c_str(), nullptr, 16);
            res += byte;
        }
        return res;
    }

    // ── ENKRIPSI XOR + RANDOM PREFIX (Anti-MITM) ──
    static std::string EncryptPayload(const std::string& data) {
        srand((unsigned int)time(nullptr) ^ (unsigned int)getpid());
        char prefix[4];
        for (int i = 0; i < 4; i++) prefix[i] = (char)(rand() % 256);

        std::string result(prefix, 4);
        int slen = (int)SECRET.length();
        for (size_t i = 0; i < data.size(); i++) {
            result += (char)((unsigned char)data[i]
                           ^ (unsigned char)SECRET[i % slen]
                           ^ (unsigned char)prefix[i % 4]);
        }
        return HexEncode(result);
    }

    static std::string DecryptPayload(const std::string& hexStr) {
        if (hexStr.empty()) return "";
        // Bersihkan kutip ganda dan newline dari response Supabase
        std::string cleaned = hexStr;
        while (!cleaned.empty() && (cleaned.back() == '"' || cleaned.back() == '\n'
                                 || cleaned.back() == '\r' || cleaned.back() == ' '))
            cleaned.pop_back();
        if (!cleaned.empty() && cleaned.front() == '"')
            cleaned = cleaned.substr(1);

        std::string raw = HexDecode(cleaned);
        if (raw.length() < 5) return "";

        std::string prefix = raw.substr(0, 4);
        std::string cipher = raw.substr(4);
        int slen = (int)SECRET.length();
        std::string result;
        for (size_t i = 0; i < cipher.size(); i++) {
            result += (char)((unsigned char)cipher[i]
                           ^ (unsigned char)SECRET[i % slen]
                           ^ (unsigned char)prefix[i % 4]);
        }
        return result;
    }

    // ── LIBCURL CALLBACK ──
    #include <curl/curl.h>

    static size_t CurlWriteCallback(void* contents, size_t size, size_t nmemb, std::string* userp) {
        userp->append((char*)contents, size * nmemb);
        return size * nmemb;
    }

    // ── HTTPS POST MENGGUNAKAN STATIC LIBCURL (100% RELIABLE) ──
    static std::string HttpsPostAndroid(const std::string& host, const std::string& path,
                                        const std::string& body, const std::string& apikey) {
        
        std::string fullUrl = "https://" + host + path;
        std::string response = "";

        CURL* curl = curl_easy_init();
        if (!curl) {
            ::WriteLog("[Auth] FATAL: curl_easy_init gagal");
            return "";
        }

        struct curl_slist* headers = NULL;
        headers = curl_slist_append(headers, ("apikey: " + apikey).c_str());
        headers = curl_slist_append(headers, ("Authorization: Bearer " + apikey).c_str());
        headers = curl_slist_append(headers, "Content-Type: application/json");

        curl_easy_setopt(curl, CURLOPT_URL, fullUrl.c_str());
        curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);
        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, body.c_str());
        curl_easy_setopt(curl, CURLOPT_POSTFIELDSIZE, body.length());
        
        // Skip SSL Verification agar tidak masalah dengan cert bawaan HP
        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L);
        curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 0L);
        
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, CurlWriteCallback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 15L);

        CURLcode res = curl_easy_perform(curl);
        if (res != CURLE_OK) {
            ::WriteLog("[Auth] FATAL: curl_easy_perform failed: %s", curl_easy_strerror(res));
            curl_slist_free_all(headers);
            curl_easy_cleanup(curl);
            return "";
        }

        ::WriteLog("[Auth] Curl Response (%d bytes): %.600s", (int)response.size(), response.c_str());

        curl_slist_free_all(headers);
        curl_easy_cleanup(curl);
        
        // Trim whitespace
        while (!response.empty() && (response.back() == '\n' || response.back() == '\r' || response.back() == ' '))
            response.pop_back();

        return response;
    }

    // ── HTTP GET PUBLIC (Untuk IP & Lokasi) ──
    static std::string HttpGetPublic(const std::string& url) {
        std::string response = "";
        CURL* curl = curl_easy_init();
        if (curl) {
            curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
            curl_easy_setopt(curl, CURLOPT_SSL_VERIFYPEER, 0L);
            curl_easy_setopt(curl, CURLOPT_SSL_VERIFYHOST, 0L);
            curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, CurlWriteCallback);
            curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
            curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L);
            curl_easy_perform(curl);
            curl_easy_cleanup(curl);
        }
        return response;
    }

    // ── API: PANGGIL SUPABASE RPC ──
    static std::string CallRPC(const std::string& rpcName, const std::string& encryptedPayload) {
        std::string path = SO("/rest/v1/rpc/") + rpcName;
        std::string body = "{\"p_payload\":\"" + encryptedPayload + "\"}";

        ::WriteLog("[Auth] CallRPC -> %s", rpcName.c_str());
        std::string rawResp = HttpsPostAndroid(SUPABASE_HOST, path, body, SUPABASE_ANON_KEY);
        ::WriteLog("[Auth] Raw HTTP Response: %s", rawResp.c_str());

        // Supabase biasanya membungkus hasil dalam "..." atau langsung hex string
        // Hapus tanda kutip di awal dan akhir jika ada
        if (rawResp.size() >= 2 && rawResp.front() == '"') {
            rawResp = rawResp.substr(1);
            if (!rawResp.empty() && rawResp.back() == '"')
                rawResp.pop_back();
        }
        return rawResp;
    }

    // ── HELPER JSON PARSING ──
    static std::string GetJsonString(const std::string& json, const std::string& key) {
        std::string t1 = "\"" + key + "\":\"";
        std::string t2 = "\"" + key + "\": \"";
        size_t pos = json.find(t1);
        size_t tlen = t1.length();
        if (pos == std::string::npos) {
            pos = json.find(t2);
            tlen = t2.length();
        }
        if (pos == std::string::npos) return "";
        pos += tlen;
        size_t end = json.find("\"", pos);
        if (end == std::string::npos) return "";
        return json.substr(pos, end - pos);
    }

    static bool GetJsonBool(const std::string& json, const std::string& key) {
        return json.find("\"" + key + "\":true")   != std::string::npos ||
               json.find("\"" + key + "\": true")  != std::string::npos;
    }

    static std::string GetRealIP() {
        std::string json = HttpGetPublic(SO("http://ip-api.com/json/?fields=query,regionName,city"));
        if (json.empty()) return "UNKNOWN_IP";
        
        std::string ip = GetJsonString(json, "query");
        std::string region = GetJsonString(json, "regionName");
        std::string city = GetJsonString(json, "city");
        
        if (ip.empty()) return "UNKNOWN_IP";
        std::string result = ip;
        if (!region.empty() || !city.empty()) {
            result += " (";
            if (!city.empty()) result += city + ", ";
            if (!region.empty()) result += region;
            result += ")";
        }
        return result;
    }

    // ── API: LOGIN DENGAN KEY ──
    static std::string Login(const std::string& key_raw, const std::string& hwid_raw, const std::string& brand_raw) {
        std::string key = Trim(key_raw);
        std::string hwid = Trim(hwid_raw);
        std::string brand = Trim(brand_raw);
        std::string ip = GetRealIP();

        std::string plain = "{\"key\":\"" + key + "\",\"hwid\":\"" + hwid
                          + "\",\"brand\":\"" + brand + "\",\"ip\":\"" + ip + "\"}";
        std::string enc = EncryptPayload(plain);

        ::WriteLog("[Auth] Login Key: %s | HWID: %s", key.c_str(), hwid.c_str());
        std::string respEnc = CallRPC(SO("validate_license_enc"), enc);
        ::WriteLog("[Auth] Response Enc: %s", respEnc.c_str());

        if (respEnc.empty()) return "{\"valid\":false,\"reason\":\"HTTP_EMPTY\"}";
        
        // Jika server mengembalikan JSON (bukan hex string), itu adalah error HTTP / SQL
        size_t startJson = respEnc.find('{');
        if (startJson != std::string::npos) {
            ::WriteLog("[Auth] Server error: %s", respEnc.c_str());
            std::string safeError = respEnc.substr(startJson);
            std::replace(safeError.begin(), safeError.end(), '"', '\'');
            std::replace(safeError.begin(), safeError.end(), '\n', ' ');
            std::replace(safeError.begin(), safeError.end(), '\r', ' ');
            if (safeError.length() > 60) safeError = safeError.substr(0, 60) + "...";
            return "{\"valid\":false,\"reason\":\"" + safeError + "\"}";
        }

        std::string respPlain = DecryptPayload(respEnc);
        ::WriteLog("[Auth] Response Plain: %s", respPlain.c_str());

        if (respPlain.empty()) return "{\"valid\":false,\"reason\":\"DECRYPT_FAIL\"}";
        return respPlain;
    }

    // ── API: CONSUME TOKEN (ROLLING TOKEN / AUTO-LOGIN) ──
    static std::string ConsumeToken(const std::string& token_raw, const std::string& hwid_raw) {
        std::string token = Trim(token_raw);
        std::string hwid  = Trim(hwid_raw);
        std::string ip = GetRealIP();

        std::string plain = "{\"token\":\"" + token + "\",\"hwid\":\"" + hwid + "\",\"ip\":\"" + ip + "\"}";
        std::string enc   = EncryptPayload(plain);

        ::WriteLog("[Auth] ConsumeToken HWID: %s", hwid.c_str());
        std::string respEnc = CallRPC(SO("consume_token"), enc);
        if (respEnc.empty()) return "{\"valid\":false,\"reason\":\"server_error\"}";
        if (respEnc.find("\"error\"") != std::string::npos ||
            respEnc.find("\"message\"") != std::string::npos) {
            ::WriteLog("[Auth] ConsumeToken server error: %s", respEnc.c_str());
            return "{\"valid\":false,\"reason\":\"server_error\"}";
        }

        std::string respPlain = DecryptPayload(respEnc);
        ::WriteLog("[Auth] ConsumeToken Plain: %s", respPlain.c_str());
        if (respPlain.empty()) return "{\"valid\":false,\"reason\":\"server_error\"}";
        return respPlain;
    }

    // ── HELPER: BACA HWID DARI ANDROID ──
    static std::string GetHWID() {
        // Coba baca Android ID (unik per device)
        char buf[128] = {0};
        FILE* pipe = popen(SO("settings get secure android_id 2>/dev/null").c_str(), "r");
        if (pipe) {
            fgets(buf, sizeof(buf), pipe);
            pclose(pipe);
            buf[strcspn(buf, "\r\n")] = 0;
        }
        if (strlen(buf) >= 5) return std::string(buf);

        // Fallback: baca MAC address wlan0
        FILE* f = fopen(SO("/sys/class/net/wlan0/address").c_str(), "r");
        if (f) {
            fgets(buf, sizeof(buf), f);
            fclose(f);
            buf[strcspn(buf, "\r\n")] = 0;
            if (strlen(buf) >= 5) return std::string(buf);
        }
        return "UNKNOWN_HWID";
    }

    static std::string GetBrand() {
        char buf[128] = {0};
        FILE* pipe = popen(SO("getprop ro.product.brand 2>/dev/null").c_str(), "r");
        if (pipe) {
            fgets(buf, sizeof(buf), pipe);
            pclose(pipe);
            buf[strcspn(buf, "\r\n")] = 0;
        }
        return std::string(buf);
    }

    // ── HELPER: SIMPAN / BACA TOKEN ──
    static std::string LoadSavedToken() {
        FILE* f = fopen(SO("/data/local/tmp/k_tok.txt").c_str(), "r");
        if (!f) return "";
        char buf[512] = {0};
        fgets(buf, sizeof(buf), f);
        fclose(f);
        buf[strcspn(buf, "\r\n")] = 0;
        return std::string(buf);
    }

    static void SaveToken(const std::string& token) {
        FILE* f = fopen(SO("/data/local/tmp/k_tok.txt").c_str(), "w");
        if (f) {
            fputs(token.c_str(), f);
            fclose(f);
            chmod(SO("/data/local/tmp/k_tok.txt").c_str(), 0777);
        }
    }

} // namespace KiwAuth
