#include <iostream>
#include <string>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
using namespace std;

int main() {
    int serverSocket, clientSocket;
    char buffer[1024];
    serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddr, clientAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr));
    listen(serverSocket, 1);

    cout << "Server waiting for client..." << endl;
    socklen_t addr_size = sizeof(clientAddr);
    clientSocket = accept(serverSocket, (struct sockaddr*)&clientAddr, &addr_size);

    while (true) {
        memset(buffer, 0, sizeof(buffer));
        recv(clientSocket, buffer, sizeof(buffer), 0);
        cout << "Client: " << buffer << endl;
        if (strcmp(buffer, "exit") == 0) break;

        cout << "Server: ";
        string msg;
        getline(cin, msg);
        send(clientSocket, msg.c_str(), msg.size(), 0);
        if (msg == "exit") break;
    }

    close(clientSocket);
    close(serverSocket);
    return 0;
}