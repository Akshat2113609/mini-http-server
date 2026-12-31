#ifndef HTTP_REQUEST_H
#define HTTP_REQUEST_H

#include <bits/stdc++.h>

class HTTPRequest{
    public:
        HTTPRequest();
        void parseRequest(const char receiveBuffer[200]);
        std::string getMethod();
        std::string getPath();
        std::string getVersion();
    private:
        std::string method;
        std::string path;
        std::string version;
};
#endif