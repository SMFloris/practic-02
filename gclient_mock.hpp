#pragma once

#include <string>
#include <gmock/gmock.h>
#include "httplib.h"

using namespace httplib;

class GMockClient : public httplib::Client {
public:
    GMockClient(const std::string &host) : httplib::Client(host) {};
    MOCK_METHOD(httplib::Result, Get, (const std::string &path, httplib::DownloadProgress progress), ());
};
