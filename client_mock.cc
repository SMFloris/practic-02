#include "client_mock.h"
#include <string>
#include "httplib.h"

using namespace httplib;

MockClient::MockClient(const std::string &host) : httplib::Client(host) {}

httplib::Result MockClient::Get(const std::string &path, httplib::DownloadProgress progress) {
    std::unique_ptr<Response> response = std::make_unique<Response>();
    response->status = 200;
    if (path == "/users?id=1") {
        response->body = R"([{"id": 1, "name": "Leanne Graham"}])";
    } else {
        response->body = std::string("[]");
    }
    return httplib::Result(std::move(response), Error::Success);
}

