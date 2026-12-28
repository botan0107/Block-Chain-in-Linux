#include <iostream>
#include <unistd.h>
#include "../botan.hpp"
#include <string>
#include <cstring>
#include "../strt.hpp"
#include <sstream>
#include "../PoW.hpp"
#include <ctime>
#include <fstream>
#include <vector>

bool Is_int(std::string tmp) {
    size_t a;
    int b = std::stoi(tmp, &a);

    if (tmp.size() != a)
        return false;
    else {
        return true;
    }
}

std::string tstr(int a) {
    return std::to_string(a);
}

std::ifstream i_f("packet");
int ifid = 4;
strt bcast;
strt st;
botan::Header header;
unsigned char empty_sig[256] = {0};

class UTXO {
public:
    std::string address = "";
    int value = 0;
    std::string UTXO_ID = "";
    std::string IN_UTXO_ID = "";
    std::string pub;
    int commission = 0;
    unsigned char pubkey[451] = {0};

    UTXO(std::string addr, int v, std::string In_ID, unsigned char p[451], int idx) {
        address = addr;
        value = v;
        UTXO_ID = botan::sha32(address + std::to_string(value) + std::to_string(idx));
        IN_UTXO_ID = In_ID;
        std::memcpy(pubkey, p, 451);
    }
};

std::vector<UTXO*> utxo_ls;

