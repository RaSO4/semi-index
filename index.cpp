#include "index.h"



// Index_Header

#ifndef DO_NOT_USE_INDEX_HEADER
Index_Header::Index_Header(DICT_H::Dict *dict)
{
    this->d.clear();
    this->TermTotal = 0;

    this->dict = dict;
}
Index_Header::~Index_Header() {
    this->d.clear();
}

int Index_Header::getId(int TermId) const
{
    const auto &it = this->d.find(TermId);
    return it == this->d.end() ? -1 : it->second;
}

int Index_Header::insert(int TermId)
{
    auto it = this->d.find(TermId);
    if (it == this->d.end())
    {
        this->d[TermId] = this->TermTotal;
        return this->TermTotal++;
    }
    else return it->second;
}

void Index_Header::serialize(std::ostringstream &oss)
{
    oss << this->TermTotal << " ";
    std::vector<std::pair<int, int>> vec;
    for(const auto &it : this->d) {
        vec.push_back(std::make_pair(it.first, it.second));
    }
    std::sort(vec.begin(), vec.end(), [] (const std::pair<int, int> &x, const std::pair<int, int> &y) {
        return x.second < y.second;
    });
    for(int i = 0; i < this->TermTotal; i++) {
        oss << this->dict->getNewTermId(vec[i].first) << " ";
    }
}

void Index_Header::deserialize(std::istringstream &iss)
{
    iss >> this->TermTotal;
    for(int i = 0; i < this->TermTotal; i++) {
        int TermId;
        iss >> TermId;
        this->d[TermId] = i;
    }
}
#else
Index_Header::Index_Header(DICT_H::Dict *dict)
{

    this->dict = dict;
}
Index_Header::~Index_Header() {
}
int Index_Header::getId(int TermId) const
{
    return TermId;
}

int Index_Header::insert(int TermId)
{
    return TermId;
}

#endif


// Index_PostingList

Index_PostingList::Index_PostingList(Index_Header *header)
{
    this->b.clear();
    this->c.clear();
    this->index_header = header;
}
Index_PostingList::~Index_PostingList()
{
    this->b.clear();
    this->c.clear();
}

