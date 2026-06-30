#include <iostream>
#include <string>
#include <sstream>
#include <thread>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#pragma comment(lib, "Ws2_32.lib")
#include "Cache.hpp
#else
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#define SOCKET int
#define INVALID_SOCKET -1
#define SOCKET_ERROR -1
#define closesocket close
#endif

using namespace std;

void handleClient(SOCKET clientSocket, LRUCache& cache) {
    char buffer[512];
    int bytesReceived = recv(clientSocket, buffer, 512, 0);
    if (bytesReceived > 0) {
        string message(buffer, bytesReceived);
        
        stringstream ss(message);
        string command, key, value;
        ss >> command >> key;
        string reply;
        if (command == "SET") {
            ss >> value;
            cache.set(key, value);
            reply = "OK\n";
        }
        else if (command == "GET") {
            string cachedVal = cache.get(key);
            if (cachedVal.empty()) {
                reply = "ERR: Key not found\n";
            } else {
                reply = cachedVal + "\n";
            }
        }
        else if (command == "DEL") {
            bool deleted = cache.del(key);
            if (deleted) {
                reply = "OK\n";
            } else {
                reply = "ERR: Key not found\n";
            }
        }
        else {
            reply = "ERR: Unknown command\n";
        }
        send(clientSocket, reply.c_str(), reply.length(), 0);
    }
    closesocket(clientSocket);
}


int main() {
#ifdef _WIN32
    WSADATA wsaData;
    int iResult = WSAStartup(MAKEWORD(2,2), &wsaData);
    if (iResult != 0) {
        cerr << "Winsock Initialisation Failed: " << iResult << endl;
        return 1;
    }
#endif

    SOCKET listenSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (listenSocket == INVALID_SOCKET) {
        cerr << "Socket creation failed" << endl;
#ifdef _WIN32
        WSACleanup();
#endif
        return 1;
    }

    sockaddr_in service;
    service.sin_family = AF_INET;
    service.sin_addr.s_addr = INADDR_ANY;
    service.sin_port = htons(5000);
    
    if (bind(listenSocket, (sockaddr*)&service, sizeof(service)) == SOCKET_ERROR) {
        cerr << "Bind failed" << endl;
        closesocket(listenSocket);
#ifdef _WIN32
        WSACleanup();
#endif
        return 1;
    }

    if (listen(listenSocket, SOMAXCONN) == SOCKET_ERROR) {
        cerr << "Listen Failed" << endl;
        closesocket(listenSocket);
#ifdef _WIN32
        WSACleanup();
#endif
        return 1;
    }
    cout << "Cache Server is listening on port 5000..." << endl;

   LRUCache cache(100);
   while(true){
    SOCKET clientSocket=accept(listenSocket,NULL,NULL);
    if(clienSocket==INVALID_SOCKET){
        cerr<<"Accept Failed"<<endl;
        continue;
    }
        thread(handleClient, clientSocket, ref(cache)).detach();
   }
        closesocket(listenSocket);
#ifdef _WIN32
    WSACleanup();
#endif
    return 0;
}