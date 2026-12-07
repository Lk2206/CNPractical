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
    addr.sin_port = htons(8082);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(s, (sockaddr*)&addr, sizeof(addr));

    int n;
    cout << "Enter number of frames: ";
    cin >> n;

    int lost;
    cout << "Enter frame number to simulate loss (0 for none): ";
    cin >> lost;

    char buffer[100];

    for (int i = 1; i <= n; i++) {
        string frame = "Frame " + to_string(i);

        send(s, frame.c_str(), frame.size(), 0);

        int bytes = recv(s, buffer, sizeof(buffer) - 1, 0);

        if (bytes <= 0)
            break;

        buffer[bytes] = '\0';

        if (i == lost) {
            cout << "Simulated lost ACK for frame " << i << endl;

            send(s, frame.c_str(), frame.size(), 0);

            bytes = recv(s, buffer, sizeof(buffer) - 1, 0);

            if (bytes <= 0)
                break;

            cout << "Retransmitted frame " << i << endl;
        }

        cout << "ACK received for frame " << i << endl;
    }

    send(s, "END", 3, 0);

    closesocket(s);
    WSACleanup();

    return 0;
}