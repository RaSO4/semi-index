#include "tPP.h"

void tPP::print(const Template *T) {
    for(int i = 0; i< T->Vcnt; i++) {
        printf("<%s>%c", T->if_constant[i] == true ? T->T[i].getStr() : "*", T->D[i]);
    }
    printf("\n");
}

void tPP::fprint(FILE *fp, const Template *T) {
    for(int i = 0; i< T->Vcnt; i++) {
        fprintf(fp, "<%s>%c", T->if_constant[i] == true ? T->T[i].getStr() : "*", T->D[i]);
    }
    fprintf(fp, "\n");
}

const std::string tPP::sprint(const Template *T) {
    std::string res = "";
    for(int i = 0; i< T->Vcnt; i++) {
        res += (T->if_constant[i] == true ? std::string(T->T[i].getStr()) : "*") + (i == T->Vcnt-1 ? "" : std::string(1, T->D[i]));
    }
    return res;
}

const std::string tPP::generate_demo(const Template *T) {
    std::ostringstream oss;
    for(int i = 0; i< T->Vcnt; i++) {
        oss << (T->if_constant[i] == true ? T->T[i].getString() : "*");
        if(i != T->Vcnt-1) oss << T->D[i];
    }
    return oss.str();
}

void tPP::print_in_num(const Template *T) {
    for(int i = 0; i< T->Vcnt; i++) {
        printf("<");
        if(T->if_constant[i] == true) {
            for(int j = 0; j < strlen(T->T[i].getStr()); j++) {
                printf("%x", T->T[i].getStr()[j]);
                if(j != strlen(T->T[i].getStr()) - 1) printf(",");
            }
        } else { printf("*"); }
        printf(">%c", T->D[i]);
    }
    printf("\n");
}

int tPP::Variable_cnt(const Template *T) {
    int cnt = 0;
    for(int i = 0; i < T->Vcnt; i++) {
        if(T->if_constant[i] == false) cnt++;
    }
    return cnt;
}

int tPP::Constant_cnt(const Template *T) {
    int cnt = 0;
    for(int i = 0; i < T->Vcnt; i++) {
        if(T->if_constant[i] == true) cnt++;
    }
    return cnt;
}

bool tPP::belong(const Template *src, const Template *dest) { 
    if(src->Vcnt != dest->Vcnt) return false;
    for(int i = 0; i < src->Vcnt; i++) if(src->D[i] != dest->D[i]) return false;
    for(int i = 0; i < src->Vcnt; i++) {
        if(src->if_constant[i] == false && dest->if_constant[i] == false) continue;
        if(src->if_constant[i] == false && dest->if_constant[i] == true) continue;
        if(src->if_constant[i] == true && dest->if_constant[i] == false) return false;
        if(src->if_constant[i] == true && dest->if_constant[i] == true) {
            if(src->T[i].getString() != dest->T[i].getString()) return false;
            else continue;
        }
    }
    return true;
}