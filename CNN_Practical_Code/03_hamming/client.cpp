
#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

void generateHamming(string data, string &code) {

    int h[8] = {0};

    h[3] = data[0] - '0';
    h[5] = data[1] - '0';
    h[6] = data[2] - '0';
    h[7] = data[3] - '0';

    h[1] = h[3] ^ h[5] ^ h[7];
    h[2] = h[3] ^ h[6] ^ h[7];
    h[4] = h[5] ^ h[6] ^ h[7];

    code = "";

    for (int i = 1; i <= 7; i++)
        code += char(h[i] + '0');
}

int main() {

    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(clientSocket, (sockaddr*)&server, sizeof(server));

    string data, code;

    cout << "Enter 4 data bits: ";
    cin >> data;

    if (data.length() != 4 ||
        data.find_first_not_of("01") != string::npos) {
        cout << "Invalid input.";
        closesocket(clientSocket);
        WSACleanup();
        return 0;
    }

    generateHamming(data, code);

    cout << "Generated Hamming Code: " << code << endl;

    send(clientSocket, code.c_str(), code.length(), 0);

    closesocket(clientSocket);
    WSACleanup();

    return 0;
}