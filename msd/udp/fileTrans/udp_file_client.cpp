#include <iostream>
#include <fstream>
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
    serverAddr.sin_port = htons(8082);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    cout << "Enter filename to download: ";
    string filename;
    cin >> filename;
    sendto(sockfd, filename.c_str(), filename.size() + 1, 0, (struct sockaddr*)&serverAddr, addr_size);

    ofstream outfile("client_copy.txt");
    while (true) {
        recvfrom(sockfd, buffer, 1024, 0, (struct sockaddr*)&serverAddr, &addr_size);
        if (strcmp(buffer, "file-not-found") == 0) {
            cout << "File not found on server." << endl;
            break;
        }
        if (strcmp(buffer, "EOF") == 0)
            break;
        cout << buffer;
        outfile << buffer;
    }

    cout << "\nFile copied successfully." << endl;
    outfile.close();
    close(sockfd);
    return 0;
}