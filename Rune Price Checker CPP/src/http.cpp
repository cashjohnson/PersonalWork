#include "http.h"

#include <stdexcept>

#ifdef _WIN32

#include <windows.h>
#include <winhttp.h>

#include <memory>

namespace {

struct HandleCloser {
    void operator()(void* handle) const { WinHttpCloseHandle(handle); }
};
using Handle = std::unique_ptr<void, HandleCloser>;

[[noreturn]] void fail(const char* step) {
    throw std::runtime_error(std::string(step) + " failed (Windows error " +
                             std::to_string(GetLastError()) + ")");
}

// Hosts and paths used here are plain ASCII, so widening each char is enough.
std::wstring widen(const std::string& text) {
    return std::wstring(text.begin(), text.end());
}

}  // namespace

std::string httpsGet(const std::string& host, const std::string& path) {
    Handle session(WinHttpOpen(L"RunePriceChecker/1.0", WINHTTP_ACCESS_TYPE_DEFAULT_PROXY,
                               WINHTTP_NO_PROXY_NAME, WINHTTP_NO_PROXY_BYPASS, 0));
    if (!session) fail("Starting WinHTTP");
    WinHttpSetTimeouts(session.get(), 10000, 10000, 30000, 30000);

    Handle connection(WinHttpConnect(session.get(), widen(host).c_str(),
                                     INTERNET_DEFAULT_HTTPS_PORT, 0));
    if (!connection) fail("Connecting");

    Handle request(WinHttpOpenRequest(connection.get(), L"GET", widen(path).c_str(), nullptr,
                                      WINHTTP_NO_REFERER, WINHTTP_DEFAULT_ACCEPT_TYPES,
                                      WINHTTP_FLAG_SECURE));
    if (!request) fail("Creating the request");
    if (!WinHttpSendRequest(request.get(), WINHTTP_NO_ADDITIONAL_HEADERS, 0,
                            WINHTTP_NO_REQUEST_DATA, 0, 0, 0)) {
        fail("Sending the request");
    }
    if (!WinHttpReceiveResponse(request.get(), nullptr)) fail("Receiving the response");

    DWORD status = 0;
    DWORD statusSize = sizeof(status);
    if (!WinHttpQueryHeaders(request.get(),
                             WINHTTP_QUERY_STATUS_CODE | WINHTTP_QUERY_FLAG_NUMBER,
                             WINHTTP_HEADER_NAME_BY_INDEX, &status, &statusSize,
                             WINHTTP_NO_HEADER_INDEX)) {
        fail("Reading the status code");
    }
    if (status != 200) throw std::runtime_error("HTTP status " + std::to_string(status));

    std::string body;
    char buffer[8192];
    DWORD received = 0;
    do {
        if (!WinHttpReadData(request.get(), buffer, sizeof(buffer), &received)) {
            fail("Reading the response");
        }
        body.append(buffer, received);
    } while (received > 0);
    return body;
}

#else

#include <curl/curl.h>

#include <memory>

namespace {

size_t appendToBody(char* data, size_t size, size_t count, void* body) {
    static_cast<std::string*>(body)->append(data, size * count);
    return size * count;
}

}  // namespace

std::string httpsGet(const std::string& host, const std::string& path) {
    std::unique_ptr<CURL, decltype(&curl_easy_cleanup)> curl(curl_easy_init(), curl_easy_cleanup);
    if (!curl) throw std::runtime_error("Could not start libcurl");

    const std::string url = "https://" + host + path;
    std::string body;
    curl_easy_setopt(curl.get(), CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl.get(), CURLOPT_USERAGENT, "RunePriceChecker/1.0");
    curl_easy_setopt(curl.get(), CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(curl.get(), CURLOPT_CONNECTTIMEOUT, 10L);
    curl_easy_setopt(curl.get(), CURLOPT_TIMEOUT, 30L);
    curl_easy_setopt(curl.get(), CURLOPT_WRITEFUNCTION, appendToBody);
    curl_easy_setopt(curl.get(), CURLOPT_WRITEDATA, &body);

    const CURLcode result = curl_easy_perform(curl.get());
    if (result != CURLE_OK) throw std::runtime_error(curl_easy_strerror(result));

    long status = 0;
    curl_easy_getinfo(curl.get(), CURLINFO_RESPONSE_CODE, &status);
    if (status != 200) throw std::runtime_error("HTTP status " + std::to_string(status));
    return body;
}

#endif
