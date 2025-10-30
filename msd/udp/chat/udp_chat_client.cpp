#include <iostream>
#include <cstring>
#include <arpa/inet.h>
#include <unistd.h>
using namespace std;

int main() {
    int sockfd;
    char buffer[1024];
    struct sockaddr_in serverAddr;
    socklen_t addr_size;

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");
    addr_size = sizeof(serverAddr);

    cout << "UDP Chat Client started..." << endl;

    while (true) {
        cout << "Client: ";
        cin.getline(buffer, 1024);
        sendto(sockfd, buffer, strlen(buffer) + 1, 0, (struct sockaddr*)&serverAddr, addr_size);

        if (strcmp(buffer, "bye") == 0)
            break;

        recvfrom(sockfd, buffer, 1024, 0, (struct sockaddr*)&serverAddr, &addr_size);
        cout << "Server: " << buffer << endl;

        if (strcmp(buffer, "bye") == 0)
            break;
    }

    close(sockfd);
    return 0;
}