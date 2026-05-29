#include "table.h"

// Block
Block::Block(const std::vector<DICT_H::Dict *> &dict)
{ 
    this->linetot = 0;
    this->Line.clear();
    this->LineId.clear();

    for(int i = 0; i < dict.size(); i++) {
        this->dict.push_back(dict[i]);
    }
}

Block::~Block()
{
    for(int i = 0; i < Line.size(); i++) delete Line[i];
    Line.clear();
    LineId.clear();
}

int Block::addNewLine(int Lineid)
{
    this->Line.push_back(new std::vector<int>());
    this->LineId.push_back(Lineid);
    return this->linetot++;
}

void Block::serialize(std::vector<char> &byteStream) const
{
    OssByte oss(byteStream);
    oss.write4Byte(this->linetot);
    if(this->linetot != 0) {
        int Variable_cnt = this->Line[0]->size();

        bool if_all_same[Variable_cnt];
        int if_all_same_cnt = 0;
        for(int i = 0; i < Variable_cnt; i++) {
            bool flag = true;
            int val = this->Line[0]->at(i);
            for(int j = 0; j < this->linetot; j++) {
                if(this->Line[j]->at(i) != val) {
                    flag = false;
                    break;
                }
            }
            if_all_same[i] = flag;
            if(flag) if_all_same_cnt++;
        }
        oss.write4Byte(if_all_same_cnt);
        for(int i = 0; i < Variable_cnt; i++) {
            if(if_all_same[i] == false) continue;
            oss.write4Byte(i);
            oss.write4Byte(Line[0]->at(i) == -1 ? 0 : dict[i]->getNewTermId(Line[0]->at(i)) + 1);
        }

        int maxi[Variable_cnt];
        for(int i = 0; i < Variable_cnt; i++) {
            maxi[i] = 0;
            for(int j = 0; j < this->linetot; j++) {
                maxi[i] = std::max(maxi[i], Line[j]->at(i) == -1 ? 0 : dict[i]->getNewTermId(Line[j]->at(i)) + 1);
            }
            if(maxi[i] < 256) maxi[i] = 1;
            else if(maxi[i] < 65536) maxi[i] = 2;
            else if(maxi[i] < 16777216) maxi[i] = 3;
            else maxi[i] = 4;
        }
        for(int i = 0; i < Variable_cnt; i++) oss.write1Byte(maxi[i]);

        // LineId
        oss.write4Byte(LineId[0]);
        int lst = LineId[0], maxidel = 0;
        for(int j = 1; j < this->linetot; j++) { maxidel = std::max(maxidel, LineId[j] - lst), lst = LineId[j]; }
        lst = LineId[0];
        if(maxidel < 256) { oss.write1Byte(1); for(int i = 1; i < this->linetot; i++) oss.write1Byte(LineId[i] - lst), lst = LineId[i]; }
        else if(maxidel < 65536) { oss.write1Byte(2); for(int i = 1; i < this->linetot; i++) oss.write2Byte(LineId[i] - lst), lst = LineId[i]; }
        else if(maxidel < 16777216) { oss.write1Byte(3); for(int i = 1; i < this->linetot; i++) oss.write3Byte(LineId[i] - lst), lst = LineId[i]; }
        else { oss.write1Byte(4); for(int i = 1; i < this->linetot; i++) oss.write4Byte(LineId[i] - lst), lst = LineId[i]; }

        // content
        for(int j = 0; j < Variable_cnt; j++) {
            if(if_all_same[j]) continue;
            for(int i = 0; i < this->linetot; i++) {
                int oldTermId = Line[i]->at(j);
                int newTermId = 0;
                if(oldTermId != -1) {
                    newTermId = dict[j]->getNewTermId(oldTermId)+1;
                }
                if(maxi[j] == 1) oss.write1Byte(newTermId);
                if(maxi[j] == 2) oss.write2Byte(newTermId);
                if(maxi[j] == 3) oss.write3Byte(newTermId);
                if(maxi[j] == 4) oss.write4Byte(newTermId);
            }
        }

        // for(int i = 0; i < this->linetot; i++) {
        //     for(int j = 0; j < Line[i]->size(); j++) {
        //         int oldTermId = Line[i]->at(j);
        //         if(oldTermId != -1) {
        //             int newTermId = dict[j]->getNewTermId(oldTermId);
        //             oss << newTermId+1 << " ";
        //         } else {
        //             oss << "0 ";
        //         }
        //     }
        // }



        // printf("%8d %4d %4d ", this->linetot, if_all_same_cnt, if_long_cnt);
    }
    // for(int i = 0; i < this->linetot; i++) printf("%d\n", this->LineId[i]);
    // for(int i = 0; i < byteStream.size(); i++) printf("%02x ", (unsigned char)byteStream[i]);
    // printf("\n");
}

