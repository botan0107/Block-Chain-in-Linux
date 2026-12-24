#include <sstream>
#include "../botan.hpp"
#include <fstream>
#include <string>
int main(){
	botan::socket();
	std::ofstream o("packet");
	while(1){
		int size=botan::recv();
		std::string tmp=std::string(reinterpret_cast<const char *>(botan::buffer+14),size-14);
		std::stringstream s(tmp);
		while(s>>tmp)
			o<<tmp+" ";
		o<<"| ";
		o.flush();
	}			
}
