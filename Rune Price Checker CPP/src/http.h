#pragma once

#include <string>

// Downloads `path` from `host` over HTTPS and returns the response body.
// Throws std::runtime_error if the request fails or the status is not 200.
std::string httpsGet(const std::string& host, const std::string& path);