void Block::deserialize(const std::vector<char> &byteStream, int Variable_cnt)
{ 
    // puts("333");
    IssByte iss(byteStream);
    int lineid;
    iss.read4Byte(this->linetot);
    // printf("  -  %d\n", this->linetot);
    if(this->linetot != 0) {

        // constant pos
        bool if_all_same[Variable_cnt];
        int val[Variable_cnt];
        for(int i = 0; i < Variable_cnt; i++) if_all_same[i] = false;
        int if_all_same_cnt; iss.read4Byte(if_all_same_cnt);
        for(int i = 0; i < if_all_same_cnt; i++) {
            int pos; iss.read4Byte(pos);
            if_all_same[pos] = true; iss.read4Byte(val[pos]), val[pos] -= 1;
        }
        
        // pos dictId maxi
        int maxi[Variable_cnt];
        for(int i = 0; i < Variable_cnt; i++) {
            iss.read1Byte(maxi[i]);
        }

        // LineId
        this->LineId = std::vector<int>(this->linetot);
        iss.read4Byte(LineId[0]); int lst = LineId[0];
        int tag = 0, nwdel=0; iss.read1Byte(tag);
        if(tag == 1) { for(int i=1; i<linetot; i++) iss.read1Byte(nwdel), LineId[i]=nwdel+lst, lst=LineId[i]; }
        if(tag == 2) { for(int i=1; i<linetot; i++) iss.read2Byte(nwdel), LineId[i]=nwdel+lst, lst=LineId[i]; }
        if(tag == 3) { for(int i=1; i<linetot; i++) iss.read3Byte(nwdel), LineId[i]=nwdel+lst, lst=LineId[i]; }
        if(tag == 4) { for(int i=1; i<linetot; i++) iss.read4Byte(nwdel), LineId[i]=nwdel+lst, lst=LineId[i]; }

        // content
        for(int i = 0; i < this->linetot; i++) this->Line.push_back(new std::vector<int>(Variable_cnt));
        for(int j = 0; j < Variable_cnt; j++) {
            if(if_all_same[j] == true) {
                for(int i = 0; i < this->linetot; i++) {
                    (*Line[i])[j] = val[j];
                }
            } else {
                int x;
                for(int i = 0; i < this->linetot; i++) {
                    if(maxi[j] == 1) iss.read1Byte(x);
                    if(maxi[j] == 2) iss.read2Byte(x);
                    if(maxi[j] == 3) iss.read3Byte(x);
                    if(maxi[j] == 4) iss.read4Byte(x);
                    (*Line[i])[j] = x-1;
                    // printf("    -    line %2d:  %6d\n", i, x);
                }
            }
        }

        // 被注释的部分是旧的table序列化算法，只需要直接把上面的注释掉然后启用下面的这个就行
        // for(int i = 0; i< this->linetot; i++) {
        //     this->Line.push_back(new std::vector<int>());
        //     for(int j = 0; j < Variable_cnt; j++) {
        //         if(if_all_same[j] == true) Line[i]->push_back(val[j]);
        //         else {
        //             int x; is >> x;
        //             Line[i]->push_back(x-1);
        //         }
        //     }
        // }


        // printf("%8d %4d %4d ", this->linetot, if_all_same_cnt, if_long_cnt);
    }
    // for(int i = 0; i < this->linetot; i++) printf("%d\n", this->LineId[i]);
    // for(int i = 0; i < byteStream.size(); i++) printf("%02x ", (unsigned char)byteStream[i]);
    // printf("\n");
    // puts("444");
    if(iss.empty() == false) {
        printf("err: block::des() not closed\ndiff: %d\n", iss.diff());
        while(iss.empty() == false) {
            int dest; iss.read4Byte(dest);
            printf("%d\n", dest);
        }
        exit(1);
    }
}



// Table

Table::Table(Template *T, const std::vector<DICT_H::Dict *> &dict_, const std::vector<int> &dict_map, int blocktot) {
    this->t = T;
    this->dict.clear();

    for(int i = 0; i < T->Vcnt; i++) {
        if(T->if_constant[i] == false) {
            this->dict.push_back(dict_[dict_map[i]]);
        }
    }
    
    for(int i = 0; i < blocktot; i++) {
        this->block.push_back(new Block(this->dict));
    }
}

Table::~Table() {
    for(int i = 0; i < this->block.size(); i++) delete this->block[i];
}

//

int Table::addNewLine(int BlockId, int Lineid) { 
    if(BlockId < 0 || BlockId >= this->block.size()) {
        while(BlockId >= this->block.size()) {
            this->block.push_back(new Block(this->dict));
        }
    }
    return this->block[BlockId]->addNewLine(Lineid);
}

void Table::push_back(int BlockId, int lid_in_block, int TermId) {
    this->block[BlockId]->Line[lid_in_block]->push_back(TermId);
}
void Table::update(int BlockId, int lid_in_block, int PosId, int TermId) {
    (*this->block[BlockId]->Line[lid_in_block])[PosId] = TermId;
}
int Table::getTermId(int BlockId, int lid_in_block, int PosId) const {
    return this->block.at(BlockId)->Line[lid_in_block]->at(PosId);
}

// serialize and des
void Table::serialize(std::vector<char> &byteStream, int BlockId) const {
    this->block[BlockId]->serialize(byteStream);
}

void Table::deserialize(const std::vector<char> &byteStream, int BlockId) {
    this->block[BlockId]->deserialize(byteStream, this->dict.size());
}

// stat

int Table::getBlockCount() const {
    return this->block.size();
}
int Table::getlid_in_block(int Lid, int BlockId) const {
    int l = 0, r = this->block.at(BlockId)->LineId.size() - 1;
    while(l <= r) {
        int mid = (l + r) / 2;
        if(this->block.at(BlockId)->LineId[mid] == Lid) return mid;
        if(this->block.at(BlockId)->LineId[mid] < Lid) l = mid + 1;
        else r = mid - 1;
    }
    return -1;
}
int Table::getLid(int lid_in_block, int BlockId) const {
    return this->block.at(BlockId)->LineId[lid_in_block];
}
int Table::getMinLineId(int BlockId) const {
    return this->block.at(BlockId)->LineId.at(0);
}
int Table::getMaxLineId(int BlockId) const {
    return this->block.at(BlockId)->LineId.back();
}