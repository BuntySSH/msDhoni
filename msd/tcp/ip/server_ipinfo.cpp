#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
using namespace std;

string getClass(unsigned char firstOctet) {
    if (firstOctet <= 127) return "A";
    if (firstOctet <= 191) return "B";
    if (firstOctet <= 223) return "C";
    if (firstOctet <= 239) return "D";
    return "E";
}

string getDefaultMask(string cls) {
    if (cls == "A") return "255.0.0.0";
    if (cls == "B") return "255.255.0.0";
    if (cls == "C") return "255.255.255.0";
    return "N/A";
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    socklen_t addrlen = sizeof(address);
    char buffer[100];

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(8081);

    bind(server_fd, (struct sockaddr*)&address, sizeof(address));
    listen(server_fd, 3);
    cout << "Waiting for connection..." << endl;
    new_socket = accept(server_fd, (struct sockaddr*)&address, &addrlen);
    cout << "Client connected!" << endl;

    read(new_socket, buffer, 100);
    cout << "Received IP: " << buffer << endl;

    unsigned char firstOctet = atoi(strtok(buffer, "."));
    string cls = getClass(firstOctet);
    string mask = getDefaultMask(cls);

    string result = "Class: " + cls + "\nDefault Mask: " + mask + "\n";
    send(new_socket, result.c_str(), result.size(), 0);

    close(new_socket);
    close(server_fd);
    return 0;
}