#ifndef DO_NOT_USE_INDEX_HEADER
void Index_PostingList::serialize(std::ostringstream &oss)
{
    for(int i = 0; i < this->index_header->TermTotal; i++) {
        for(int j = this->c[i]; j != -1; j = this->b[j].nxt) {
            int BlockId = this->b[j].BlockId;
            oss << BlockId << " ";
        }
        oss << "\n";
    }
}
void Index_PostingList::deserialize(std::istringstream &iss, std::vector<int> &term_count)
{ 
    std::string line;
    term_count.clear();
    for(int i = 0; i < this->index_header->TermTotal; i++) {
        this->c.push_back(-1);
        term_count.push_back(0);
        std::getline(iss, line);
        std::istringstream lineiss(line);
        int BlockId;
        while(lineiss >> BlockId) {
            this->b.push_back(INDEX::Node{BlockId, this->c[i]});
            this->c[i] = this->b.size() - 1;
            term_count[i]++;
        }
    }
}
#else
void Index_PostingList::serialize(std::ostringstream &oss, int max_block_Id)
{
    int half_block_tot = (max_block_Id + 3) / 2;
    // half_block_tot = 1000000000; 打开就相当于不用这个
    for(int i = 0; ; i++) {
        int Id = this->index_header->dict->getUnSortedTermId(i);
        if(Id == -1) break;

        std::vector<int> blkId;
        for(int j = this->c[Id]; j != -1; j = this->b[j].nxt) {
            blkId.push_back(this->b[j].BlockId);
        }
        std::sort(blkId.begin(), blkId.end());
        if(blkId.size() >= half_block_tot) {
            oss << "-1 ";
            int lst = 0;
            for(int j = 0, curr = 0; j < max_block_Id; j++) {
                while(curr < blkId.size() && blkId[curr] < j) curr ++;
                if(curr < blkId.size() && blkId[curr] == j) continue;
#ifdef USE_DIFF_INDEX_POSTINGLIST
                oss << j - lst << " ";
#else
                oss << j << " ";
#endif
                lst = j;
            }
        } else {
            int lst = 0;
            for(int j = 0; j < blkId.size(); j++) {
                int BlockId = blkId[j];
#ifdef USE_DIFF_INDEX_POSTINGLIST
                oss << BlockId - lst << " ";
#else
                oss << BlockId << " ";
#endif
                lst = BlockId;
            }
        }
        oss << "\n";
    }
    #if !20250809
    std::map<int, int> rec;
        for(int i = 0; ; i++) {
        int Id = this->index_header->dict->getUnSortedTermId(i);
        if(Id == -1) break;
        rec[Id] = 1;
    }
    if(rec.size() != this->c.size()) {
        printf("error here");
        exit(1);
    }
    #endif
}
void Index_PostingList::deserialize(std::istringstream &iss, std::vector<int> &term_count, int max_block_Id)
{ 
    std::string line;
    term_count.clear();
    int i = 0;
    while(std::getline(iss, line)) {
        this->c.push_back(-1);
        term_count.push_back(0);
        std::istringstream lineiss(line);
        int BlockId, lst = 0, j = 0, tag = 0;
        std::vector<int> bad_blkid;
        while(lineiss >> BlockId) {
            if(BlockId == -1 && j == 0) {
                tag = 1;
                j = 1;
                continue;
            }
            if(tag == 0) {
#ifdef USE_DIFF_INDEX_POSTINGLIST
                BlockId += lst; lst = BlockId;
#else
                BlockId = BlockId;
#endif
                this->b.push_back(INDEX::Node{BlockId, this->c[i]});
                this->c[i] = this->b.size() - 1;
                term_count[i]++;
            } else {
#ifdef USE_DIFF_INDEX_POSTINGLIST
                BlockId += lst; lst = BlockId;
#else
                BlockId = BlockId;
#endif
                bad_blkid.push_back(BlockId);
            }
            j++;
        }
        if(tag == 1) {
            for(int BlockId = 0, curr = 0; BlockId < max_block_Id; BlockId++) {
                while(curr < bad_blkid.size() && bad_blkid[curr] < BlockId) curr ++;
                if(curr < bad_blkid.size() && bad_blkid[curr] == BlockId) continue;
                this->b.push_back(INDEX::Node{BlockId, this->c[i]});
                this->c[i] = this->b.size() - 1;
                term_count[i]++;
            }
        }
        i++;
    }
}
#endif


// Index

Index::Index(DICT_H::Dict *dict, Index_Header *index_header, Index_PostingList *index_posting_list)
{
    this->dict = dict;
    this->index_Header = index_header;
    this->index_PostingList = index_posting_list;
    this->term_count.clear();
}

Index::~Index()
{
    this->term_count.clear();
}

int Index::getId(const std::string &term) const
{
    return this->dict->getId(term);
}

// int Index::getTernCount(const int TermId) const
// {
//     auto it = this->term_count.find(TermId);
//     return it == this->term_count.end() ? 0 : it->second;
// }

// int Index::getTermCount(const std::string &Term) const
// {
//     return this->getTernCount(this->getId(Term));
// }

// bool Index::if_exist(const std::string &term) const {
//     int Tid = this->getId(term);
//     if(Tid != -1) return this->if_exist(Tid);
//     return false;
// }

// bool Index::if_exist(const int TermId) const {
//     if(this->term_count.find(TermId) != this->term_count.end()) return true;
//     return false;
// }

