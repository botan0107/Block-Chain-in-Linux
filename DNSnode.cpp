#include <iostream>
#include <fstream>
#include <string>
#include "botan.hpp"
class address{
public:
    std::string node1_mac=std::string(12,'\0');
    std::string node2_mac=std::string(12,'\0');
    std::string node3_mac=std::string(12,'\0');
    std::string node4_mac=std::string(12,'\0');
    std::string DNS_mac=std::string(12,'\0');
    std::string node1_addr=std::string(8,'\0');
    std::string node2_addr=std::string(8,'\0');
    std::string node3_addr=std::string(8,'\0');
    std::string node4_addr=std::string(8,'\0');
};

int main(){
    std::ifstream file("./DNSnode/DNS_setting.txt");
    std::string line;
    int ifid=12;
    std::cin>>ifid;
    address addr;
    std::getline(file, addr.node1_mac);
    std::getline(file, addr.node2_mac);
    std::getline(file, addr.node3_mac);
    std::getline(file, addr.node4_mac);
    std::getline(file, addr.DNS_mac);
    std::getline(file, addr.node1_addr);
    std::getline(file, addr.node2_addr);
    std::getline(file, addr.node3_addr);
    std::getline(file, addr.node4_addr);
    botan::socket();
    std::string payload="1 "+addr.node1_mac+addr.node2_mac+addr.node3_mac+addr.node4_mac+addr.node1_addr+addr.node2_addr+addr.node3_addr+addr.node4_addr;
    botan::framing(ifid,addr.node1_mac,addr.DNS_mac,payload);
    botan::close_socket();
}
