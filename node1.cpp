#include <iostream>
#include "botan.hpp"
#include <string>
#include <fstream>
#include <cstring>
#include <vector>

std::string hash256(std::string str);
class UTXO{
public:
    std::string address;	
    int value;
    std::string UTXO_ID;
    std::string encrypto_sig;
	UTXO(std::string addr,int v){
		address=addr;
		value=v;
		UTXO_ID=hash256(address+std::to_string(value));		
	}
};

class address{
public:
    std::string node1_mac=std::string(12,'\0');
    std::string node2_mac=std::string(12,'\0');
    std::string node3_mac=std::string(12,'\0');
    std::string node4_mac=std::string(12,'\0');
    std::string node1_addr=std::string(8,'\0');
    std::string node2_addr=std::string(8,'\0');
    std::string node3_addr=std::string(8,'\0');
    std::string node4_addr=std::string(8,'\0');
};

int main(){
	botan::socket();
	address addr;
	char opt;
	while(1){
		botan::recv();
		port=botan::buffer[14];
		if(port=='1'){
			addr.node1_mac=std::string(botan::buffer+16,12);
			addr.node2_mac=std::string(botan::buffer+28,12);
			addr.node3_mac=std::string(botan::buffer+40,12);
			addr.node4_mac=std::string(botan::buffer+52,12);
			addr.node1_addr=std::string(botan::buffer+64,8);
			addr.node2_addr=std::string(botan::buffer+72,8);
			addr.node3_addr=std::string(botan::buffer+80,8);
			addr.node4_addr=std::string(botan::buffer+88,8);
		}
		else if(port=='2'){
			
		}
		else if(port=='3'){
		}
		else
			exit(0);
	
	}
	botan::recv();
	
}

std::string hash256(std::string str){
	std::string cmd="echo \""+str+"\" | openssl dgst -sha256";
		FILE * f=popen(cmd.c_str(),"r");
		char buffer[100];
		fgets(buffer,sizeof(buffer),f);
		pclose(f);
		return std::string(buffer+17,64);
}
