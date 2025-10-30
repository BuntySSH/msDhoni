#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
using namespace std;

struct Account {
    int accNo;
    int pin;
    double balance;
};

int main() {
    Account accounts[5] = {
        {1001, 1111, 5000},
        {1002, 2222, 8000},
        {1003, 3333, 12000},
        {1004, 4444, 1500},
        {1005, 5555, 3000}
    };

    int server_fd, new_socket;
    struct sockaddr_in address;
    socklen_t addrlen = sizeof(address);
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(8082);

    bind(server_fd, (struct sockaddr*)&address, sizeof(address));
    listen(server_fd, 3);
    cout << "Waiting for client..." << endl;
    new_socket = accept(server_fd, (struct sockaddr*)&address, &addrlen);
    cout << "Client connected!" << endl;

    int data[3];
    read(new_socket, data, sizeof(data));
    int accNo = data[0], pin = data[1], amt = data[2];

    string response = "Invalid Account/PIN";

    for (auto &acc : accounts) {
        if (acc.accNo == accNo && acc.pin == pin) {
            if (acc.balance - amt >= 1000) {
                acc.balance -= amt;
                response = "Withdrawal successful. New Balance: " + to_string(acc.balance);
            } else {
                response = "Not enough balance.";
            }
            break;
        }
    }

    send(new_socket, response.c_str(), response.size(), 0);
    cout << response << endl;

    close(new_socket);
    close(server_fd);
    return 0;
}