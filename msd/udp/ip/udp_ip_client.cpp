#include <iostream>
#include <cstring>
#include <arpa/inet.h>
#include <unistd.h>
using namespace std;

int main() {
    int sockfd;
    char buffer[1024];
    struct sockaddr_in serverAddr;
    socklen_t addr_size = sizeof(serverAddr);

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8081);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    cout << "Enter IP Address: ";
    string ip;
    cin >> ip;
    sendto(sockfd, ip.c_str(), ip.size() + 1, 0, (struct sockaddr*)&serverAddr, addr_size);

    recvfrom(sockfd, buffer, 1024, 0, (struct sockaddr*)&serverAddr, &addr_size);
    cout << "From Server: " << buffer << endl;

    close(sockfd);
    return 0;
}