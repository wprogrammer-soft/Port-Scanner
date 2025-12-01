#include<iostream>
#include<winsock2.h>
#include<thread>
#include<ws2tcpip.h>
#include<mutex>
#include<vector>

#pragma comment(lib, "ws2_32.lib")

std::mutex mtx;

void scanPort(const std::string& ip, int port) {
    SOCKET sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (sock == INVALID_SOCKET) 
    return;

    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port);
    inet_pton(AF_INET, ip.c_str(), &addr.sin_addr);

    if (connect(sock, (sockaddr*)&addr, sizeof(addr)) == 0) {
        std::lock_guard<std::mutex> lock(mtx);
        std::cout << "Port " << port << " is open." << std::endl;
    }

    closesocket(sock);

}


int main() {
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);

    std::string targetIP = "10.0.0.1";


    std::vector<std::thread> threads;
    for (int port = 1; port <= 100; ++port) {
        threads.emplace_back(scanPort, targetIP, port);
    }

    for (auto& t : threads) t.join();


    WSACleanup();
    return 0;
    
 



