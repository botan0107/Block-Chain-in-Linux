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
};
int main(){
  botan::socket();
  address addr;
  std::ifstream in("mac.txt");
  in>>addr.node1_mac;
  in>>addr.node2_mac;
  in>>addr.node3_mac;
  in>>addr.node4_mac;
  in.close();
  unsigned char node2_mac[6];
  std::string tmp;
  for(int i=0;i<6;i++){
      tmp=addr.node2_mac.substr(0+(2*i),2);
      node2_mac[i]=std::stoi(tmp,nullptr,16);
  }
  std::ofstream o("node2_packet");
  unsigned char mac[6]={0x7a,0xf4,0xb3,0x1d,0x27,0x8e};
  while(1){
    int size=botan::recv();
    if(!(0==std::memcmp(mac,botan::buffer,6))||!(0==memcmp(node2_mac,botan::buffer+6,6))) 
   	 continue;
    std::string tmp=std::string(reinterpret_cast<const char *>(botan::buffer+14),size-14);
    o<<tmp;
    o<<" | ";
    o.flush();
  }
}
