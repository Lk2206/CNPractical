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
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(s, (sockaddr*)&addr, sizeof(addr));

    int n, window;

    cout << "Enter number of frames: ";
    cin >> n;

    cout << "Enter window size: ";
    cin >> window;

    int i = 1;
    char buffer[100];

    while (i <= n) {
        int end = min(i + window - 1, n);

        for (int j = i; j <= end; j++) {
            string frame = "Frame " + to_string(j);

            send(s, frame.c_str(), frame.size(), 0);

            int bytes = recv(s, buffer, sizeof(buffer) - 1, 0);

            if (bytes <= 0)
                return 0;

            buffer[bytes] = '\0';

            cout << "ACK received for " << buffer << endl;
        }

        i = end + 1;
    }

    send(s, "END", 3, 0);

    closesocket(s);
    WSACleanup();

    return 0;
}