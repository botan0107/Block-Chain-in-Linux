#include <sstream>
#include "../botan.hpp"
#include <fstream>
#include <string>
int main(){
  std::cout<<"start";
  botan::socket();
  std::ofstream o("packet.txt");
  while(1){
    int size=botan::recv();
    std::cout<<std::string(reinterpret_cast<const char *>(botan::buffer+14),size-14).c_str();
    std::string tmp=std::string(reinterpret_cast<const char *>(botan::buffer+14),size-14);
    o<<tmp;
    o<<" | ";
  }
}
