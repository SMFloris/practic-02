#pragma once

#include <string>
#include "httplib.h"

using namespace httplib;

class MockClient : public httplib::Client {
public:
    MockClient(const std::string &host);
    httplib::Result Get(const std::string &path, httplib::DownloadProgress progress = nullptr);
};
