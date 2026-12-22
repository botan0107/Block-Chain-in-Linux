#include <sstream>
#include "../botan.hpp"
#include <fstream>
#include <string>
int main(){
  std::cout<<"start";
  botan::socket();
  std::ofstream o("packet.txt");
  std::cout<<"0";
  while(1){
    std::cout<<"1";
    int size=botan::recv();
    std::cout<<"2";
    std::string tmp=std::string(reinterpret_cast<const char *>(botan::buffer+14),size-14);
    std::cout<<"3"; 
    o<<tmp;
    o<<" | ";
  }
}
