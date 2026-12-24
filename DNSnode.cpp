#include <iostream>
#include <fstream>
#include <string>
#include "botan.hpp"
class address{
public:
    std::string node1_mac;
    std::string node2_mac;
    std::string node3_mac; 
    std::string node4_mac;
    std::string control_mac;
    std::string node1_addr;
    std::string node2_addr;
    std::string node3_addr;
    std::string node4_addr;
};

int main(){
    std::ifstream file("./DNSnode/DNS_setting.txt");
    std::string line;
    int ifid=12;
    address addr;
    file>>addr.node1_mac;
    file>>addr.node2_mac;
    file>>addr.node3_mac;
    file>>addr.node4_mac;
    file>>addr.control_mac;
    file>>addr.node1_addr;
    file>>addr.node2_addr;
    file>>addr.node3_addr;
    file>>addr.node4_addr;
    botan::socket();
    std::string payload="1 "+addr.node1_mac+" "+addr.node2_mac+" "+addr.node3_mac+" "+addr.node4_mac+" "+addr.control_mac+" "+addr.node1_addr+" "+addr.node2_addr+" "+addr.node3_addr+" "+addr.node4_addr+" ";
    botan::framing(ifid,addr.node1_mac,"1e119ed595af",payload);
    botan::framing(ifid,addr.node2_mac,"1e119ed595af",payload);
    botan::framing(ifid,addr.node3_mac,"1e119ed595af",payload);
    botan::framing(ifid,addr.node4_mac,"1e119ed595af",payload);
    botan::close_socket();
}
