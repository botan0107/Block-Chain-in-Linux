#include <iostream>
#include <unistd.h>
#include "../botan.hpp"
#include <string>
#include <cstring>
#include "../strt.hpp"
#include <sstream>
#include "../PoW.hpp"
#include <ctime>
#include <fstream>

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
    std::string node1_mac;
    std::string node2_mac;
    std::string node3_mac;
    std::string node4_mac;
    std::string node1_addr;
    std::string node2_addr;
    std::string node3_addr;
    std::string node4_addr;
};
std::string get_cnt() {
	std::ifstream in("packet");
	if(in.peek()==-1)
		return "";
	std::string tmp1, tmp2, tmp3;
	tmp1="";
	tmp2="";
	tmp3="";
	while (1) {
		in >> tmp2;
		if (tmp2 == "|") {
			tmp2 = "";
			while (in >> tmp3) {
				tmp2 += tmp3 + " ";
			}
			std::ofstream out("packet");
			out << tmp2;
			out.close();
			return tmp1;
		}
		tmp1+=tmp2;
		tmp1 += " ";
	}
}
int main(){
	address addr;
	strt st;
	botan::Header header;
	st.dt="";
	while(1){
		usleep(200000);
		std::string p="";
		p=get_cnt();
		if(p=="")
			continue;
		char port=p[0];
		std::cout<<port<<"\n";
		if(port=='1'){
			addr.node1_mac=p.substr(2,12);
			addr.node2_mac=p.substr(14,12);
			addr.node3_mac=p.substr(26,12);
			addr.node4_mac=p.substr(38,12);
			addr.node1_addr=p.substr(50,8);
			addr.node2_addr=p.substr(58,8);
			addr.node3_addr=p.substr(66,8);
			addr.node4_addr=p.substr(74,8);
		}
		else if(port=='2'){
			std::string tmp="";
			int i=0;
			st.dt+=p.substr(2,p.size()-2)+" ";			
			std::stringstream ss(st.dt);
			while(ss>>tmp)
				i++;
			int tx_num=i/265;
			if(tx_num<5)
				continue;
			std::cout<<st.dt;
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
		else{
			std::cout<<"port error";
			exit(0);
		}	
	
	}
}
