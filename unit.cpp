#include "unit.h"




// Unit Block

UnitBlock::~UnitBlock() {
    for(int ubid = 0; ubid < DEFAULT_UNIT_BLOCK_RATIO; ubid ++) {
        if(du[ubid] != nullptr) {
            for(int i = 0; i < siz[ubid]; i++) {
                delete[] du[ubid][i];
            }
            delete[] du[ubid];
            du[ubid] = nullptr;
        }
    }
    for(int ubid = 0; ubid < DEFAULT_UNIT_BLOCK_RATIO; ubid ++) {
        for(int i = 0; i < u[ubid].size(); i++) {
            delete u[ubid][i];
        }
    }
}

// before serialize
UnitBlock::UnitBlock() {
    for(int ubid = 0; ubid < DEFAULT_UNIT_BLOCK_RATIO; ubid ++) {
        siz[ubid] = 0;
        du[ubid] = nullptr;
        u[ubid].clear();
    }
}

void UnitBlock::insert(int ubid, const std::string &src) {
    this->u[ubid].push_back(new std::string(src));
}

void UnitBlock::serialize(std::ostringstream &oss) const {
    for(int ubid = 0; ubid < DEFAULT_UNIT_BLOCK_RATIO; ubid ++) {
        for(int i = 0; i < this->u[ubid].size(); i++) {
            std::string nw = *this->u[ubid][i];
            if(nw == "") nw = null_string;
            oss << nw << " ";
        }
        oss << "\n";
    }
}

// after deserialize
void UnitBlock::deserialize(const std::string &data) {
    // char buf[(MAX_TOKEN_SIZE + 1) * DEFAULT_INDEX_BLOCK_SIZE + 2];

    const char* ptr = data.c_str();
    const char* end = ptr + data.size();
    int line_idx = 0;

    while (ptr < end && line_idx < DEFAULT_UNIT_BLOCK_RATIO) {
        // 1. 定位行尾（处理\n和\r\n换行符）
        const char* line_end = ptr;
        while (line_end < end && *line_end != '\n') {
            ++line_end;
        }

        // 2. 预统计当前行的单词数（减少内存分配次数）
        int word_count = 0;
        const char* p = ptr;
        bool in_word = false;
        while (p < line_end) {
            if (*p == ' ') {
                in_word = false;
            } else if (!in_word) {
                in_word = true;
                ++word_count;
            }
            ++p;
        }

        // 3. 分配当前行的指针数组（+1用于null终止）
        du[line_idx] = new char*[word_count + 1];
        du[line_idx][word_count] = nullptr;  // 终止标记
        int word_idx = 0;

        // 4. 提取单词并填充
        p = ptr;
        while (p < line_end) {
            // 跳过前导空格
            while (p < line_end && *p == ' ') {
                ++p;
            }
            if (p >= line_end) break;

            // 记录单词起始位置
            const char* word_start = p;
            
            // 找到单词结束位置
            while (p < line_end && *p != ' ') {
                ++p;
            }

            // 分配并复制单词（包含null终止符）
            size_t word_len = p - word_start;
            du[line_idx][word_idx] = new char[word_len + 1];
            memcpy(du[line_idx][word_idx], word_start, word_len);
            du[line_idx][word_idx][word_len] = '\0';  // 手动添加终止符
            ++word_idx;
            ++ this->siz[line_idx];
        }

        // 移动到下一行（跳过换行符）
        ++line_idx;
        ptr = (line_end < end && *line_end == '\n') ? line_end + 1 : line_end;
    }
}

bool UnitBlock::find(int ubid, const std::string& src) const {
    if(ubid < 0 || ubid >= DEFAULT_UNIT_BLOCK_RATIO) {
        puts("Err in UnitBlock::find(): ubid out of range");
        exit(1);
    }
    for(int i = 0; i < this->siz[ubid]; i++) {
        if(strcmp(this->du[ubid][i], src.c_str()) == 0) {
            return true;
        }
    }
    return false;
}

std::string UnitBlock::get(int ubid, int lid_in_ub) const {
    if(ubid < 0 || ubid >= DEFAULT_UNIT_BLOCK_RATIO) {
        puts("Err in UnitBlock::get(): ubid out of range");
        exit(1);
    }
    if(lid_in_ub < 0 || lid_in_ub >= this->siz[ubid]) {
        printf("Err in UnitBlock::get(): lid_in_ub out of range, suppose [0,%d] but %d at ubid %d\n", siz[ubid], lid_in_ub, ubid);
        exit(1);
    }
    return std::string(this->du[ubid][lid_in_ub]);
}




// Unit related

Unit::Unit(int ubtot) {
    ub.clear();
    ab.clear();
    if_deserialize.clear();
    this->ubtot = ubtot;

    for(int uid = 0; uid < ubtot; uid++) this->if_deserialize.push_back(false);
    for(int uid = 0; uid < ubtot; uid++) this->ub.push_back(new UnitBlock());
    for(int uid = 0; uid < ubtot; uid++) this->ab.push_back(new Abstract(""));
}

