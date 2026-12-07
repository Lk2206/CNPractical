
#include <iostream>
#include <winsock2.h>

using namespace std;

int main()
{
    WSADATA wsa;
    char domain[100];

    // Initialize Winsock
    WSAStartup(MAKEWORD(2, 2), &wsa);

    cout << "Enter domain name: ";
    cin >> domain;

    // DNS lookup
    struct hostent *host = gethostbyname(domain);

    if (host == NULL)
    {
        cout << "DNS Lookup Failed!" << endl;
    }
    else
    {
        struct in_addr **address;
        address = (struct in_addr **)host->h_addr_list;

        cout << "\nDomain Name: " << domain << endl;
        cout << "IP Address: " << inet_ntoa(*address[0]) << endl;
    }

    WSACleanup();

    return 0;
}