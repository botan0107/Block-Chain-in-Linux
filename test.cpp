#include <fstream>
std::string get_cnt() {
	std::ifstream in("packet");
	if(in.peek()==-1)
		return "";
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
