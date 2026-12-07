#include <iostream>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8081);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr*)&addr, sizeof(addr));
    listen(s, 1);

    cout << "Waiting for client...\n";

    SOCKET c = accept(s, NULL, NULL);

    char buffer[100];

    while (true) {
        int bytes = recv(c, buffer, sizeof(buffer) - 1, 0);

        if (bytes <= 0)
            break;

        buffer[bytes] = '\0';

        if (string(buffer) == "END")
            break;

        cout << "Received: " << buffer << endl;

        send(c, buffer, bytes, 0);
    }

    closesocket(c);
    closesocket(s);
    WSACleanup();

    return 0;
}