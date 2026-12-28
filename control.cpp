#include <iostream>
#include <string>
#include "botan.hpp"
#include <cstring>
#include <fstream>
#include <vector>
#include "strt.hpp"
#include <cstdio>
#include <cstdlib>

std::string Get_addr(int i){
	std::string cmd="cat node"+std::to_string(i)+"/addr";
		FILE * f=popen(cmd.c_str(),"r");
		char buffer[9];
		fgets(buffer,sizeof(buffer),f);
		pclose(f);
		return std::string(buffer,8);
}
std::string sha32(std::string str){
	std::string cmd="printf \""+str+"\" | openssl dgst -sha256";
		FILE * f=popen(cmd.c_str(),"r");
		char buffer[100];
		fgets(buffer,sizeof(buffer),f);
		pclose(f);
		return std::string(buffer+17,64).substr(0,8);
}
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
address addr;
int Get_node(std::string addr1){
	if(addr1==addr.node1_addr)
		return 1;
	if(addr1==addr.node2_addr)
		return 2;
	if(addr1==addr.node3_addr)
		return 3;
	if(addr1==addr.node4_addr)
		return 4;
	return 0;
}
class UTXO{
public:
    std::string address="";
    int value=0;
    std::string UTXO_ID="";
    std::string IN_UTXO_ID="";
	int commission=0;
	unsigned char pubkey[451]={0};
	UTXO(std::string addr,int v,std::string In_ID,unsigned char p[451],int idx){
		address=addr;
		value=v;
		UTXO_ID=sha32(address+std::to_string(value)+std::to_string(idx));	
		IN_UTXO_ID=In_ID;
		std::memcpy(pubkey,p,451);
	}
};
int main(){
	std::ifstream file("./DNSnode/DNS_setting.txt");
    int ifid=14;
	file>>addr.node1_mac;
	file>>addr.node2_mac;
	file>>addr.node3_mac;
	file>>addr.node4_mac;
	file>>addr.control_mac;
  	file>>addr.node1_addr;
  	file>>addr.node2_addr;
  	file>>addr.node3_addr;
  	file>>addr.node4_addr;
	file.close();
	int opt;
	strt st;
	int idx=1;
	botan::socket();
	unsigned char empty_sig[256]={0};
	unsigned char pb_[451]={0};
	std::vector <UTXO*> utxo_ls;
	std::string tmp;
	std::ifstream pb("./node1/pub",std::ios::binary);
	pb.read(reinterpret_cast<char*>(pb_), 451);
 	utxo_ls.push_back(new UTXO(Get_addr(1),1000,"coinbase",pb_,0)); //input utxo id가 coinbase면 서명검증X
	std::cout<<utxo_ls[0]->UTXO_ID<<"\n";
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
				while(1){
					std::cout<<"wallet adress: ";
					std::cin>> tmp;
					if(Get_node(tmp)==0){
						std::cout<<"no such address, enter again";
						continue;
					}
					else
						break;
				}
				st.add_str(std::to_string(idx)+"WalletAddress",tmp);
				std::cout<<"value: ";
				std::cin>> tmp;
				st.add_int(std::to_string(idx)+"Value",std::stoi(tmp));
				st.add_str(std::to_string(idx)+"UtxoId", sha32(st.retriv_s(std::to_string(idx) + "WalletAddress") + std::to_string(st.retriv_i(std::to_string(idx) + "Value"))+std::to_string(idx)));
				// int flg=0;
				// while(1){
				// 	std::cout<<"InputUtxoId: ";
				// 	std::cin>>tmp;
				// 	for(int j=0;j<utxo_ls.size();j++){
				// 		if(utxo_ls[j]->UTXO_ID==tmp){
				// 			flg=1;
				// 			break;
				// 		}
				// 	}
				// 	if(flg!=1)
				// 		std::cout<<"no such utxo id, enter again\n";
				// 	else
				// 		break;
				// }
				std::cout<<"InputUtxoId: ";
				std::cin>>tmp;
				st.add_str(std::to_string(idx)+"InputUtxoId",tmp);
				int ind;
				for(int j=0;j<utxo_ls.size();j++){
					if(utxo_ls[j]->UTXO_ID==st.retriv_s(std::to_string(idx)+"InputUtxoId")){
						ind=j;
					}
				}
				std::string cmd="printf "+ st.retriv_s(std::to_string(idx)+"UtxoId") +" | openssl dgst -sign ./node"+std::to_string(Get_node(utxo_ls[ind]->address))+"/prv > ./node"+std::to_string(Get_node(utxo_ls[ind]->address))+"/sig"; 
				system(cmd.c_str());
				std::ifstream in2("./node"+std::to_string(Get_node(utxo_ls[ind]->address))+"/sig", std::ios::binary);
				unsigned char array[256];
				in2.read(reinterpret_cast<char*>(array),256);
				st.add_bin(std::to_string(idx)+"Signature",array,256);
				std::cout<<"commission: ";
				std::cin>>tmp;
				st.add_int(std::to_string(idx)+"Commission",std::stoi(tmp));
				idx++;
				std::string payload="@ "+st.dt;
				botan::framing(ifid,addr.node1_mac,"4a9eb73a18de",payload);
				botan::framing(ifid,addr.node2_mac,"4a9eb73a18de",payload);
				botan::framing(ifid,addr.node3_mac,"4a9eb73a18de",payload);
				botan::framing(ifid,addr.node4_mac,"4a9eb73a18de",payload);
				st.dt="";
				break;
			}
			case 3:{
				break;
			}
			default:
				exit(1);
				break;
		}
}
}

