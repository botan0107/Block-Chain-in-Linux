#include <iostream>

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

int main(){
  	int opt;
	std::vector <UTXO*> utxo_ls;
	std::string tmp1, tmp2;
	std::cout<<"UTXOset: 1\nmakeTransaction: 2\nBlockchainStatus: 3\n";
	std::cout<<"enter: ";
	std::cin>>opt;
	switch(opt){
		case 1:
			
			break;
		case 2:
			utxo_ls.push_back(new UTXO);
			std::cout<<"wallet adress: ";
			std::cin>> tmp1;
			std::cout<<"value: ";
			std::cin>> tmp2;
			utxo_ls.push_back(new UTXO(tmp1,std::stoi(tmp2)));
			break;
		case 3:
			break;
		default:
			break;
	}

}
