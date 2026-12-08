
#include <iostream>
#include <winsock2.h>
#include <string>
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
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr*)&addr, sizeof(addr));
    listen(s, 1);

    cout << "Waiting for client...\n";

    SOCKET c = accept(s, NULL, NULL);

    int received[100] = {0};
    int lost = 0;
    bool dropped = false;

    string msg;

    // Receive loss configuration
    if (!readLine(c, msg))
    cout << "Client disconnected!\n";

    if (msg.substr(0, 5) == "LOSS ")
        lost = stoi(msg.substr(5));

    cout << "Simulated lost frame: "
         << lost << endl;

    int expected = 1;

    while (readLine(c, msg)) {

        if (msg == "END")
            break;

        if (msg.empty() || msg[0] != 'F')
            continue;

        int frameNo = stoi(msg.substr(1));

        // Simulate frame loss once
        if (frameNo == lost && !dropped) {

            cout << "Frame " << frameNo
                 << " lost! No ACK sent.\n";

            dropped = true;
            continue;
        }

        if (received[frameNo] == 0) {

            received[frameNo] = 1;

            cout << "Received Frame "
                 << frameNo << endl;
        }
        else {
            cout << "Duplicate Frame "
                 << frameNo << " discarded.\n";
        }

        // Buffer out-of-order frames
        while (received[expected])
            expected++;

        // Send individual ACK
        sendLine(c, "ACK " + to_string(frameNo));

        cout << "ACK sent for Frame "
             << frameNo << endl;
    }

    cout << "\nCommunication completed.\n";

cleanup:
    closesocket(c);
    closesocket(s);
    WSACleanup();

    return 0;
}
