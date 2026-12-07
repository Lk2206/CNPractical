
#include <iostream>
using namespace std;

int main() {
    cout<<"Ethernet Header: 14 bytes";
    cout<<"\nIPv4 Header: 20 bytes (minimum)";
    cout<<"\nTCP Header: 20 bytes (minimum)";
    cout<<"\nUDP Header: 8 bytes";

    cout<<"\n\nPacket Formats:";
    cout<<"\nEthernet: MAC + MAC + Type + Data";
    cout<<"\nIP: Version + Source IP + Destination IP";
    cout<<"\nTCP: Port + Sequence + ACK + Flags";
    cout<<"\nUDP: Source Port + Destination Port + Length";
}
