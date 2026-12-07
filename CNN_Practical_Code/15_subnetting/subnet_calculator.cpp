#include <iostream>
#include <sstream>
#include <string>
#include <cstdint>
using namespace std;
bool parseIP(const string&s,uint32_t&v){
 stringstream ss(s);string p;v=0;int count=0;
 while(getline(ss,p,'.')){if(p.empty()||std::stoi(p)<0||std::stoi(p)>255)return false;v=(v<<8)|(uint32_t)std::stoi(p);count++;}
 return count==4;
}
string ipstr(uint32_t x){return to_string((x>>24)&255)+"."+to_string((x>>16)&255)+"."+to_string((x>>8)&255)+"."+to_string(x&255);}
int main(){
 string ip;int prefix;cout<<"Enter IPv4 address: ";cin>>ip;cout<<"Enter prefix length (0-32): ";cin>>prefix;
 uint32_t addr;if(!parseIP(ip,addr)||prefix<0||prefix>32){cout<<"Invalid input\n";return 1;}
 uint32_t mask=prefix==0?0u:(0xFFFFFFFFu<<(32-prefix));uint32_t net=addr&mask,bcast=net|(~mask);
 cout<<"Subnet mask: "<<ipstr(mask)<<"\nNetwork ID: "<<ipstr(net)<<"\nBroadcast: "<<ipstr(bcast)<<"\n";
 if(prefix<=30)cout<<"Usable host range: "<<ipstr(net+1)<<" - "<<ipstr(bcast-1)<<"\nUsable hosts: "<<((1ULL<<(32-prefix))-2)<<"\n";
 else cout<<"Usable host range: point-to-point/single-address subnet; conventional usable-host count not shown\n";
}
