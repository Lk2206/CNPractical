
#include <iostream>
#include <winsock2.h>
#include <string>
#include <algorithm>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

string pending = "";

bool sendLine(SOCKET s, string msg) {
    msg += "\n";
    int sent = 0;

    while (sent < (int)msg.size()) {
        int n = send(s, msg.c_str() + sent,
                     (int)msg.size() - sent, 0);
        if (n <= 0) return false;
        sent += n;
    }
    return true;
}

bool readLine(SOCKET s, string &msg) {
    while (true) {
        size_t pos = pending.find('\n');

        if (pos != string::npos) {
            msg = pending.substr(0, pos);
            pending.erase(0, pos + 1);
            return true;
        }

        char buffer[256];
        int n = recv(s, buffer, sizeof(buffer), 0);

        if (n <= 0) return false;

        pending.append(buffer, n);
    }
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8082);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(s, (sockaddr*)&addr, sizeof(addr))
        == SOCKET_ERROR) {
        cout << "Connection failed!\n";
        closesocket(s);
        WSACleanup();
        return 1;
    }

    int n, window, lost;

    cout << "Enter number of frames: ";
    cin >> n;

    cout << "Enter window size: ";
    cin >> window;

    cout << "Enter frame number to simulate loss (0 for none): ";
    cin >> lost;

    if (n < 1 || n > 99 || window < 1 ||
        window > n || lost < 0 || lost > n) {
        cout << "Invalid input!\n";
        closesocket(s);
        WSACleanup();
        return 1;
    }

    // Configure frame loss
    sendLine(s, "LOSS " + to_string(lost));

    // Set 2-second ACK timeout
    DWORD timeout = 2000;
    setsockopt(s, SOL_SOCKET, SO_RCVTIMEO,
               (char*)&timeout, sizeof(timeout));

    int ack[100] = {0};
    int base = 1;

    while (base <= n) {

        int end = min(base + window - 1, n);

        cout << "\nWindow: " << base
             << " to " << end << endl;

        // Send all frames in current window
        for (int i = base; i <= end; i++) {
            if (!ack[i]) {
                sendLine(s, "F" + to_string(i));
                cout << "Sent Frame " << i << endl;
            }
        }

        // Receive ACKs
        while (true) {

            bool complete = true;

            for (int i = base; i <= end; i++) {
                if (!ack[i]) {
                    complete = false;
                    break;
                }
            }

            if (complete)
                break;

            string response;

            if (readLine(s, response)) {

                if (response.substr(0, 4) == "ACK ") {

                    int a = stoi(response.substr(4));

                    if (a >= base && a <= end && !ack[a]) {
                        ack[a] = 1;

                        cout << "ACK received for Frame "
                             << a << endl;
                    }
                }
            }
            else {

                cout << "ACK timeout!\n";

                // Retransmit only missing frames
                for (int i = base; i <= end; i++) {
                    if (!ack[i]) {
                        sendLine(s, "F" + to_string(i));

                        cout << "Retransmitting Frame "
                             << i << endl;
                    }
                }
            }
        }

        // Slide window
        while (base <= n && ack[base])
            base++;

        cout << "Window moved forward.\n";
    }

    cout << "\nAll frames transmitted successfully!\n";

    sendLine(s, "END");

    closesocket(s);
    WSACleanup();

    return 0;
}
