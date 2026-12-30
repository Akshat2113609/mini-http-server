#include <bits/stdc++.h>
#include <winsock2.h>
#include <ws2tcpip.h>
using namespace std;

int main(){
    // init the Winsock library
    WSADATA wsaData ;
    int init = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if(init !=0){
        cerr << "WSAStartup failed: " << init << "\n";
        return 1;
    }

    //create socket and check the errors
    SOCKET soc = socket(AF_INET,SOCK_STREAM, IPPROTO_TCP);
    // AF_INET = IPv4
    // SOCK_STREAM =  connection-oriented byte stream
    // IPPROTO_TCP = TCP protocol
    if(soc == INVALID_SOCKET){
        std::cerr << "Error at socket(): " << WSAGetLastError() << "\n";
        WSACleanup();
        return 1;
    }
    cout << "Socket created successfully.\n";

    //bind
    int port = 8080;
    // initialize the service struct
    sockaddr_in service{};
    service.sin_family = AF_INET;
    service.sin_addr.s_addr = htonl(INADDR_ANY);
    service.sin_port = htons(port);
    if(bind(soc,(SOCKADDR*)&service, sizeof(service)) == SOCKET_ERROR){
        cerr << "bind() failed: " << WSAGetLastError() << "\n";
        closesocket(soc);
        WSACleanup();
        return 1;
    }
    else{
        cout << "bind done!" <<endl;
    }

    // listen for a request
    if(listen(soc,1) == SOCKET_ERROR){
        cerr << "listen() failed: " << WSAGetLastError() << "\n";
        closesocket(soc);
        WSACleanup();
        return 1;
    }
    else{
        cout << "listen() is working" << endl;
    }

    // accept the connection
    SOCKET acceptSocket;
    acceptSocket = accept(soc , NULL,NULL);
    if(acceptSocket == INVALID_SOCKET){
        cerr << "accept() failed: " << WSAGetLastError() << "\n";
        closesocket(soc);
        WSACleanup();
        return 1;
    }
    else{
        cout << "accept() is working" << endl;
    }

    // recieve the data
    char receiveBuffer[200] = "";
    int recBytes = recv(acceptSocket,receiveBuffer,sizeof(receiveBuffer)-1,0);
    if(recBytes<0){
        cerr << "Client sending error: " << WSAGetLastError() <<endl;
        return 1;
    }
    else{
        cout << "message recieved successfully! "<<endl;
    }
    stringstream ss(receiveBuffer);
    string method;
    string path;
    string version;
    ss >> method >> path >> version;
    cout << "method is: " << method <<endl;
    cout << "path is: " << path <<endl;
    cout << "version is: " << version <<endl;

    string body;
    int statusCode = 200;
    string statusText = "OK";
    if(method == "GET"){
        if(path == "/"){
            body = "Hello from C++ server!";
        }
        else if(path == "/health"){
            body = "Server is healthy!";
        }
        else if(path == "/about"){
            body = "A small c++ server";
        }
        else{
            body = "Page not found!";
            statusCode = 404;
            statusText = "Not Found!";
        }
    }

    string servermessage = "HTTP/1.1 " + to_string(statusCode) + " " + statusText + "\r\n" +
    "Content-Type: text/plain\r\n" +
    "Content-Length: " + to_string(body.size()) + "\r\n" +
    "Connection: close\r\n" +
    "\r\n" +
    body;

    int byte = send(acceptSocket,servermessage.c_str(),static_cast<int>(servermessage.size()),0);
            if(byte == SOCKET_ERROR){
                cerr << "Send() failed: " << WSAGetLastError() << "\n";
                closesocket(acceptSocket);
                WSACleanup();
                return 1;
            }

    closesocket(soc);
    WSACleanup();
    return 0;

}