class address {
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

int Get_node(std::string addr1) {
    if (addr1 == addr.node1_addr)
        return 1;
    if (addr1 == addr.node2_addr)
        return 2;
    if (addr1 == addr.node3_addr)
        return 3;
    if (addr1 == addr.node4_addr)
        return 4;
    return 0;
}

std::string has_recv() {  //파일 객체 전역이여서 읽었던 #포트 패킷은 다음에 다시 읽지 않음
    std::string rt = "";
    std::string i_s;
    i_f.clear();
    while (i_f >> i_s) {
        if (i_s == "#") {
            for (int i = 0; i < 171; i++) { //블록헤더는 포트제외 171개 어절
                i_f >> i_s;
                rt += i_s + " ";
            }
            return rt;
        }
    }
    return "";
}

std::string get_block_body(std::string b_port) {
    sleep(2);
    std::string tmp;
    std::string body = "";

    while (i_f >> tmp) {
        if (tmp == b_port) {
            for (int i = 0; i < 267; i++) {
                i_f >> tmp;
                body += tmp + " ";
            }
        }
    }

    return body;
}

int get_value(std::string input_id) {
    for (int i = 0; i < utxo_ls.size(); i++) {
        if (input_id == utxo_ls[i]->UTXO_ID)
            return utxo_ls[i]->value;
    }
    return 0;
}

std::string Get_addr(int i) {
    std::string cmd = "cat ../node" + std::to_string(i) + "/addr";
    FILE * f = popen(cmd.c_str(), "r");
    char buffer[9];

    fgets(buffer, sizeof(buffer), f);
    pclose(f);

    return std::string(buffer, 8);
}

void Get_fst_lst(std::string bd, int * fst, int * lst) {
    std::stringstream fl(bd);
    std::string t;
    int txnum = 0;

    while (fl >> t)
        txnum++;

    
    fl.clear();
    fl.seekg(0);
    for (int i = 0; i < 267; i++)
        fl >> t;

    fl >> t;

    size_t ps;
    std::stoi(t, &ps);
    * fst = std::stoi(t.substr(0, static_cast<int>(ps)));
    * lst = *fst + ((txnum / 267) - 2);
}
int proof(std::string hd_p, std::string bd_p, botan::Header crt) {
    strt ck_s;
    botan::Header ck;
    ck_s.dt = hd_p + bd_p;
    ck_s.retriv_b("version", ck.version);
    ck_s.retriv_b("prev_hash", ck.prev_hash);
    ck_s.retriv_b("merkle_root", ck.merkle_root);
    ck_s.retriv_b("timestamp", ck.timestamp);
    ck_s.retriv_b("target", ck.target);
    ck.target_i = ck_s.retriv_i("target_i");
    ck_s.retriv_b("nonce", ck.nonce);
    ck_s.retriv_b("header_b", ck.header_b);
    ck.hash = ck_s.retriv_s("hash");
    std::string backup_hash = ck.hash;
    ck.init();
    std::cout<<"backup_hash: "<<backup_hash<<"\nHDproof return hash: "<<botan::HDproof(ck)<<"\n";
    if (backup_hash != botan::HDproof(ck)) {
        std::cout << "proof fail: HDproof mismatch\n";
        return 0;
    }
    if (std::memcmp(crt.prev_hash, ck.prev_hash, 32) != 0) { //이전해시
        std::cout << "proof fail: prev_hash mismatch\n";
        return 0;
    }
    unsigned int timec = time(nullptr);
    unsigned int timep;
    timep=(static_cast<unsigned int>(ck.timestamp[3]) << 24)|(static_cast<unsigned int>(ck.timestamp[2]) << 16)|(static_cast<unsigned int>(ck.timestamp[1]) << 8)|(static_cast<unsigned int>(ck.timestamp[0]));
    if ((timec-timep)>120) {
        std::cout << "proof fail: timestamp out of range\n";
        return 0;
    }
    std::cout<<"timec timep: "<<timec<<" "<<timep<<"\n";
    if (ck.target_i != crt.target_i) {
        std::cout << "proof fail: target_i mismatch\n";
        return 0;
    }
    //코인베이스 검사
    unsigned char c[256];
    std::stringstream bd(bd_p);
    std::string t;
    int i = 0;
    int txnum = 0;
    while(bd>>t)
        txnum++;
    bd.clear();
    bd.seekg(0);
    while (bd >> t) {
        if (t == "0WalletAddress")
            i++;
        if (t == "0Value")
            i++;
        if (t == "0UtxoId")
            i++;
        if (t == "0InputUtxoId")
            i++;
        if (t == "0Signature")
            i++;
        if (t == "0Commission")
            i++;
    }
    if (i != 6) {
        std::cout << "proof fail: coinbase field count != 6\n";
        return 0;
    }
    std::cout<<"i: "<<i<<"\n";
    ck_s.retriv_b("0Signature", c);
    if (!(((ck_s.retriv_s("0WalletAddress") == addr.node1_addr) ||
           (ck_s.retriv_s("0WalletAddress") == addr.node2_addr) ||
           (ck_s.retriv_s("0WalletAddress") == addr.node3_addr) ||
           (ck_s.retriv_s("0WalletAddress") == addr.node4_addr)) &&
          (ck_s.retriv_i("0Value") == 10) &&
          (ck_s.retriv_s("0InputUtxoId") == "coinbase") &&
          (std::memcmp(empty_sig, c, 256) == 0) &&
          (ck_s.retriv_i("0Commission") == 0))) {
        std::cout << "proof fail: coinbase condition invalid\n";
        return 0;
    }
    std::cout<<"im reading here\n";
    unsigned char merkleroot[32];
    botan::hash_to_char(botan::merkle_tree(bd_p,(txnum / 267)), merkleroot);
    if (0 != std::memcmp(merkleroot, ck.merkle_root, 32)) {
        std::cout << "proof fail: merkle_root mismatch\n";
        return 0;
    }
    bd.clear();
    bd.seekg(0);
    int fst, lst;
    Get_fst_lst(bd_p, &fst, &lst);
    for (int i = fst; i <= lst; i++) {
        if(ck_s.retriv_s(tstr(i)+"UtxoId")!=botan::sha32(ck_s.retriv_s(tstr(i)+"WalletAddress")+tstr(ck_s.retriv_i(tstr(i)+"Value"))+tstr(i))) {
            std::cout << "proof fail: UtxoId hash mismatch at tx " << i << "\n";
            return 0;
        }
    }
    std::cout<<"im reading here\n";
    std::vector<std::string> in_id; //한 블록에서 같은 UTXO를 2번이상 사용하면 검증 실패
    for (int i = fst; i <= lst; i++) {
        for (int j = 0; j < in_id.size(); j++) {
            if (in_id[j] == ck_s.retriv_s(tstr(i) + "InputUtxoId")) {
                std::cout << "proof fail: duplicate InputUtxoId at tx " << i << "\n";
                return 0;
            }
        }
        in_id.push_back(ck_s.retriv_s(tstr(i) + "InputUtxoId"));
    }
    for(int i=0;i<in_id.size();i++){
        std::cout<<"in_id["<<i<<"]: "<<in_id[i]<<"\n";
    }
    for (int i = fst; i <= lst; i++) { //각 거래에서 utxo값이 거래 값+수수료 보다 적으면 검증 실패
        for (int j = 0; j < utxo_ls.size(); j++) {
            if (utxo_ls[j]->UTXO_ID == ck_s.retriv_s(tstr(i) + "InputUtxoId")) {
                if (utxo_ls[j]->value <(ck_s.retriv_i(tstr(i) + "Value") + ck_s.retriv_i(tstr(i) + "Commission"))) {
                    std::cout << "proof fail: insufficient UTXO value at tx " << i << "\n";
                    return 0;
                }
            }
        }
    }
    unsigned char signature[256] = {0};
    for (int i = fst; i <= lst; i++) { //서명 검증
        ck_s.retriv_b(tstr(i) + "Signature", signature);
        std::ofstream psig("p_sig", std::ios::binary);
        psig.write(reinterpret_cast<const char *>(signature), 256);
        psig.close();
        std::string tmp = ck_s.retriv_s(tstr(i) + "InputUtxoId");
        for (int j = 0; j < utxo_ls.size(); j++) {
            if (utxo_ls[j]->UTXO_ID == tmp) {
                std::ofstream pubk("p_pub", std::ios::binary);
                pubk.write(reinterpret_cast<const char *>(utxo_ls[j]->pubkey), 451);
                pubk.close();
            }
        }
        std::string cmd = "printf " + ck_s.retriv_s(tstr(i) + "UtxoId") +" | openssl dgst -verify p_pub -signature p_sig";
        FILE * f = popen(cmd.c_str(), "r");
        char buffer[100];
        fgets(buffer, sizeof(buffer), f);
        pclose(f);
        if (!("Verified OK" == std::string(reinterpret_cast<const char *>(buffer), 11))) {
            std::cout << "proof fail: signature verification failed at tx " << i << "\n";
            return 0;
        }
    }
    std::cout<<"im reading here\n";
    return 1;
}

std::streampos pos = 0;

std::string get_cnt() {
    std::ifstream in("packet");
    in.seekg(pos, std::ios::beg);

    std::string tmp = "";
    std::string a = "";

    while (in >> tmp) {
        if (!(tmp == "|")) {
            a += tmp + " ";
        }
        else {
            pos = in.tellg();
            return a;
        }
    }

    return "";
}

int main() {
    botan::socket();

    unsigned char pb_[451] = {0};
    std::ifstream pb("../node1/pub", std::ios::binary);
    pb.read(reinterpret_cast<char*>(pb_), 451);

    utxo_ls.push_back(new UTXO(Get_addr(1), 1000, "coinbase", pb_, 0));
    pb.close();

    int first = 1;
    int plus=0;
    while (1) {
        int tr = 0;
        std::string hd = "";
        std::string bd = "";
        usleep(100000);
        std::string p = "";
        p = get_cnt();
        if (p == "")
            continue;
        std::cout<<"get_cnt(): "<<p<<"\n";
        char port = p[0];
        if (port == '!') {
            std::stringstream mac(p);
            mac >> addr.node1_mac; //port먼저 소비
            mac >> addr.node1_mac;
            mac >> addr.node2_mac;
            mac >> addr.node3_mac;
            mac >> addr.node4_mac;
            mac >> addr.control_mac;
            mac >> addr.node1_addr;
            mac >> addr.node2_addr;
            mac >> addr.node3_addr;
            mac >> addr.node4_addr;
            continue;
        }
        else if (port == '@') {
            std::string tmp = "";
            int i = 0;
            if (first) { //coinbase 거래
                st.add_str("0WalletAddress", addr.node1_addr);
                st.add_int("0Value", 10);
                st.add_str("0UtxoId", botan::sha32(st.retriv_s("0WalletAddress") +tstr(st.retriv_i("0Value")) + "0"));
                st.add_str("0InputUtxoId", "coinbase");
                st.add_bin("0Signature", empty_sig, 256);
                st.add_int("0Commission", 0);
                first = 0;
            }
            st.dt += p.substr(2, p.size() - 2) + " ";
            std::stringstream ss(st.dt);
            while (ss >> tmp)
                i++;
            int tx_num = i / 267;
            std::cout << std::dec << "\ni: " << i << "\n";
            hd = has_recv();
            if (hd != "") {
                std::cout<<"has_recv() executed\n";
                bd = get_block_body(hd.substr(5, 8));
                if(proof(hd, bd, header)){
                    std::cout<<"goto executed\n";
                    goto External_Block_proof;
                }
                std::cout<<"proof fail\n";
            }
            if (tx_num < 2+plus)
                continue;
            std::cout<<"tx num needed: "<<plus+2<<"\n";
            header.init_timestamp(std::time(nullptr));
            tmp = botan::merkle_tree(st.dt, tx_num);
            botan::hash_to_char(tmp, header.merkle_root);
            header.init();
            hd = has_recv();
            if (hd != "") {
                std::cout<<"has_recv() executed\n";
                bd = get_block_body(hd.substr(5, 8));
                if(proof(hd, bd, header)){
                    std::cout<<"goto executed\n";
                    goto External_Block_proof;
                }
                std::cout<<"proof fail\n";
            }

            botan::solve(header);
            header.init();
            hd = has_recv();
            if (hd != "") {
                std::cout<<"has_recv() executed\n";
                bd = get_block_body(hd.substr(5, 8));
                if(proof(hd, bd, header)){
                    std::cout<<"goto executed\n";
                    goto External_Block_proof;
                }
                std::cout<<"proof fail\n";
            }
            std::cout << "local solved\n";
            bcast.add_str("hash", header.hash);
            bcast.add_bin("version", header.version, 4);
            bcast.add_bin("prev_hash", header.prev_hash, 32);
            bcast.add_bin("merkle_root", header.merkle_root, 32);
            bcast.add_bin("timestamp", header.timestamp, 4);
            bcast.add_bin("target", header.target, 4);
            bcast.add_int("target_i", header.target_i);
            bcast.add_bin("nonce", header.nonce, 4);
            bcast.add_bin("header_b", header.header_b, 80);

            std::string payload = "# " + bcast.dt;

            botan::framing(ifid, addr.node2_mac, addr.node1_mac, payload);
            botan::framing(ifid, addr.node3_mac, addr.node1_mac, payload);
            botan::framing(ifid, addr.node4_mac, addr.node1_mac, payload);
            // botan::hash_to_char(header.hash, header.prev_hash); //임시로 해놓음 proof테스트하려
            std::stringstream str(st.dt);
            std::string sstr;
            std::vector<std::string> TX_ls;
            std::cout<<"local body: "<<std::dec<<st.dt<<"\n";
            int q = 0;
            int num=0;
            while(str>>sstr)
                num++;
            std::cout<<"local num: "<<num<<"\n";
            str.clear();
            str.seekg(0);
            for(int j=0;j<num/267;j++){
                TX_ls.push_back("");
                for(int i=0;i<267;i++){
                    str>>sstr;
                    TX_ls[j]+=sstr+" ";        
                }
            }
            std::cout<<"\nTX_ls: \n";
            for(int i=0;i<TX_ls.size();i++){
                std::cout<<TX_ls[i]<<"\n";
            }
            std::cout<<"\nhere proof test\n";
            if(proof(bcast.dt,st.dt, header)){
                std::cout<<"proof succeed\n";
                exit(0);
            }
            else{
                std::cout<<"proof fail\n";
                exit(0);
            }
            payload = header.hash.substr(0, 8) + " ";
            std::cout<<"locat payload: "<<payload<<"\n";
            for (int i = 0; i < TX_ls.size(); i++) {
                botan::framing(ifid, addr.node2_mac, addr.node1_mac, payload + TX_ls[i]);
                botan::framing(ifid, addr.node3_mac, addr.node1_mac, payload + TX_ls[i]);
                botan::framing(ifid, addr.node4_mac, addr.node1_mac, payload + TX_ls[i]);
            }
            int fst, lst;
            Get_fst_lst(st.dt, &fst, &lst); 
            std::cout<<"local fst lst: "<<fst<<" "<<lst<<"\n";
            int total_cms = 0;
            for (int i = fst; i <= lst; i++) {
                total_cms += st.retriv_i(tstr(i) + "Commission");
            }
            std::cout<<"local_total_cms: "<<total_cms<<"\n";
            for (int i = fst; i <= lst; i++) { //UTXO(std::string addr,int v,std::string In_ID,unsigned char p[451],int idx)
                int nd = 0;
                nd = Get_node(st.retriv_s(tstr(i) + "WalletAddress"));
                int balance = 0;
                unsigned char pb_[451] = {0};
                std::ifstream pb("../node" + tstr(nd) + "/pub", std::ios::binary);
                pb.read(reinterpret_cast<char*>(pb_), 451);
                int j1 = 0;
                for (int j = 0; j < utxo_ls.size(); j++) {
                    if (utxo_ls[j]->UTXO_ID == st.retriv_s(tstr(i) + "InputUtxoId")) {
                        std::cout<<"local balance calculation, TX value: "<<st.retriv_i(tstr(i) + "Value")<<" TX Commission: "<<st.retriv_i(tstr(i) + "Commission")<<"\n";
                        balance = utxo_ls[j]->value -(st.retriv_i(tstr(i) + "Value") + st.retriv_i(tstr(i) + "Commission")); //utxo값 - 출력값+수수료 = 잔금
                        j1 = j;
                        break;
                    }
                }
                std::cout<<"utxo_ls["<<j1<<"] balance: "<<balance<<"\n";
                utxo_ls.push_back(new UTXO(st.retriv_s(tstr(i) + "WalletAddress"),st.retriv_i(tstr(i) + "Value"),st.retriv_s(tstr(i) + "InputUtxoId"), pb_, i));
                if (balance < 0) {
                    std::cout << "balance negative num\n";
                    exit(0);
                }
                if (balance != 0) {
                    utxo_ls.push_back(new UTXO(utxo_ls[j1]->address, balance,utxo_ls[j1]->UTXO_ID, utxo_ls[j1]->pubkey, i));
                    delete utxo_ls[j1];
                    utxo_ls.erase(utxo_ls.begin() + j1);
                }
                else {
                    delete utxo_ls[j1];
                    utxo_ls.erase(utxo_ls.begin() + j1);
                }

                if (i == fst) {
                    std::ifstream pb2("./pub", std::ios::binary);
                    pb2.read(reinterpret_cast<char*>(pb_), 451);
                    utxo_ls.push_back(new UTXO(addr.node1_addr, total_cms + 10,"coinbase", pb_, i)); //채굴자가 노드 본인이여서 본인 공개키 넣음
                }
            }
            std::cout<<"local block final utxoset: \n";
            for(int i=0;i<utxo_ls.size();i++){
                std::cout<<"\nutxo_ls["<<i<<"] -> address: "<<utxo_ls[i]->address;
                std::cout<<"\nutxo_ls["<<i<<"] -> value: "<<utxo_ls[i]->value;
                std::cout<<"\nutxo_ls["<<i<<"] -> UTXO_ID: "<<utxo_ls[i]->UTXO_ID;
                std::cout<<"\nutxo_ls["<<i<<"] -> IN_UTXO_ID: "<<utxo_ls[i]->IN_UTXO_ID<<"\n";
            }
            bcast.dt = "";
            st.dt = "";
            first = 1;
            plus++;
            continue;
        }
        else {
            if (port == '#'){
                std::cout<<"(else)has_recv() executed\n";
                hd = has_recv();
                if (hd != "") {
                bd = get_block_body(hd.substr(5, 8));
                if(proof(hd, bd, header))
                    std::cout<<"(else)goto executed\n";
                    goto External_Block_proof;
                }
                continue;
            }
            std::cout << "port error: "<<port<<"\n";
            exit(0);
        }
        External_Block_proof:
        first=1;
        strt h;
        h.dt = hd;
        strt b;
        b.dt = bd;
        std::cout<<"external block body: "<<bd<<"\n";
        unsigned char a[4];
        unsigned char b_[32];
        h.retriv_b("version",a);
        bcast.add_str("hash", h.retriv_s("hash"));
        bcast.add_bin("version", a, 4);
        h.retriv_b("prev_hash",b_);
        bcast.add_bin("prev_hash", b_, 32);
        h.retriv_b("merkle_root",b_);
        bcast.add_bin("merkle_root", b_, 32);
        h.retriv_b("timestamp",a);
        bcast.add_bin("timestamp", a, 4);
        h.retriv_b("target",a);
        bcast.add_bin("target", a, 4);
        bcast.add_int("target_i", h.retriv_i("target_i"));
        h.retriv_b("nonce",a);
        bcast.add_bin("nonce",a, 4);
        unsigned char c[80];
        h.retriv_b("header_b",c);
        bcast.add_bin("header_b", c, 80);

        std::string payload = "# " + bcast.dt;

        botan::framing(ifid, addr.node2_mac, addr.node1_mac, payload);
        botan::framing(ifid, addr.node3_mac, addr.node1_mac, payload);
        botan::framing(ifid, addr.node4_mac, addr.node1_mac, payload);

        std::stringstream str(b.dt);
        std::string sstr;
        std::vector<std::string> TX_ls;
        int num=0;
        while(str>>sstr)
            num++;
        str.clear();
        str.seekg(0);
        std::cout<<"external block num: "<<num<<"\n";
        for(int j=0;j<num/267;j++){
            TX_ls.push_back("");
            for(int i=0;i<267;i++){
                str>>sstr;
                TX_ls[j]+=sstr+" ";        
            }
        }

        payload = (h.retriv_s("hash")).substr(0, 8) + " ";
        std::cout<<"external block payload: "<<payload<<"\n";
        for (int i = 0; i < TX_ls.size(); i++) {
            botan::framing(ifid, addr.node2_mac, addr.node1_mac, payload + TX_ls[i]);
            botan::framing(ifid, addr.node3_mac, addr.node1_mac, payload + TX_ls[i]);
            botan::framing(ifid, addr.node4_mac, addr.node1_mac, payload + TX_ls[i]);
        }

        unsigned char bhash[32];
        std::string ohash;

        ohash = h.retriv_s("hash");
        botan::hash_to_char(ohash, bhash);
        std::memcpy(header.prev_hash, bhash, 32);

        int fst, lst;
        Get_fst_lst(bd, &fst, &lst);
        std::cout<<"external block fst, lst: "<<fst<<" "<<lst<<"\n";
        int total_cms = 0;
        for (int i = fst; i <= lst; i++) {
            total_cms += b.retriv_i(tstr(i) + "Commission");
        }
        std::cout<<"external block total_cms: "<<total_cms<<"\n";
        for (int i = fst; i <= lst; i++) { //UTXO(std::string addr,int v,std::string In_ID,unsigned char p[451],int idx)
            int nd = Get_node(b.retriv_s(tstr(i) + "WalletAddress"));
            int balance = 0;
            unsigned char pb_[451] = {0};
            std::ifstream pb("../node" + tstr(nd) + "/pub", std::ios::binary);
            pb.read(reinterpret_cast<char*>(pb_), 451);
            int j1 = 0;
            for (int j = 0; j < utxo_ls.size(); j++) {
                if (utxo_ls[j]->UTXO_ID == b.retriv_s(tstr(i) + "InputUtxoId")) {
                    balance = utxo_ls[j]->value -(b.retriv_i(tstr(i) + "Value") + b.retriv_i(tstr(i) + "Commission")); //utxo값 - 출력값+수수료 = 잔금
                    j1 = j;
                    break;
                }
            }
            std::cout<<"external utxo_ls["<<i<<"] balance: "<<balance<<"\n";
            utxo_ls.push_back(new UTXO(b.retriv_s(tstr(i) + "WalletAddress"),b.retriv_i(tstr(i) + "Value"),b.retriv_s(tstr(i) + "InputUtxoId"), pb_, i));
            if (balance < 0) {
                std::cout << "balance negative num\n";
                exit(0);
            }
            if (balance != 0) {
                utxo_ls.push_back(new UTXO(utxo_ls[j1]->address, balance,utxo_ls[j1]->UTXO_ID, utxo_ls[j1]->pubkey, i));
                delete utxo_ls[j1];
                utxo_ls.erase(utxo_ls.begin() + j1);
            }
            else {
                delete utxo_ls[j1];
                utxo_ls.erase(utxo_ls.begin() + j1);
            }
            nd = Get_node(b.retriv_s("0WalletAddress"));
            if (i == fst) {
                std::ifstream pb2("../node" + tstr(nd) + "/pub", std::ios::binary);
                pb2.read(reinterpret_cast<char*>(pb_), 451);

                utxo_ls.push_back(new UTXO(b.retriv_s("0WalletAddress"),total_cms + 10, "coinbase", pb_, i));
            }
        }
        std::cout<<"external block final utxoset: \n";
        for(int i=0;i<utxo_ls.size();i++){
            std::cout<<"\nutxo_ls["<<i<<"] -> address: "<<utxo_ls[i]->address;
            std::cout<<"\nutxo_ls["<<i<<"] -> value: "<<utxo_ls[i]->value;
            std::cout<<"\nutxo_ls["<<i<<"] -> UTXO_ID: "<<utxo_ls[i]->UTXO_ID;
            std::cout<<"\nutxo_ls["<<i<<"] -> IN_UTXO_ID: "<<utxo_ls[i]->IN_UTXO_ID<<"\n";
        }
        bcast.dt = "";
        st.dt = "";
        first = 1;
        plus++;
    }
}
