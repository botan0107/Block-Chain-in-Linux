#include <sstream>
#include "../botan.hpp"
#include <fstream>
#include <string>
#include <cstdlib>
int main(){
  system("> packet");
  botan::socket();
  std::ofstream o("packet",std::ios::app);
  while(1){
    int size=botan::recv();
    std::string tmp=std::string(reinterpret_cast<const char *>(botan::buffer+14),size-14);
    o<<tmp;
    o<<" | ";
    o.flush();
  }
}
