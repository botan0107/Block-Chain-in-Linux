#include <iostream>
#include <string>
#include "botan.hpp"

std::string Get_addr(int i);
class UTXO{
public:
    std::string address;
    int value;
    std::string UTXO_ID;
    std::string IN_UTXO_ID;
    char sig[256];
	UTXO(std::string addr,int v,char sig_i[256]){
		address=addr;
		value=v;
		UTXO_ID=hash256(address+std::to_string(value));	
		sig=sig_i;
	}
};

int main(){
  	int opt;
	
	std::vector <UTXO*> utxo_ls;
	std::string tmp1, tmp2;
	utxo_ls.push_back(new UTXO("coinbase",100)); //지갑주소 coinbase면 서명검증X
	std::cout<<"UTXOset: 1\nmakeTransaction: 2\nBlockchainStatus: 3\n";
	std::cout<<"enter: ";
	std::cin>>opt;
	switch(opt){
		case 1:
			
			break;
		case 2:
			
			std::cout<<"wallet adress: ";
			std::cin>> tmp1;
			std::cout<<"value: ";
			std::cin>> tmp2;
			utxo_ls.push_back(new UTXO(tmp1,std::stoi(tmp2)));
			int n;
			for(int i=1;i<5;i++){
				if(tmp1==Get_addr(i)){
					n=i;
					break;
				}
			}
			char 
			break;
		case 3:
			break;
		default:
			break;
	}
}

std::string Get_addr(int i){
	std::string cmd="cat node"+std::to_string(i)+"/addr";
		FILE * f=popen(cmd.c_str(),"r");
		char buffer[9];
		fgets(buffer,sizeof(buffer),f);
		pclose(f);
		return std::string(buffer,buffer+8);
}
