#pragma once
#include "strt.hpp"
#include <vector>
#include <sstream>
#include <ctime>
#include <string>
#include <cstring>
#include <fstream>
#include <cstdio>
#include "../SHA256"

namespace botan{
class Header{
public:
	unsigned char hash[32];
	unsigned char version[4]={0};
	unsigned char prev_hash[32]={0};
	unsigned char merkle_root[32];
	unsigned char timestamp[4];
	unsigned char target[4]={0xff,0xff,0x9f,0x00};  //traget,nonce는 리틀엔디언 방식
	unsigned int target_i=0x009fffff;
	unsigned char nonce[4]={0};
	unsigned char header_b[80];
	void init(){
		for(int i=0;i<80;i++){
			if(i<=3)
				header_b[i]=version[i];
			else if(i<=35)
				header_b[i]=prev_hash[i-4];
			else if(i<=67)
				header_b[i]=merkle_root[i-36];
			else if(i<=71)
				header_b[i]=timestamp[i-68];
			else if(i<=75)
				header_b[i]=target[i-72];
			else if(i<=79)
				header_b[i]=nonce[i-76];
		}
	}
	void init_timestamp(unsigned int a){
		for(int i=0;i<4;i++){
			unsigned int tmp=a<<8*(3-i);
			timestamp[i]=tmp>>24;
		}
	}
	void init_merkleroot(Header &other,std::string a){
		for(int i=0;i<32;i++){
			other.merkle_root[i]=a[i];
		}
	}
};
void operator|(Header& other, int idx) {
    other.nonce[idx] += 1;
}
void solve(Header& other){
	std::string hash_;
	std::ofstream out("Header.bin",std::ios::binary);
	int i=0;
	int j=0;//처음에는 nonce올리지 않기위함
	while(1){
		i=0;
		for(unsigned char c:other.nonce){
			if(j==0){
				j++;
				break;
			}
			if(c==0xff){
				other.nonce[i]=0;
				i++;
				continue;
			}
			else{
				other|i; //nonce수정객체 | nonce인덱스
				break;
			}
			
		}
		other.init();
		sha256(other.header_b,80,other.hash);
		sha256(other.hash,32,other.hash);
		int flg=0;
		unsigned int a=(static_cast<unsigned int>(other.hash[3]) << 24)|(static_cast<unsigned int>(other.hash[2]) << 16)|(static_cast<unsigned int>(other.hash[1]) << 8)|(static_cast<unsigned int>(other.hash[0]));
		if(other.target_i>=a){
			flg=1;
		}
		if(flg){
			other.init();
			break;		
		}
		else{
			if(other.nonce[0]==0xff&&other.nonce[1]==0xff&&other.nonce[2]==0xff&&other.nonce[3]==0xff){ //다 돌아도 몾찾은 경우 
				other.nonce[0]=0;
				other.nonce[1]=0;
				other.nonce[2]=0;
				other.nonce[3]=0;
				other.init_timestamp(std::time(nullptr));
				other.init();	
				j=0;
			}
		}
	}
}
std::string merkle_tree(std::string dt_,int num){
	strt st;
    st.dt=dt_;
    std::vector <std::string> TX;
    std::stringstream s(st.dt);
    std::string tmp1="";
    std::string tmp2="";
    for(int i=0;i<num;i++){
        for(int j=0;j<267;j++){
            s>>tmp1;
            tmp2+=tmp1;
        }
        TX.push_back(tmp2);
        tmp2="";
	}
	int j=TX.size()/2;               						//여기부터 나중에 하면됨
	for(int i=0;i<TX.size();i++)
		TX[i]=sha256(static_cast<unsigned char>(TX[i]),TX[i].size());
	while(TX.size()!=1){
		if((TX.size()%2)!=0){ //odd
			TX.push_back(TX[TX.size()-1]);
		}
		j=TX.size()/2;
    	for(int i=0;i<j;i++){
			tmp1=sha256(TX[TX.size()-1]+TX[TX.size()-2]);
			TX.pop_back();
			TX.pop_back();
			TX.insert(TX.begin(), tmp1);
    	}
	}
	return TX[0];
}

void hash_to_char(std::string a,unsigned char arr[32]){
	for(int i=0;i<32;i++){
		std::string tmp=std::string(a.data()+(i*2),2);
		arr[i]=static_cast<unsigned char> (std::stoi(tmp,nullptr,16));
	}
}
}
