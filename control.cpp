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
			int i=1;
			char buffer[50];
			while(1){
				std::string cmd="cat node"+std::to_string(i)+"/addr";
				FILE * f=popen(cmd.c_str(),"r");
				fgets(buffer,sizeof(buffer),f);
				tmp2=std::string(buffer,buffer+7);
				if(tmp2==tmp1)
					break;
				else
					i++;
			}
			
			pclose(f);
			break;
		case 3:
			break;
		default:
			break;
	}

}
