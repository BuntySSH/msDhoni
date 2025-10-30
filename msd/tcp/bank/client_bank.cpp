#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
using namespace std;

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in serv_addr;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(8082);
    inet_pton(AF_INET, "127.0.0.1", &serv_addr.sin_addr);
    connect(sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr));

    int accNo, pin, amt;
    cout << "Enter Account No: ";
    cin >> accNo;
    cout << "Enter PIN: ";
    cin >> pin;
    cout << "Enter Withdrawal Amount: ";
    cin >> amt;

    int data[3] = {accNo, pin, amt};
    send(sock, data, sizeof(data), 0);

    char buffer[256] = {0};
    read(sock, buffer, sizeof(buffer));
    cout << "Server: " << buffer << endl;

    close(sock);
    return 0;
}