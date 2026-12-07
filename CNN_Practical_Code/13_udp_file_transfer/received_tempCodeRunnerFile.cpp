#include <iostream>
#include <fstream>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET s = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_port = htons(8083);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    string filename;

    cout << "Enter file name: ";
    cin >> filename;

    ifstream file(filename, ios::binary);

    if (!file) {
        cout << "File not found!" << endl;
        closesocket(s);
        WSACleanup();
        return 1;
    }

    int len = sizeof(server);

    // Send filename
    sendto(s, filename.c_str(), filename.size(), 0,
           (sockaddr*)&server, len);

    char buffer[1024];

    cout << "Sending file..." << endl;

    // Send file data
    while (file.read(buffer, sizeof(buffer)) || file.gcount() > 0) {
        sendto(s, buffer, (int)file.gcount(), 0,
               (sockaddr*)&server, len);
    }

    // Send end signal
    sendto(s, "END", 3, 0, (sockaddr*)&server, len);

    file.close();

    cout << "File sent successfully!" << endl;

    closesocket(s);
    WSACleanup();

    return 0;
}