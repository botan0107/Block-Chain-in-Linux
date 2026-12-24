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
    std::string control_mac;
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
	botan::socket();
	int ifid=4;
	strt bcast;
	strt chk;
	address addr;
	strt st;
	botan::Header header;
	st.dt="";
	unsigned char empty_sig[256]={0};
	int fst=1;
	while(1){
		usleep(100000);
		std::string p="";
		p=get_cnt();
		if(p=="")
			continue;
		char port=p[0];
		std::cout<<"p: "<<p<<"\n";
		if(port=='1'){
			std::stringstream mac(p);
			mac>>addr.node1_mac; //port먼저 소비
			mac>>addr.node1_mac;
    			mac>>addr.node2_mac;
    			mac>>addr.node3_mac;
    			mac>>addr.node4_mac;
    			mac>>addr.control_mac;
    			mac>>addr.node1_addr;
    			mac>>addr.node2_addr;
    			mac>>addr.node3_addr;
    			mac>>addr.node4_addr;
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
			int tx_num=i/267;
			std::cout<<"\ni: "<<i<<"\n"<<std::flush;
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
			std::string payload="3 "+bcast.dt;
			std::cout<<"st.dt: "<<st.dt<<"\n";
			std::cout<<"bcast.dt: "<<bcast.dt<<"\n";
			//전파 전 들어온 port3 패킷 확인 후 실행
			botan::framing(ifid,addr.node2_mac,addr.node1_mac,payload);
			botan::framing(ifid,addr.node3_mac,addr.node1_mac,payload);
			botan::framing(ifid,addr.node4_mac,addr.node1_mac,payload);
			bcast.dt="";
			st.dt="";
		}
		else if(port=='3'){
			unsigned char a[32];
			unsigned char b[4];
			unsigned char c[4];
			int d=std::time(nullptr);
			for(int i=0;i<4;i++){
				int tmp=d<<8*(3-i);
				c[i]=tmp>>24;
			}
			chk.dt=p.substr(2,p.size()-2);
			chk.retriv_b("timestamp",b);
			if((b[0]!=c[0])||(b[1]!=c[1])||(b[2]!=c[2])){ //나머지 1바이트 다르면 오차 허용 X 약 0초~4분16초
				chk.dt="";
				continue;
			}
			if(!(chk.retriv_i("target_i")==header.target_i)){
				chk.dt="";
				continue;
			}
			
		}
		else{
			std::cout<<"port error";
			exit(0);
		}	
	
	}
}
