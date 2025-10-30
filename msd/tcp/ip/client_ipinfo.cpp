#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
using namespace std;

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(8081);
    inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);
    connect(sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr));

    string ip;
    cout << "Enter IP address: ";
    cin >> ip;
    send(sock, ip.c_str(), ip.size(), 0);

    char buffer[256] = {0};
    read(sock, buffer, sizeof(buffer));
    cout << "From server:\n" << buffer << endl;

    close(sock);
    return 0;
}