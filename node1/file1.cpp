#include <sstream>
#include "../botan.hpp"
#include <fstream>
#include <string>
#include <cstring>
int main(){
	botan::socket();
	std::ofstream o("packet");
	while(1){
		int size=botan::recv();
		std::string tmp=std::string(reinterpret_cast<const char *>(botan::buffer+14),size-14);
		std::stringstream s(tmp);
		if(tmp[0]=='1'){
			std::ofstream out("mac_addr");
			while(s>>tmp){
				out<<tmp+"\n";
			}
			out.close();
		}
		else{
			while(s>>tmp){
				o<<tmp+" ";
			}
			o<<"| ";
			o.flush();
		}			
	}
}