int Index::insert(const std::string &term, int BlockId)
{ 
    // 同步字典头
    if(this->index_PostingList->c.size() != this->dict->getTermCount()) {
        while(this->index_PostingList->c.size() < this->dict->getTermCount()) {
            this->index_PostingList->c.push_back(-1);
            this->term_count.push_back(0);
        }
    }

    int Id = this->getId(term == "" ? null_string : term);
//    printf("insert term <%s> with TermId %d\n", term.c_str(), Id);
    if(Id == -1) {
        Id = this->dict->insert(term == "" ? null_string : term);
        #ifdef DO_NOT_USE_INDEX_HEADER
            this->index_PostingList->c.push_back(-1);
            this->term_count.push_back(0);
            #if !20250809
                if(this->index_PostingList->c.size() != this->dict->getTermCount()) {
                    printf("error: dict size %d, index_PostingList size %ld\n", this->dict->getTermCount(), this->index_PostingList->c.size());
                    exit(1);
                }
            #endif
        #endif
    }
#ifndef DO_NOT_USE_INDEX_HEADER
    int InnerId = this->index_Header->getId(Id);
    if(InnerId == -1) {
        InnerId = this->index_Header->insert(Id);
        this->index_PostingList->c.push_back(-1);
        this->term_count.push_back(0);
    }
#else
    int InnerId = Id;
#endif

    bool if_term_exist_in_this_block = false;
    if(this->term_count[InnerId] > 0) {
        for(int i = this->index_PostingList->c[InnerId]; i != -1; i = this->index_PostingList->b[i].nxt) {
            if(this->index_PostingList->b[i].BlockId == BlockId) {
                if_term_exist_in_this_block = true;
                break;
            }
        }
    }

    if(if_term_exist_in_this_block == false) {
        this->index_PostingList->b.push_back(INDEX::Node{BlockId, this->index_PostingList->c[InnerId]});
        this->index_PostingList->c[InnerId] = this->index_PostingList->b.size() - 1;
        this->term_count[InnerId]++;
    }
    return Id;
}

// void Index::serialize(std::ostringstream &ss)
// { 
//     ss << std::to_string(this->term_count.size()) << " ";
//     // posting list only
//     for(auto &it : this->term_count) {
//         int Id = it.first;
//         int cnt = it.second;
//         ss << std::to_string(this->dict->getNewTermId(Id)) << " ";
//         ss << std::to_string(cnt) << " ";
//         if(cnt > 0) {
//             int lst = 0;
//             for(int j = this->c[Id]; j != -1; j = this->b[j].nxt) {
//                 ss << std::to_string(this->b[j].BlockId - lst) << " ";
//                 lst = this->b[j].BlockId;
//             }
//         }
//     }
// }

// void Index::deserialize(std::istringstream &ss)
// {
//     int term_cnt; ss >> term_cnt;
//     for(int i = 0; i < term_cnt; i++) {
//         int Id, cnt;
//         ss >> Id >> cnt;
//         this->c[Id] = -1;
//         this->term_count[Id] = cnt;
//         if(cnt > 0) {
//             int lst = 0;
//             for(int j = 0; j < cnt; j++) {
//                 int BlockId; ss >> BlockId;
//                 BlockId += lst;
//                 this->b.push_back(INDEX::Node{BlockId, this->c[Id]});
//                 this->c[Id] = this->b.size() - 1;
//                 lst = BlockId;
//             }
//         }
//     }
// }

#ifndef DO_NOT_USE_INDEX_HEADER
void Index::serialize_Header(std::ostringstream &ss) {
    this->index_Header->serialize(ss);
}
void Index::deserialize_Header(std::istringstream &ss) {
    this->index_Header->deserialize(ss);
}
#endif

