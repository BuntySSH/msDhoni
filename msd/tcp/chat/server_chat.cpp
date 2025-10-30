#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
using namespace std;

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    socklen_t addrlen = sizeof(address);
    char buffer[1024];

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(8080);

    bind(server_fd, (struct sockaddr*)&address, sizeof(address));
    listen(server_fd, 3);
    cout << "Waiting for connection..." << endl;
    new_socket = accept(server_fd, (struct sockaddr*)&address, &addrlen);
    cout << "Client connected!" << endl;

    while (true) {
        memset(buffer, 0, sizeof(buffer));
        read(new_socket, buffer, 1024);
        if (strcmp(buffer, "exit") == 0) {
            cout << "Client ended chat." << endl;
            break;
        }
        cout << "Client: " << buffer << endl;

        cout << "Server: ";
        string msg;
        getline(cin, msg);
        send(new_socket, msg.c_str(), msg.size(), 0);
    }
    close(new_socket);
    close(server_fd);
    return 0;
}