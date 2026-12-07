#include <iostream>
#include <fstream>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET s = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in server, client;
    server.sin_family = AF_INET;
    server.sin_port = htons(8083);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr*)&server, sizeof(server));

    cout << "UDP Server waiting..." << endl;

    char buffer[1024];
    int len = sizeof(client);

    // Receive filename
    int n = recvfrom(s, buffer, sizeof(buffer) - 1, 0,
                     (sockaddr*)&client, &len);

    if (n <= 0) {
        cout << "Filename not received!" << endl;
        closesocket(s);
        WSACleanup();
        return 1;
    }

    buffer[n] = '\0';
    string filename = buffer;

    ofstream file("received_" + filename, ios::binary);

    if (!file) {
        cout << "Cannot create file!" << endl;
        closesocket(s);
        WSACleanup();
        return 1;
    }

    cout << "Receiving: " << filename << endl;

    // Receive file data
    while (true) {
        n = recvfrom(s, buffer, sizeof(buffer), 0,
                     (sockaddr*)&client, &len);

        if (n <= 0)
            continue;

        if (n == 3 && string(buffer, 3) == "END")
            break;

        file.write(buffer, n);
    }

    file.close();

    cout << "File received successfully!" << endl;

    closesocket(s);
    WSACleanup();

    return 0;
}