void Index::serialize_PostingList(std::ostringstream &ss, int max_block_Id) {
    // 同步字典头
    if(this->index_PostingList->c.size() != this->dict->getTermCount()) {
        while(this->index_PostingList->c.size() < this->dict->getTermCount()) {
            this->index_PostingList->c.push_back(-1);
            this->term_count.push_back(0);
        }
    }

    this->index_PostingList->serialize(ss, max_block_Id);
}
void Index::deserialize_PostingList(std::istringstream &ss, int max_block_Id) {
    this->index_PostingList->deserialize(ss, this->term_count, max_block_Id);
#ifdef DO_NOT_USE_INDEX_HEADER
#if !20250809
    int nw_term_count = this->index_PostingList->c.size();
    int dict_term_count = this->dict->getTermCount();
    if(nw_term_count != dict_term_count) {
        printf(" term count not match %d in PostingList and %d in Dict\n", nw_term_count, dict_term_count);
    }
    else {
        // printf("  -  term count match\n");
    }
    
#endif
#endif 
}


// Index_Template related

Index_Template::Index_Template(Template *T, Table *ta, const std::vector<DICT_H::Dict *> &dict, const std::vector<int> &dict_map) {
    this->t = T;
    this->table = ta;
    this->linetot = 0;

    for(int i = 0; i < t->Vcnt; i++) {
        if(t->if_constant[i] == false) {
            Index_Header *header = new Index_Header(dict[dict_map[i]]);
            this->index.push_back(new Index(dict[dict_map[i]], header, new Index_PostingList(header)));
        }
        else {
            this->index.push_back(nullptr);
        }
    }
}

Index_Template::~Index_Template() {
    for(int i = 0; i < t->Vcnt; i++) {
        if(t->if_constant[i] == false) {
            delete index[i]->index_PostingList;
            delete index[i]->index_Header;
        }
    }
    for(int i = 0; i < t->Vcnt; i++) {
        if(t->if_constant[i] == false) {
            delete index[i];
        }
    }
}

void Index_Template::insert(const Template_noDelim & L, int Lid) { 
    int lid = linetot ++;
    int BlockId = this->getBlockId(lid);
    int lid_in_Block = this->table->addNewLine(BlockId, Lid);
    for(int i = 0; i< t->Vcnt; i++) {
        if(t->if_constant[i] == false) {
            if(L.T[i].getString() == place_holder) {
                this->table->push_back(BlockId, lid_in_Block, -1);
            } else {
                int TermId = this->index[i]->insert(L.T[i].getString(), BlockId);
                this->table->push_back(BlockId, lid_in_Block, TermId);
                this->index[i]->dict->addTermWeight(TermId, 1);
            }
        }
    }
}


void Index_Template::insert(const char *src, int Lid, const bool *delim) { 
    Template_noDelim L(src, delim);
    this->insert(L, Lid);
}

// void Index_Template::serialize(std::ostringstream &ss, int PosId) { 
//     // std::ostringstream ss;
//     if(index[PosId] == nullptr) {puts("err"); exit(1);}
//     index[PosId]->serialize(ss);
// }

// void Index_Template::deserialize(const std::string &data, int PosId) {
//     std::istringstream ss(data);
//     if(index[PosId] == nullptr) {puts("err"); exit(1);}
//     index[PosId]->deserialize(ss);
// }

#ifndef DO_NOT_USE_INDEX_HEADER
void Index_Template::serialize_Header(std::ostringstream &data, int PosId) {
    index[PosId]->serialize_Header(data);
}
void Index_Template::deserialize_Header(const std::string &data, int PosId) {
    std::istringstream ss(data);
    index[PosId]->deserialize_Header(ss);
}
#endif
void Index_Template::serialize_PostingList(std::ostringstream &data, int PosId) {
    index[PosId]->serialize_PostingList(data, this->table->getBlockCount());
}
void Index_Template::deserialize_PostingList(const std::string &data, int PosId, int max_block_Id) {
    std::istringstream ss(data);
    index[PosId]->deserialize_PostingList(ss, max_block_Id);
}

