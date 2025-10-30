#include <iostream>
#include <fstream>
#include <cstring>
#include <arpa/inet.h>
#include <unistd.h>
using namespace std;

int main() {
    int sockfd;
    char buffer[1024];
    struct sockaddr_in serverAddr, clientAddr;
    socklen_t addr_size = sizeof(clientAddr);

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8082);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    bind(sockfd, (struct sockaddr*)&serverAddr, sizeof(serverAddr));
    cout << "UDP File Server started..." << endl;

    recvfrom(sockfd, buffer, 1024, 0, (struct sockaddr*)&clientAddr, &addr_size);
    string filename(buffer);
    cout << "Requested file: " << filename << endl;

    ifstream infile(filename);
    if (!infile) {
        string msg = "file-not-found";
        sendto(sockfd, msg.c_str(), msg.size() + 1, 0, (struct sockaddr*)&clientAddr, addr_size);
        close(sockfd);
        return 0;
    }

    while (!infile.eof()) {
        infile.read(buffer, 10);
        int bytes = infile.gcount();
        buffer[bytes] = '\0';
        sendto(sockfd, buffer, bytes + 1, 0, (struct sockaddr*)&clientAddr, addr_size);
    }

    string done = "EOF";
    sendto(sockfd, done.c_str(), done.size() + 1, 0, (struct sockaddr*)&clientAddr, addr_size);
    infile.close();
    close(sockfd);
    return 0;
}