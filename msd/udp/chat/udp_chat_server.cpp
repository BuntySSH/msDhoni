#include <iostream>
#include <cstring>
#include <arpa/inet.h>
#include <unistd.h>
using namespace std;

int main() {
    int sockfd;
    char buffer[1024];
    struct sockaddr_in serverAddr, clientAddr;
    socklen_t addr_size;

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    bind(sockfd, (struct sockaddr*)&serverAddr, sizeof(serverAddr));
    addr_size = sizeof(clientAddr);

    cout << "UDP Chat Server started..." << endl;

    while (true) {
        recvfrom(sockfd, buffer, 1024, 0, (struct sockaddr*)&clientAddr, &addr_size);
        buffer[strlen(buffer)] = '\0';
        cout << "Client: " << buffer << endl;

        if (strcmp(buffer, "bye") == 0)
            break;

        cout << "Server: ";
        cin.getline(buffer, 1024);
        sendto(sockfd, buffer, strlen(buffer) + 1, 0, (struct sockaddr*)&clientAddr, addr_size);

        if (strcmp(buffer, "bye") == 0)
            break;
    }

    close(sockfd);
    return 0;
}