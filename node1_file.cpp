#include <sstream>
#include "../botan.hpp"
#include <fstream>
#include <string>
int main(){
  botan::socket();
  std::ofstream o("packet");
  std::string mac="7af4b31d278e";
  while(1){
    int size=botan::recv();
    if(!(mac==std::string(reinterpret_cast<const char *>(botan::buffer),12)))
      continue;
    std::string tmp=std::string(reinterpret_cast<const char *>(botan::buffer+14),size-14);
    o<<tmp;
    o<<" | ";
    o.flush();
  }
}
