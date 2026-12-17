#include <iostream>
#include <string>
#include "botan.hpp"
#include <cstring>
#include <fstream>
#include <vector>
std::string Get_addr(int i);
std::string hash256(std::string str);
class UTXO{ ////////////////////////utxo를 만들자마자 넣으면 X따로 거래 묶고 검증후 해야함 내가 직접 구조체 만들거임 html 같은
public:
    std::string address;
    int value;
    std::string UTXO_ID;
    std::string IN_UTXO_ID;
    char sig[256];
	UTXO(std::string addr,int v,char* sig_i,std::string In_ID){
		address=addr;
		value=v;
		UTXO_ID=hash256(address+std::to_string(value));	
		std::memcpy(sig,sig_i,256);
		IN_UTXO_ID=In_ID;
	}
};


int main(){
  	int opt;
	char empty_sig[256]={0};
	std::vector <UTXO*> utxo_ls;
	std::string tmp1, tmp2,tmp3;
	utxo_ls.push_back(new UTXO(Get_addr(1),100,empty_sig,"")); //지갑주소 coinbase면 서명검증X
	std::cout<<"UTXOset: 1\nmakeTransaction: 2\nBlockchainStatus: 3\n";
	std::cout<<"enter: ";
	std::cin>>opt;
	switch(opt){
		case 1:{
			for(int i=0;i<utxo_ls.size();i++){
				std::cout<<"\nutxo_ls["<<i<<"]\n\t";
				std::cout<<"UTXO ID "<<utxo_ls[i]->UTXO_ID<<"\n\tINPUT UTXO ID "<<utxo_ls[i]->IN_UTXO_ID<<"\n\taddress "<<utxo_ls[i]->address<<"\n\tvalue "<<utxo_ls[i]->value;
			}
			break;
		}
		case 2:{
			
			std::cout<<"wallet adress: ";
			std::cin>> tmp1;
			std::cout<<"value: ";
			std::cin>> tmp2;
			std::cout<<"INPUT UTXO ID: ";
			std::cin>>tmp3;
			int n=0;
			for(int i=1;i<5;i++){
				if(tmp1==Get_addr(i)){
					n=i;
					break;
				}
			}
			char sig_i[256];
			std::ifstream in("./node"+std::to_string(n)+"/sig", std::ios::binary);
			if (!in)
				exit(0);
			in.read(sig_i, 256);
			utxo_ls.push_back(new UTXO(tmp1,std::stoi(tmp2),sig_i,tmp3));
			break;
		}
		case 3:{
			break;
		}
		default:
			break;
	}
}
std::string hash256(std::string str){
	std::string cmd="echo \""+str+"\" | openssl dgst -sha256";
		FILE * f=popen(cmd.c_str(),"r");
		char buffer[100];
		fgets(buffer,sizeof(buffer),f);
		pclose(f);
		return std::string(buffer+17,64);
}
std::string Get_addr(int i){
	std::string cmd="cat node"+std::to_string(i)+"/addr";
		FILE * f=popen(cmd.c_str(),"r");
		char buffer[9];
		fgets(buffer,sizeof(buffer),f);
		pclose(f);
		return std::string(buffer,buffer+8);
}
