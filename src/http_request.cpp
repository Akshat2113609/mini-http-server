#include "http_request.h"

HTTPRequest::HTTPRequest(){
    method = "";
    path = "";
    version = "";
}

void HTTPRequest::parseRequest(const char Buffer[200]){
        std::stringstream ss(Buffer);
        ss >> method >> path >> version;
        std::cout << "method is: " << method <<std::endl;
        std::cout << "path is: " << path <<std::endl;
        std::cout << "version is: " << version <<std::endl;
}
std::string HTTPRequest::getVersion(){
    return version;
}

std::string HTTPRequest::getMethod(){
    return method;
}

std::string HTTPRequest::getPath(){
    return path;
}