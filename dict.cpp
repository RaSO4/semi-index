#include "dict.h"

DICT_H::Dict::Dict() {
    this->dict.clear();
    this->id2term.clear();
    this->NewTermId.clear();
    this->TermWeight.clear();
    this->vec.clear();
    this->term_cnt = 0;
}

DICT_H::Dict::~Dict() {
    this->dict.clear();
    this->id2term.clear();
    this->NewTermId.clear();
    this->TermWeight.clear();
    this->vec.clear();
}

int DICT_H::Dict::insert(const std::string &term) {
#if 0
if (this->dict.find(term) != this->dict.end()) {puts("err: double insert on Dict"); exit(1);}
#endif
    this->dict[term] = this->term_cnt;
    this->id2term.push_back(term);
    this->TermWeight.push_back(1);
    return this->term_cnt++;
}

int DICT_H::Dict::getId(const std::string &term) const {
    if (this->dict.find(term) == this->dict.end())
        return -1;
    return this->dict.at(term);
}

const std::string &DICT_H::Dict::getTerm(const int &id) const {
    if(id < 0 || id >= this->id2term.size()) { printf("Error: Invalid Dict id: %d\n ", id); exit(1); }
    return this->id2term[id];
}

int DICT_H::Dict::getTermCount() const {
    return this->term_cnt;
}

int DICT_H::Dict::getTermWeight(int TermId) const {
    return this->TermWeight[TermId];
}

int DICT_H::Dict::getUnSortedTermId(const int SortedTermId) const {
    if(SortedTermId < 0 || SortedTermId >= this->vec.size()) return -1;
    return this->vec[SortedTermId].first;
}

void DICT_H::Dict::serialize(std::ostringstream &oss) {
    this->reconstruct();
    oss << int_to_string(this->term_cnt) << "\n";
    for(int i = 0; i < this->id2term.size(); i++) {
        oss << this->id2term[this->vec[i].first] << "\n";
    }
}

void DICT_H::Dict::addTermWeight(int TermId, int weight) {
    this->TermWeight[TermId] += weight;
}

void DICT_H::Dict::reconstruct() {
    for(int i = 0; i < this->id2term.size(); i++) {
        vec.push_back(std::make_pair(i, this->getTerm(i)));
    }
    std::sort(vec.begin(), vec.end(), [](const std::pair<int, std::string>& a, const std::pair<int, std::string>& b) {
        return a.second < b.second;
    });
    for(int i = 0; i < vec.size(); i++) {
        this->NewTermId[vec[i].first] = i;
    }
}

int DICT_H::Dict::getNewTermId(int TermId) const {
    auto it = this->NewTermId.find(TermId);
    if(it == this->NewTermId.end()) { printf("dict reconstruct error: no such TermID <%d>\n", TermId); exit(1); }
    return it->second;
}

// after deserialize

void DICT_H::Dict::deserialize(const std::string &data) { 
    std::istringstream ss(data);
    int tot; ss >> tot;
    this->vec_de = std::vector<std::string>(tot);
    for(int i = 0; i < tot; i++) {
        std::string line; ss >> line;
        vec_de[i] = std::move(line);
    }
}

int DICT_H::Dict::getId_de(const std::string &term) const {
    auto it = std::lower_bound(vec_de.begin(), vec_de.end(), term);
    if (it != vec_de.end() && *it == term) {
        return std::distance(vec_de.begin(), it);
    } else {
        return -1;
    }
}
const std::string& DICT_H::Dict::getTerm_de(const int TermId) const {
    return vec_de[TermId];
}