#include <iostream>
#include <cstring>
#include <arpa/inet.h>
#include <unistd.h>
using namespace std;

string getClass(string ip) {
    int first = stoi(ip.substr(0, ip.find('.')));
    if (first >= 1 && first <= 126) return "Class A";
    else if (first >= 128 && first <= 191) return "Class B";
    else if (first >= 192 && first <= 223) return "Class C";
    else if (first >= 224 && first <= 239) return "Class D";
    else if (first >= 240 && first <= 255) return "Class E";
    else return "Invalid";
}

string getMask(string cls) {
    if (cls == "Class A") return "255.0.0.0";
    if (cls == "Class B") return "255.255.0.0";
    if (cls == "Class C") return "255.255.255.0";
    return "N/A";
}

int main() {
    int sockfd;
    char buffer[1024];
    struct sockaddr_in serverAddr, clientAddr;
    socklen_t addr_size = sizeof(clientAddr);

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8081);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    bind(sockfd, (struct sockaddr*)&serverAddr, sizeof(serverAddr));
    cout << "UDP IP Server started..." << endl;

    recvfrom(sockfd, buffer, 1024, 0, (struct sockaddr*)&clientAddr, &addr_size);
    string ip(buffer);
    cout << "Received IP: " << ip << endl;

    string cls = getClass(ip);
    string mask = getMask(cls);

    string result = "Class: " + cls + ", Default Mask: " + mask;
    sendto(sockfd, result.c_str(), result.size() + 1, 0, (struct sockaddr*)&clientAddr, addr_size);

    close(sockfd);
    return 0;
}