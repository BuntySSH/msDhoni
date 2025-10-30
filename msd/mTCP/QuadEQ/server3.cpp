#include <iostream>
#include <cmath>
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
    serverAddr.sin_port = htons(8082);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr));
    listen(serverSocket, 1);
    cout << "Server ready..." << endl;

    socklen_t addr_size = sizeof(clientAddr);
    clientSocket = accept(serverSocket, (struct sockaddr*)&clientAddr, &addr_size);

    recv(clientSocket, buffer, sizeof(buffer), 0);
    double a, b, c;
    sscanf(buffer, "%lf %lf %lf", &a, &b, &c);

    string result;
    double d = b*b - 4*a*c;
    if (d > 0) result = "Real roots.";
    else if (d == 0) result = "Equal roots.";
    else result = "Complex roots.";

    send(clientSocket, result.c_str(), result.size(), 0);

    close(clientSocket);
    close(serverSocket);
    return 0;
}