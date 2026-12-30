#include <bits/stdc++.h>
#include <winsock2.h>
#include <ws2tcpip.h>
using namespace std;
int main(){
    WSADATA wsaData ;
    int init = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if(init !=0){
        cerr << "WSAStartup failed: " << init << "\n";
        return 1;
    }

    SOCKET clientSoc = socket(AF_INET,SOCK_STREAM, IPPROTO_TCP);
    // AF_INET = IPv4
    // SOCK_STREAM =  connection-oriented byte stream
    // IPPROTO_TCP = TCP protocol
    if(clientSoc == INVALID_SOCKET){
        std::cerr << "Error at socket(): " << WSAGetLastError() << "\n";
        WSACleanup();
        return 1;
    }
    cout << "Socket created successfully.\n";
    //connect
    int port = 8080;
    // initialize the service struct
    sockaddr_in clientservice{};
    clientservice.sin_family = AF_INET;
    clientservice.sin_addr.s_addr = inet_addr("127.0.0.1");
    clientservice.sin_port = htons(port);
    if(connect(clientSoc,(SOCKADDR*)&clientservice, sizeof(clientservice)) == SOCKET_ERROR){
        cerr << "connect() failed: " << WSAGetLastError() << "\n";
        closesocket(clientSoc);
        WSACleanup();
        return 1;
    }
    else{
        cout << "connect() done!" <<endl;
    }
    // send message to server
    // char message[200];
    // cin >> message;
    const string request =
    "GET /about HTTP/1.1\r\n"
    "Host: localhost:8080\r\n"
    "Connection: close\r\n"
    "\r\n";
    int byte = send(clientSoc, request.c_str(), static_cast<int>(request.size()), 0);
    if(byte == SOCKET_ERROR){
        cerr << "Send() failed: " << WSAGetLastError() << "\n";
        closesocket(clientSoc);
        WSACleanup();
        return 1;
    }
    else{
        cout << "message send successfully !" <<endl;
    }

    // recieve message from server
    char receiveBuffer[200] = "";
    int recBytes = recv(clientSoc,receiveBuffer,200,0);
    if(recBytes<0){
        cerr << "Server sending error: " << WSAGetLastError() <<endl;
        return 1;
    }
    else{
        cout << " server message recieved successfully! " << receiveBuffer <<endl;
    }
}