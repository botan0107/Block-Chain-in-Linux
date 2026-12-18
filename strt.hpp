#pragma once
#include <iostream>
#include <sstream>
#include <cstring>
#include <string>
class strt {
public:
	bool Is_int(std::string tmp) {
		int f=1;
		char int_t[10] = { '1','2','3','4','5','6','7','8','9','0'};
		for (char c : tmp) {
			for (char h : int_t) {
				if (c == h) {
					f = 0;
				}
			}
			if (f) {
				return false;
			}
			f = 1;
		}
		return true;
	}
	std::string dt="";
	unsigned char * bin=nullptr;
	void add_str(std::string key, std::string value) {
		dt += key + " " + value + " ";
	}
	void add_bin(std::string key,unsigned char* arr, int size) {
		dt += key+" ";
		bin = new unsigned char[size];
		std::memcpy(bin, arr, size);
		for(int i=0;i<size;i++)
			dt+=std::to_string(static_cast<int>(bin[i]))+" ";
		delete[] bin;
	}
	void add_int(std::string key, int value) {
		dt += key + " "+std::to_string(value)+" ";
	}
	std::string retriv_s(std::string key) {
		std::stringstream ss(dt);
		std::string tmp;
		int f = 0;
		while (ss >> tmp) {
			if (f)
				break;
			if (tmp == key) {
				f = 1;
			}
		}
		return tmp;
	}
	int retriv_i(std::string key) {
		std::stringstream ss(dt);
		std::string tmp;
		int f = 0;
		while (ss >> tmp) {
			if (f) {
				break;
			}
			if (tmp == key) {
				f = 1;
			}
		}
		return std::stoi(tmp);
	}
	void retriv_b(std::string key,unsigned char* arr) {
		std::stringstream ss(dt);
		std::string tmp;
		int f=0;
		int i = 0;
		while (ss >> tmp) {
			if (f) {
				if (!(Is_int(tmp)))
					break;
				arr[i]=std::stoi(tmp);
				i++;
			}
			else if (tmp == key)
				f = 1;
		}
	}
};