std::pair<int, int> Index_Template::getBid_lid_in_block(int Lineid) const {
    int l = 0, r = this->table->getBlockCount() - 1;
    while(l <= r) {
        int mid = (l + r) / 2;
        if(this->table->getMinLineId(mid) <= Lineid && Lineid <= this->table->getMaxLineId(mid)) {
            int lid_in_block = this->table->getlid_in_block(Lineid, mid);
            return std::make_pair(mid, lid_in_block);
        }
        if(this->table->getMinLineId(mid) > Lineid) r = mid -1;
        if(this->table->getMaxLineId(mid) < Lineid) l = mid + 1;
    }
    return std::make_pair(-1, -1);
}
int Index_Template::getLid(int lid_in_block, int BlockId) const {
    return this->table->getLid(lid_in_block, BlockId);
}

const std::string Index_Template::getline(int lid_in_block, int BlockId) const {
    // if(lid < 0 || lid >= this->table->LineId.size()) { puts("error: lid out of range"); exit(1); }
    std::ostringstream oss;

    // printf("%d %d:  ", BlockId, lid_in_block);
    for(int i = 0, j=0; i < this->t->Vcnt; i++) {

        std::string nw_token;
        if(this->t->if_constant[i] == true) nw_token = this->t->T[i].getString();
        else nw_token = this->index[i]->dict->getTerm(this->table->getTermId(BlockId, lid_in_block, j++));
        if(nw_token == null_string) nw_token = "";

        // printf("<%s>%c",nw_token.c_str(), this->t->D[i]);
        oss << nw_token;
        oss << this->t->D[i];
    }
    return oss.str();
}

const std::string Index_Template::getLine(int Lineid) const {
    std::pair<int, int> pos = this->getBid_lid_in_block(Lineid);
    if(pos.first == -1 || pos.second == -1) { puts("Lineid not found"); exit(1); }
    return this->getline(pos.second, pos.first);
}

int Index_Template::getPosArraySize() const {
    for(int i = 0; i < this->t->Vcnt; i++) if(this->t->if_constant[i] == false) {
        return this->index[i]->index_PostingList->b.size();
    }
    return 0;
}

int Index_Template::getTermCount(int PosId, int TermId) const {
    int InnerId = this->index.at(PosId)->index_Header->getId(TermId);
    if(InnerId == -1) return 0;
    return this->index.at(PosId)->term_count[InnerId];
}

// int Index_Template::getTermCount(int PosId, const std::string &Term) const {
//     return this->index.at(PosId)->getTermCount(Term);
// }


int Index_Template::getHead(int PosId, int TermId) const noexcept {
    int InnerId = this->index.at(PosId)->index_Header->getId(TermId);
    if(InnerId == -1) { puts("no such term"); exit(1); }
    return this->index.at(PosId)->index_PostingList->c.at(InnerId);
}

int Index_Template::getBlockId_b(int PosId, int PosArrayId) const {
    return this->index.at(PosId)->index_PostingList->b.at(PosArrayId).BlockId;
}
int Index_Template::getNext_b(int PosId, int PosArrayId) const {
    return this->index.at(PosId)->index_PostingList->b.at(PosArrayId).nxt;
}

int Index_Template::getTermId(const std::string &Term, int PosId) const {
    int TermId = this->index.at(PosId)->getId(Term);
    if(TermId == -1) return -1;
    int InnerId = this->index.at(PosId)->index_Header->getId(TermId);
    if(InnerId == -1) return -1;
    return TermId;
}

int Index_Template::getBlockId(int lid) const {
    return lid / DEFAULT_INDEX_BLOCK_SIZE;
}

int Index_Template::getLowlid(int BlockId) const {
    return BlockId * DEFAULT_INDEX_BLOCK_SIZE;
}

int Index_Template::getUplid(int BlockId) const {
    return (BlockId + 1) * DEFAULT_INDEX_BLOCK_SIZE;
}

int Index_Template::getlid_in_block(int lid) const {
    return lid % DEFAULT_INDEX_BLOCK_SIZE;
}

int Index_Template::getlid(int lid_in_block, int BlockId) const {
    return lid_in_block + BlockId * DEFAULT_INDEX_BLOCK_SIZE;
}