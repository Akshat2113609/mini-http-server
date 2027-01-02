#include <bits/stdc++.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include "http_request.h"
using namespace std;


bool sendAll(SOCKET clientSocket, const std::string& data) {
    
    int expectedBytes = static_cast<int>(data.size());
    int totalSent = 0;
    while(totalSent < expectedBytes){
        int remainingBytes = expectedBytes - totalSent;
        int byte = send(
            clientSocket,
            data.c_str()+totalSent,
            remainingBytes,
            0
        );

        if (byte == SOCKET_ERROR) {
            cerr << "Send failed: " << WSAGetLastError() << endl;
            return false;
        }
        else if(byte == 0){
            cout << "No data to send!"<<endl;
            return false;
        }
        totalSent+=byte;
        cout << "totalSent: "<<totalSent<<endl;
    }
        return true;
}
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
    while(true){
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
        if(recBytes == SOCKET_ERROR){
            cerr << "Client sending error: " << WSAGetLastError() <<endl;
            return 1;
        }
        else if(recBytes == 0){
            cout << "client disconnected!" <<endl;
            continue ;
        }
        else{
            cout << "message recieved successfully! "<<endl;
        }
        HTTPRequest httpr = HTTPRequest();
        httpr.parseRequest(receiveBuffer);
        string body;
        int statusCode = 200;
        string statusText = "OK";
        if(httpr.getMethod() == "GET"){
            if(httpr.getPath() == "/"){
                body = "Hello from C++ server!";
            }
            else if(httpr.getPath() == "/health"){
                body = "Server is healthy!";
            }
            else if(httpr.getPath() == "/about"){
                body = "A small c++ server";
            }
            else{
                body = "Page not found!";
                statusCode = 404;
                statusText = "Not Found";
            }
        }
        else{
            body = "Method Not Allowed";
            statusCode = 405;
            statusText = "Method Not Allowed";
        }

        string servermessage = "HTTP/1.1 " + to_string(statusCode) + " " + statusText + "\r\n" +
        "Content-Type: text/plain\r\n" +
        "Content-Length: " + to_string(body.size()) + "\r\n" +
        "Connection: close\r\n" +
        "\r\n" +
        body;
        if(!sendAll(acceptSocket,servermessage.c_str())){
            cerr << "Send failed: " << WSAGetLastError() << endl;
        }
        closesocket(acceptSocket);
    }


    closesocket(soc);
    WSACleanup();
    return 0;

}