#include <iostream>
#include <string>
#include "botan.hpp"
#include <cstring>
#include <fstream>
#include <vector>
#include "strt.hpp"
#include <cstdio>
#include <cstdlib>

std::string Get_addr(int i);
std::string sha32(std::string str);
class UTXO{ ////////////////////////utxo를 만들자마자 넣으면 X따로 거래 묶고 검증후 해야함 내가 직접 구조체 만들거임 html 같은
public:
    std::string address;
    int value;
    std::string UTXO_ID;
    std::string IN_UTXO_ID;
    unsigned char sig[256];
	UTXO(std::string addr,int v,unsigned char* sig_i,std::string In_ID){
		address=addr;
		value=v;
		UTXO_ID=(sha32(address+std::to_string(value))).substr(0,8);	
		std::memcpy(sig,sig_i,256);
		IN_UTXO_ID=In_ID;
	}
};


int main(){
  	int opt;
	strt st;
	int idx=0;
	unsigned char empty_sig[256]={0};
	std::vector <UTXO*> utxo_ls;
	std::string tmp,tmp2;
	utxo_ls.push_back(new UTXO(Get_addr(1),100,empty_sig,"")); //지갑주소 coinbase면 서명검증X
	while(1){
	std::cout<<"UTXOset: 1\nmakeTransaction: 2\nBlockchainStatus: 3\n";
	std::cout<<"enter: ";
	std::cin>>opt;
	switch(opt){
		case 1:{
			for(int i=0;i<utxo_ls.size();i++){
				std::cout<<"\nutxo_ls["<<i<<"]\n\t";
				std::cout<<"UTXO ID "<<utxo_ls[i]->UTXO_ID<<"\n\tINPUT UTXO ID "<<utxo_ls[i]->IN_UTXO_ID<<"\n\taddress "<<utxo_ls[i]->address<<"\n\tvalue "<<utxo_ls[i]->value<<"\n\n";
			}
			break;
		}
		case 2:{
			std::cout<<"wallet adress: ";
			std::cin>> tmp;
			st.add_str(std::to_string(idx)+"WalletAddress",tmp);
			int wn=1;
			while(wn<5){
				if(Get_addr(wn)==tmp)
					break;
				wn++;
			}
			std::cout<<"value: ";
			std::cin>> tmp;
			st.add_int(std::to_string(idx)+"Value",std::stoi(tmp));
			st.add_str(std::to_string(idx)+"UtxoId", sha32(st.retriv_s(std::to_string(idx) + "WalletAddress") + std::to_string(st.retriv_i(std::to_string(idx) + "Value"))));
			std::cout<<"InputUtxoId: ";
			std::cin>>tmp;
			st.add_str(std::to_string(idx)+"InputUtxoId",tmp);
			std::ifstream in2("./node"+std::to_string(wn)+"/sig", std::ios::binary);
			unsigned char array[256];
			in2.read(reinterpret_cast<char*>(array),256);
			st.add_bin(std::to_string(idx)+"Signature",array,256);
			idx++;
			break;
		}
		case 3:{
			std::cout<<st.dt;
			break;
		}
		default:
			exit(1);
			break;
	}
}
}
std::string sha32(std::string str){
	std::string cmd="echo \""+str+"\" | openssl dgst -sha256";
		FILE * f=popen(cmd.c_str(),"r");
		char buffer[100];
		fgets(buffer,sizeof(buffer),f);
		pclose(f);
		return std::string(buffer+17,64).substr(0,8);
}
std::string Get_addr(int i){
	std::string cmd="cat node"+std::to_string(i)+"/addr";
		FILE * f=popen(cmd.c_str(),"r");
		char buffer[9];
		fgets(buffer,sizeof(buffer),f);
		pclose(f);
		return std::string(buffer,8);
}
