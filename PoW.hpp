#pragma once
#include "strt.hpp"
#include <vector>
#include <sstream>
#include <ctime>
#include <string>
#include <cstring>
#include <fstream>
#include <cstdio>

namespace botan{
std::string sha256(std::string str){
	std::string cmd="printf \""+str+"\" | openssl dgst -sha256";
    FILE * f=popen(cmd.c_str(),"r");
	char buffer[100];
	fgets(buffer,sizeof(buffer),f);
	pclose(f);
	return std::string(buffer+17,64);
}
std::string sha32(std::string str){
	std::string cmd="printf \""+str+"\" | openssl dgst -sha256";
	FILE * f=popen(cmd.c_str(),"r");
	char buffer[100];
	fgets(buffer,sizeof(buffer),f);
	pclose(f);
	return std::string(buffer+17,64).substr(0,8);
}
class Header{
public:
	std::string hash;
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
std::string HDproof(Header& other){
	std::string hash_;
	std::ofstream out("Header.bin",std::ios::binary);	
	out.seekp(0, std::ios::beg);
	out.write(reinterpret_cast<const char*>(other.header_b),80);
	out.flush();
	FILE * f=popen("openssl dgst -sha256 Header.bin","r");
	char buffer[100];
	fgets(buffer,sizeof(buffer),f);
	pclose(f);
	hash_=std::string(buffer+22,64);
	hash_=sha256(hash_);
	std::string tmp=hash_.substr(0,8);
	unsigned long tmp2=std::stoul(tmp,nullptr,16);
	if(other.target_i>=tmp2){
		other.hash=hash_;
		return hash_;
	}
	else{
		return "";
	}
	
}
std::string solve(Header& other){
	std::string hash_;
	std::ofstream out("Header.bin",std::ios::binary);
	int i=0;
	int j=0;//처음에는 nonce올리지 않기위함
	while(1){
	std::cout<<"\r"<<std::hex<<static_cast<int>(other.nonce[0])<<" "<<static_cast<int>(other.nonce[1])<<" "<<static_cast<int>(other.nonce[2])<<" "<<static_cast<int>(other.nonce[3])<<std::flush;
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
	out.seekp(0, std::ios::beg);
	out.write(reinterpret_cast<const char*>(other.header_b),80);
	out.flush();
    FILE * f=popen("openssl dgst -sha256 Header.bin","r");
	char buffer[100];
	fgets(buffer,sizeof(buffer),f);
	pclose(f);
	hash_=std::string(buffer+22,64);
	hash_=sha256(hash_);
	std::string tmp=hash_.substr(0,8);
	unsigned long tmp2=std::stoul(tmp,nullptr,16);
	if(other.target_i>=tmp2){
		other.hash=hash_;
		return hash_;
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
	int j=TX.size()/2;
	for(int i=0;i<TX.size();i++)
		TX[i]=sha256(TX[i]);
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
