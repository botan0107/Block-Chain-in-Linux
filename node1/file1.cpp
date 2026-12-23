#include <sstream>
#include "../botan.hpp"
#include <fstream>
#include <string>
#include <cstring>
int main(){
  botan::socket();
  std::ofstream o("packet");
  unsigned char mac[6]={0x7a,0xf4,0xb3,0x1d,0x27,0x8e};
  while(1){
    int size=botan::recv();
    if(!(0==std::memcmp(mac,botan::buffer,6)))
   	 continue;
    std::string tmp=std::string(reinterpret_cast<const char *>(botan::buffer+14),size-14);
    std::cout<<"packet: "<<tmp<<"\n";
    o<<tmp;
    o<<" | ";
    o.flush();
  }
}
