#include <sstream>
#include "../botan.hpp"
#include <fstream>
#include <string>
#include <cstring>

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
	unsgined char node1mac[6]={0x7a,0xf4,0xb3,0x1d,0x27,0x8e};
	botan::socket();
	address addr;
	std::ofstream o("packet");
	while(1){
		int size=botan::recv();
		if(!(std::memcmp(botan::buffer,node1mac,6)==0))
			continue;
		std::string tmp=std::string(reinterpret_cast<const char *>(botan::buffer+14),size-14);
		std::stringstream s(tmp);
		while(s>>tmp)
			o<<tmp+" ";
		o<<"| ";
		o.flush();
	}			
}
