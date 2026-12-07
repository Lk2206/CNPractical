
#include <iostream>
#include <winsock2.h>
#include <windows.h>
#include <vector>
#include <string>

using namespace std;

struct Client
{
    sockaddr_in addr;
};

vector<Client> clients;
CRITICAL_SECTION cs;

bool sameClient(sockaddr_in a, sockaddr_in b)
{
    return a.sin_addr.s_addr == b.sin_addr.s_addr &&
           a.sin_port == b.sin_port;
}

DWORD WINAPI receiveMessages(LPVOID lp)
{
    SOCKET serverSocket = (SOCKET)lp;
    char buffer[1024];

    while (true)
    {
        sockaddr_in clientAddr;
        int len = sizeof(clientAddr);

        int n = recvfrom(serverSocket, buffer, sizeof(buffer),
                         0, (sockaddr*)&clientAddr, &len);

        if (n == SOCKET_ERROR)
            continue;

        string msg(buffer, n);

        cout << "Client: " << msg << endl;

        EnterCriticalSection(&cs);

        bool found = false;

        for (int i = 0; i < clients.size(); i++)
        {
            if (sameClient(clients[i].addr, clientAddr))
                found = true;
        }

        if (!found)
        {
            Client c;
            c.addr = clientAddr;
            clients.push_back(c);
            cout << "New client registered!" << endl;
        }

        string reply = "Client: " + msg;

        for (int i = 0; i < clients.size(); i++)
        {
            if (!sameClient(clients[i].addr, clientAddr))
            {
                sendto(serverSocket, reply.c_str(), reply.length(),
                       0, (sockaddr*)&clients[i].addr,
                       sizeof(clients[i].addr));
            }
        }

        LeaveCriticalSection(&cs);
    }

    return 0;
}

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    InitializeCriticalSection(&cs);

    SOCKET serverSocket = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8085);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    if (bind(serverSocket, (sockaddr*)&serverAddr,
             sizeof(serverAddr)) == SOCKET_ERROR)
    {
        cout << "Bind failed!" << endl;
        closesocket(serverSocket);
        DeleteCriticalSection(&cs);
        WSACleanup();
        return 1;
    }

    cout << "UDP Chat Server Started!" << endl;
    cout << "Waiting for messages..." << endl;

    HANDLE hThread = CreateThread(
        NULL, 0, receiveMessages,
        (LPVOID)serverSocket, 0, NULL
    );

    if (hThread != NULL)
        WaitForSingleObject(hThread, INFINITE);

    if (hThread != NULL)
        CloseHandle(hThread);

    closesocket(serverSocket);
    DeleteCriticalSection(&cs);
    WSACleanup();

    return 0;
}