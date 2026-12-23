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
std::streampos pos = 0;
std::string get_cnt() {
	std::ifstream in("packet");
	in.seekg(pos, std::ios::beg);
	std::string tmp = "";
	std::string a = "";
	while (in >> tmp) {
		if (!(tmp == "|")) {
			a += tmp + " ";
		}
		else {
			pos = in.tellg();
			return a;
		}
	}
	return "";
}
int main(){
	strt bcast;
	address addr;
	strt st;
	botan::Header header;
	st.dt="";
	unsigned char empty_sig[256]={0};
	int fst=1;
	while(1){
		usleep(200000);
		std::string p="";
		p=get_cnt();
		if(p=="")
			continue;
		char port=p[0];
		if(port=='1'){
			addr.node1_mac=p.substr(2,12);
			addr.node2_mac=p.substr(14,12);
			addr.node3_mac=p.substr(26,12);
			addr.node4_mac=p.substr(38,12);
			addr.node1_addr=p.substr(50,8);
			addr.node2_addr=p.substr(58,8);
			addr.node3_addr=p.substr(66,8);
			addr.node4_addr=p.substr(74,8);
			std::ofstream f("mac.txt");
			f<<addr.node1_mac+"\n";
			f<<addr.node2_mac+"\n";
			f<<addr.node3_mac+"\n";
			f<<addr.node4_mac+"\n";
			f.close();
		}
		else if(port=='2'){
			std::string tmp="";
			int i=0;
			if(fst){ //coinbase 거래
				st.add_str("0WalletAddress",addr.node1_addr);
				st.add_int("0Value",10);
				st.add_str("0UtxoId",botan::sha32(st.retriv_s("0WalletAddress")+std::to_string(st.retriv_i("0Value"))));
				std::string coinbase="coinbase";
				st.add_str("0InputUtxoId",coinbase);
				st.add_bin("0Signature",empty_sig,256);
				st.add_int("0Commission",0);
				fst=0;
			}
			st.dt+=p.substr(2,p.size()-2)+" ";  ////////거래를 보내는 법좀 고안해봐  mtu떄매 제한있음
			std::stringstream ss(st.dt);
			while(ss>>tmp)
				i++;
			std::cout<<"st.dt: "<<st.dt<<"\n";
			std::cout<<"i: "<<i<<"\n";
			int tx_num=i/267;
			std::cout<<"tx_num: "<<tx_num<<"\n";
			if(tx_num<4)
				continue;
			fst=1;
			header.init_timestamp(std::time(nullptr));
			tmp=botan::merkle_tree(st.dt,tx_num);
			botan::hash_to_char(tmp,header.merkle_root);
			header.init();
			botan::solve(header);
			header.init();
			std::cout<<"solved\n";
			bcast.add_bin("version",header.version,4);
			bcast.add_bin("prev_hash",header.prev_hash,32);
			bcast.add_bin("merkle_root",header.merkle_root,32);
			bcast.add_bin("timestamp",header.timestamp,4);
			bcast.add_bin("target",header.target,4);
			bcast.add_int("target_i",header.target_i);
			bcast.add_bin("nonce",header.nonce,4);
			bcast.add_bin("header_b",header.header_b,80);
			bcast.add_str("hash",header.hash);
			st.dt="";
			std::cout<<"bcast.dt: "<<bcast.dt<<"\n";
		}
		else if(port=='3'){
			
		}
		else{
			std::cout<<"port error";
			exit(0);
		}	
	
	}
}
