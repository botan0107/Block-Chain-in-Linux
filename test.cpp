#include <iostream>
#include <fstream>
std::string get_cnt() {
	std::ifstream in("packet");
  if(!in.is_open()){
    std::cout<<"cannot open file";
    return "";
  }
	if(in.peek()==-1){
    std::cout<<"no literal";
		return "";
  }
	std::string tmp1, tmp2, tmp3;
	while (1) {
		in >> tmp2;
		if (tmp2 == "|") {
			tmp2 = "";
		while (in >> tmp3) {
			tmp2 += tmp3 + " ";
		}
		std::ofstream out("packet");
		out << tmp2;
		out.close();
		return tmp1;
		}
		tmp1+=tmp2;
		tmp1 += " ";
	}
}
int main(){
	std::cout<<get_cnt();
}
