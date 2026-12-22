#include <iostream>
#include "../botan.hpp"
#include <string>
#include <cstring>
#include "../strt.hpp"
#include <sstream>
#include "../PoW.hpp"
#include <ctime>

class UTXO{
public:
    std::string address;
    int value;
    std::string UTXO_ID;
    std::string IN_UTXO_ID;
    unsigned char sig[256];
	UTXO(std::string addr,int v,unsigned char* sig_i,std::string In_ID){
		address=addr;
		value=v;
		UTXO_ID=(botan::sha32(address+std::to_string(value))).substr(0,8);	
		std::memcpy(sig,sig_i,256);
		IN_UTXO_ID=In_ID;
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
	strt st;
	while(1){
		int size=botan::recv();
		char port=botan::buffer[14];
		if(port=='1'){
			addr.node1_mac=std::string(reinterpret_cast<const char*>(botan::buffer+16),12);
			addr.node2_mac=std::string(reinterpret_cast<const char*>(botan::buffer+28),12);
			addr.node3_mac=std::string(reinterpret_cast<const char*>(botan::buffer+40),12);
			addr.node4_mac=std::string(reinterpret_cast<const char*>(botan::buffer+52),12);
			addr.node1_addr=std::string(reinterpret_cast<const char*>(botan::buffer+64),8);
			addr.node2_addr=std::string(reinterpret_cast<const char*>(botan::buffer+72),8);
			addr.node3_addr=std::string(reinterpret_cast<const char*>(botan::buffer+80),8);
			addr.node4_addr=std::string(reinterpret_cast<const char*>(botan::buffer+88),8);
			std::cout<<"recidved";
		}
		else if(port=='2'){
			st.dt=std::string(reinterpret_cast<const char*>(botan::buffer+16),size - 16);
			std::stringstream ss(st.dt);
			std::string tmp="";
			int i=0;
			while(ss>>tmp)
				i++;
			int tx_num=i/265;
			botan::Header header;
			header.init_timestamp(std::time(nullptr));
			tmp=botan::merkle_tree(st.dt,tx_num);
			botan::hash_to_char(tmp,header.merkle_root);
			header.init();
			botan::solve(header);
			std::cout<<"\n\nheader: ";
			for(int c:header.header_b)
				std::cout<<" "<<c;
			std::cout << "\n\nhash: " << header.hash << '\n';
	std::cout << "target_i: " << header.target_i << '\n';

	std::cout << "version:";
	for (int c : header.version)
    	std::cout << " " << c;
	std::cout << '\n';

	std::cout << "prev_hash:";
	for (int c : header.prev_hash)
    	std::cout << " " << c;
	std::cout << '\n';
	std::cout << "merkle_root:";
	for (int c : header.merkle_root)
    	std::cout << " " << c;
	std::cout << '\n';
	std::cout << "timestamp:";
	for (int c : header.timestamp)
    	std::cout << " " << c;
	std::cout << '\n';

	std::cout << "target:";
	for (int c : header.target)
   	 std::cout << " " << c;
	std::cout << '\n';

	std::cout << "nonce:";
	for (int c : header.nonce)
    	std::cout << " " << c;
	std::cout << '\n';

	std::cout << "header_b:";
	for (int c : header.header_b)
   		std::cout << " " << c;
	std::cout << '\n';
			exit(0);
		}
		else if(port=='3'){
		}
		else
			exit(0);
	
	}
}
