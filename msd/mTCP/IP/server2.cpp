#include <iostream>
#include <string>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
using namespace std;

string findClass(string ip) {
    int first = stoi(ip.substr(0, ip.find('.')));
    if (first >= 1 && first <= 126) return "Class A, Mask: 255.0.0.0";
    if (first >= 128 && first <= 191) return "Class B, Mask: 255.255.0.0";
    if (first >= 192 && first <= 223) return "Class C, Mask: 255.255.255.0";
    if (first >= 224 && first <= 239) return "Class D (Multicast)";
    if (first >= 240 && first <= 255) return "Class E (Reserved)";
    return "Invalid IP";
}

int main() {
    int serverSocket, clientSocket;
    char buffer[1024];
    serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddr, clientAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8081);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr));
    listen(serverSocket, 1);
    cout << "Server ready..." << endl;

    socklen_t addr_size = sizeof(clientAddr);
    clientSocket = accept(serverSocket, (struct sockaddr*)&clientAddr, &addr_size);

    recv(clientSocket, buffer, sizeof(buffer), 0);
    cout << "Received IP: " << buffer << endl;

    string result = findClass(buffer);
    send(clientSocket, result.c_str(), result.size(), 0);

    close(clientSocket);
    close(serverSocket);
    return 0;
}