Unit::~Unit() {
    for(int uid = 0; uid < ubtot; uid++) {
        delete ub[uid];
        delete ab[uid];
    }
    ub.clear(); ab.clear(); if_deserialize.clear();
}

// before serialize
void Unit::insert(int BlockId, const std::string &src) {
    int uid = BlockId / DEFAULT_UNIT_BLOCK_RATIO;
    int ubid = BlockId % DEFAULT_UNIT_BLOCK_RATIO;
    if(uid >= ubtot) {
        puts("err in Unit::insert()");
        while(uid >= ubtot) {
            ub.push_back(new UnitBlock());
            ab.push_back(new Abstract(""));
            ubtot ++;
        }
    }

    ub[uid]->insert(ubid, src);
    ab[uid]->merge(Abstract(src));
}

void Unit::serialize(std::ostringstream &oss, int uid) const {
    this->ub[uid]->serialize(oss);
}

void Unit::serializeAb(std::ostringstream &oss) const {
    for(int uid = 0; uid < ubtot; uid ++) {
        this->ab[uid]->serialize(oss);
        oss << "\n";
    }
}

// after deserialize
void Unit::deserializeAb(const std::string &data) {
    std::istringstream iss(data);
    std::string line;
    for(int uid = 0; uid < ubtot; uid ++ ) {
        std::getline(iss, line);
        this->ab[uid]->deserialize(line);
    }
}

void Unit::deserialize(const std::string &data, int uid) {
    if(this->if_deserialize[uid] == true) {
        puts("err in Unit::deserialize(): unit has been deserialized");
        exit(1);
    }
    this->ub[uid]->deserialize(data);
    this->if_deserialize[uid] = true;
}

bool Unit::findAb(int uid, const std::string &src) const {
    return this->ab[uid]->if_belong(Abstract(src));
}

std::vector<int> Unit::find(int uid, const std::string &src) const {
    if(this->if_deserialize[uid] == false) {
        puts("err in Unit::find(): unit not deserialized");
        exit(1);
    }
    std::vector<int> res;
    for(int ubid = 0; ubid < DEFAULT_UNIT_BLOCK_RATIO; ubid++) {
        if(this->ub[uid]->find(ubid, src) == true) res.push_back(ubid);
    }
    return res;
}

std::string Unit::get(int BlockId, int lid_in_ub) const {
    int uid = BlockId / DEFAULT_UNIT_BLOCK_RATIO;
    int ubid = BlockId % DEFAULT_UNIT_BLOCK_RATIO;
    return this->ub[uid]->get(ubid, lid_in_ub);
}




// Unit_Template related

Unit_Template::Unit_Template(int ubtot, Template *t, const std::vector<bool> &if_unit) : t(t) {
    this->if_unit = if_unit;
    this->ubtot = ubtot;
    for(int i = 0; i < t->Vcnt; i++) {
        if(if_unit[i] == true) {
            this->unit.push_back(new Unit(ubtot));
            // this->ab.push_back(new Abstract(""));
        } else {
            this->unit.push_back(nullptr);
            // this->ab.push_back(nullptr);
        }
    }
}

Unit_Template::~Unit_Template() {
    for(int i = 0; i < t->Vcnt; i++) {
        if(if_unit[i] == true) {
            delete this->unit[i];
            // delete this->ab[i];
        }
    }
    this->unit.clear();
    // this->ab.clear();
    this->if_unit.clear();
}

// before serialize
void Unit_Template::insert(int PosId, int BlockId, const std::string& src) {
    this->unit[PosId]->insert(BlockId, src);
}
void Unit_Template::serialize(int PosId, int uid, std::ostringstream &oss) const {
    this->unit[PosId]->serialize(oss, uid);
}
void Unit_Template::serializeAb(int PosId, std::ostringstream &oss) const {
    this->unit[PosId]->serializeAb(oss);
}

// after deserialize
void Unit_Template::deserializeAb(int PosId, const std::string &data) {
    this->unit[PosId]->deserializeAb(data);
}
void Unit_Template::deserialize(int PosId, int uid, const std::string &data) {
    this->unit[PosId]->deserialize(data, uid);
}
// bool Unit_Template::findAb(int PosId, const std::string &src) const {
//     return this->ab[PosId]->if_belong(Abstract(src));
// }
bool Unit_Template::findbAb(int PosId, int uid, const std::string &src) const {
    return this->unit[PosId]->findAb(uid, src);
}
std::vector<int> Unit_Template::find(int PosId, int uid, const std::string &src) const {
    std::vector<int> res = this->unit[PosId]->find(uid, src);
    for(int i = 0; i < res.size(); i++) res[i] += uid * DEFAULT_UNIT_BLOCK_RATIO;
    return res;
}
std::string Unit_Template::get(int PosId, int BlockId, int lid_in_ub) const {
    return this->unit[PosId]->get(BlockId, lid_in_ub);
}

// stat
int Unit_Template::get_ubtot() const {
    return this->ubtot;
}