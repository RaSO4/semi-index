#include "parser.h"


// parse by epsilon
void PARSER::Parser_by_Epsilon::parse_by_epsilon(FILE *fp, Meta *meta, double Epsilon) {

    fseek(fp, 0, SEEK_SET);

    char buf[MAX_LINE_SIZE];
    bool *delim = meta->delim;
    
    while(fgets(buf, MAX_LINE_SIZE, fp)) {
        int bl = strlen(buf);
        if(buf[bl - 1] == '\n') {
            buf[bl - 1] = '\0';
            bl --;
        }

        Template *t = new Template(buf, delim);

        // tPP::print(t);

        double Max_similarity = -1.0;
        int Max_id = -1;
        for(int i = 0; i < meta->T.size(); i ++) if(t->Vcnt == meta->T[i]->Vcnt) {
            bool flag = true;
            for(int j = 0; j <t->Vcnt; j++) if(t->D[j] != meta->T[i]->D[j]) { flag = false; break; }
            if(flag) {
                double similarity = 0.0;
                for(int j = 0; j < t->Vcnt; j ++) {
                    if(meta->T[i]->if_constant[j] == false) {similarity++; continue;}
                    if(meta->T[i]->T[j] == t->T[j]) {similarity++; continue;}
                }
                similarity /= (double) t->Vcnt;
                if(similarity >= Max_similarity) {
                    Max_similarity = similarity;
                    Max_id = i;
                }
            }
        }

        if(Max_id != -1 && Max_similarity >= Epsilon) {
            meta->T[Max_id]->merge(t);
            meta->Eid.push_back(Max_id);
        }
        else {
            meta->T.push_back(new Template(buf, delim));
            meta->Eid.push_back(meta->T.size() - 1);
        }
        delete t;
        meta->linetot++;
    }

    // match the dict 
#define SINGLE_DICT 0
#define DICT_ON_TEMPLATE 0
#define DICT_ON_POS 1
#define DICT_ON_SKETCH_POS 0
#define DICT_ON_SKETCH 0
#if SINGLE_DICT
    meta->dtot = 1;
    for(int i = 0; i < meta->T.size(); i++) {
        meta->dict_map[i] = std::vector<int>();
        for(int j = 0; j < meta->T[i]->Vcnt; j++)  {
            if(meta->T[i]->if_constant[j] == false) {
                meta->dict_map[i].push_back(0);
            }
            else {
                meta->dict_map[i].push_back(-1);
            }
        }
    }
#else
#if DICT_ON_TEMPLATE
    meta->dtot = meta->T.size();
    for(int i = 0; i < meta->T.size(); i++) {
        meta->dict_map[i] = std::vector<int>();
        for(int j = 0; j < meta->T[i]->Vcnt; j++)  {
            meta->dict_map[i].push_back(i);
        }
    }
#endif
#if DICT_ON_POS
    meta->dtot = 0;
    for(int i = 0; i < meta->T.size(); i++) {
        meta->dict_map[i] = std::vector<int>(meta->T[i]->Vcnt);
        for(int j = 0; j < meta->T[i]->Vcnt; j++)  {
            if(meta->T[i]->if_constant[j] == false) {
                meta->dict_map[i][j] = meta->dtot;
                meta->dtot ++;
            }
            else {
                meta->dict_map[i][j] = -1;
            }
        }
    }
#endif
#if DICT_ON_SKETCH_POS
    std::map<std::vector<char>, int> sketch;
    int stot;
    for(int i = 0; i < meta->T.size(); i++) {
        int Sid;
        if(sketch.find(meta->T[i]->D) == sketch.end()) Sid = stot ++, sketch[meta->T[i]->D] = Sid;
        else Sid = sketch[meta->T[i]->D];
    }
    std::map<std::pair<int, int>, int > fad;
    meta->dtot = 0;
    for(int i = 0; i < meta->T.size(); i++) {
        meta->dict_map[i] = std::vector<int>(meta->T[i]->Vcnt);
        int Sid = sketch[meta->T[i]->D];
        for(int j = 0; j < meta->T[i]->Vcnt; j++)  {
            if(meta->T[i]->if_constant[j] == false) {
                std::pair<int, int> p = std::make_pair(Sid, j);
                if(fad.find(p) == fad.end()) {
                    meta->dict_map[i][j] = meta->dtot;
                    fad[p] = meta->dtot;
                    meta->dtot++;
                }
                else meta->dict_map[i][j] = fad[p];
            }
            else {
                meta->dict_map[i][j] = -1;
            }
        }
    }
    printf("sketch tot: %d\n", stot);
    for(auto &i: sketch) { printf("%d: <%s>\n", i.second, std::string(i.first.begin(), i.first.end()).c_str()); }
#endif
#if DICT_ON_SKETCH
    std::map<std::vector<char>, int> sketch;
    int stot;
    for(int i = 0; i < meta->T.size(); i++) {
        int Sid;
        if(sketch.find(meta->T[i]->D) == sketch.end()) Sid = stot ++, sketch[meta->T[i]->D] = Sid;
        else Sid = sketch[meta->T[i]->D];
    }
    meta->dtot = stot;
    for(int i = 0; i < meta->T.size(); i++) {
        meta->dict_map[i] = std::vector<int>(meta->T[i]->Vcnt);
        int Sid = sketch[meta->T[i]->D];
        for(int j = 0; j < meta->T[i]->Vcnt; j++)  {
            if(meta->T[i]->if_constant[j] == false) {
                meta->dict_map[i][j] = Sid;
            }
            else {
                meta->dict_map[i][j] = -1;
            }
        }
    }
    printf("sketch tot: %d\n", stot);
    for(auto &i: sketch) { printf("%d: <%s>\n", i.second, std::string(i.first.begin(), i.first.end()).c_str()); }
#endif
#endif

    // other constants
    meta->ttot = meta->T.size();
    // meta->dtot = meta->dict.size();
}



#if 0
// parse by Eta


// Node Template related
Parser_by_split::Node_Template::Node_Template(int Vcnt, int faId) {
    this->Vcnt = Vcnt;
    this->faId = faId;

    this->split_PosId = -1;
    this->son.clear();
    this->if_final = true;

    this->Dict.clear();
    for(int i = 0; i < Vcnt; i++) {
        std::set<std::string> tmp;
        this->Dict.push_back(tmp);
        this->Dict[i].clear();
    }

    for(int i = 0; i < Vcnt; i++) {
        this->if_constant.push_back(false);
    }

    this->LineId.clear();
}

Parser_by_split::Node_Template::~Node_Template() {
    this->Dict.clear();
    this->LineId.clear();
    this->son.clear();
    this->if_constant.clear();
}

void Parser_by_split::Node_Template::insert(const Template &src, int Lineid) {
    this->LineId.push_back(Lineid);
    for(int i = 0; i < this->Vcnt; i++) {
        if(this->if_constant[i] == false) this->Dict[i].insert(std::string(src.T[i].getStr()));
    }
}


// Tree related

int Parser_by_split::Tree::NewNode(int faId, std::string Term) {
    int Tid = this->T.size();
    this->T.push_back(new Node_Template(Vcnt, faId));

    this->T[Tid]->if_constant = this->T[faId]->if_constant;
    this->T[Tid]->if_constant[this->T[faId]->split_PosId] = true;
    return Tid;
}

Parser_by_split::Tree::Tree(const Template &src, double Eta) { 
    this->Eta = Eta;

    // tree info
    this->root = 0;
    this->T.clear();
    this->T.push_back(new Node_Template(src.Vcnt, -1));
    
    // template info
    this->Vcnt = src.Vcnt;
    this->DelimS = std::string(src.D.begin(), src.D.end());

    // line record
}

Parser_by_split::Tree::~Tree() {
    for(int i = 0; i < T.size(); i++) delete T[i];
}

int Parser_by_split::Tree::getDictSize(int Tid, int PosId) const {
    if(Tid < 0 || Tid >= this->T.size()) { puts("Error: Tid out of range"); exit(1); }
    if(PosId < 0 || PosId >= this->Vcnt) {  puts("Error: PosId out of range"); exit(1); }
    return this->T[Tid]->Dict[PosId].size();
}

int Parser_by_split::Tree::getLineTot(int Tid) const {
    if(Tid < 0 || Tid >= this->T.size()) { puts("Error: Tid out of range"); exit(1); }
    return this->T[Tid]->LineId.size();
}

double Parser_by_split::Tree::getDensity(int Tid, int PosId) const {
    return (double) getDictSize(Tid, PosId) / (double) getLineTot(Tid);
}

bool Parser_by_split::Tree::if_split(int Tid, int PosId) {
    if(this->T[Tid]->if_constant[PosId] == true) return false;
    if(this->T[Tid]->LineId.size() < 100) return false;
    return this->getDensity(Tid, PosId) < this->Eta;
}

void Parser_by_split::Tree::split(int Tid, int PosId, const std::vector<Template *> &LineS) {
    if(Tid < 0 || Tid >= this->T.size()) { puts("Error: Tid out of range"); exit(1);  }
    if(T[Tid]->if_final == false) { puts("Error: split() called on non-final template"); exit(1); }
    if(PosId < 0 || PosId >= this->Vcnt) { puts("Error: PosId out of range"); exit(1); }
    if(T[Tid]->if_constant[PosId] == true) {  puts("Error: split() called on constant Position"); exit(1); }

    this->T[Tid]->if_final = false;
    this->T[Tid]->split_PosId = PosId;

    // create the son Nodes
    int DictSize = this->getDictSize(Tid, PosId);
    std::set<std::string> Dict = T[Tid]->Dict[PosId];

    for(auto term : Dict) {
        int sonId = this->NewNode(Tid, term);
        T[Tid]->son[term] = sonId;
    }

    // reset the son's Dict and LineId
    for(int i = 0; i < T[Tid]->LineId.size(); i++) {
        int Lineid = T[Tid]->LineId[i];
        int faId_upd = T[Tid]->son[std::string(LineS[Lineid]->T[PosId].getStr())];

        T[faId_upd]->insert(*LineS[Lineid], Lineid);
    }

    // reset the father Node
    T[Tid]->Dict.clear();
    T[Tid]->LineId.clear();

    // reduction
    // for(auto it : T[Tid]->son) {
    //     int sonId = it.second;
    //     for(int j = 0; j < this->Vcnt; j++) if(this->if_split(sonId, j)) {
    //         this->split(sonId, j, LineS);
    //         break;
    //     }
    // }
}

bool Parser_by_split::Tree::if_belong_to(const std::string &src_Delim) const {
    return src_Delim == this->DelimS;
}

int Parser_by_split::Tree::findTemplateId(const Template &src) {
    int Tid = this->root;
    while(T[Tid]->if_final == false) {
        int split_PosId = T[Tid]->split_PosId;
        std::string src_term = std::string(src.T[split_PosId].getStr());
        if(T[Tid]->son.find(src_term) == T[Tid]->son.end()) {
            int sonId = this->NewNode(Tid, src_term);
            T[Tid]->son[src_term] = sonId;
            return sonId;
        } else { Tid = T[Tid]->son[src_term]; }
    }
    return Tid;
}

void Parser_by_split::Tree::insert(const Template &src, int LineId, const std::vector<Template *> &LineS ) {
    int Tid = this->findTemplateId(src);

    this->MyLineId.push_back(LineId);
    this->T[Tid]->insert(src, LineId);

    for(int PosId = 0; PosId < this->Vcnt; PosId++) if(T[Tid]->if_constant[PosId] == false) {
        if(this->if_split(Tid, PosId)) {
            this->split(Tid, PosId, LineS);
            break;
        }
    }
}

void Parser_by_split::Tree::write(int &ttot, std::vector<Template *> &t, int *fa, bool *delim) {
    std::map<int, std::map<int, std::string>> change_Rec;
    
    std::queue<int> q;

    change_Rec[this->root] = std::map<int, std::string>();
    q.push(this->root);

    while(!q.empty()) {
        int Tid = q.front(); q.pop();

        if(T[Tid]->if_final == true) {
            int global_Tid = ttot++;

            std::string demo_string = "";
            for(int i = 0; i < this->Vcnt; i++) {
                if(T[Tid]->if_constant[i] == true) demo_string += change_Rec[Tid][i];
                if(i != this->Vcnt - 1) demo_string += std::string(1, this->DelimS[i]);
            }

            t.push_back(new Template(demo_string.c_str(), delim));
            if(ttot != t.size()) { puts("Error: ttot and template.size() do not match"); exit(1); }
            // tPP::print(t[global_Tid]);
            for(int i = 0; i < this->Vcnt; i++) {
                if(T[Tid]->if_constant[i] == false) t[global_Tid]->T[i].remov(), t[global_Tid]->if_constant[i] = false;
            }

            for(int i = 0; i < T[Tid]->LineId.size(); i++) fa[T[Tid]->LineId[i]] = global_Tid;
        }
        
        // upd sons
        for(auto it : T[Tid]->son) {
            int sonId = it.second;
            std::string term = it.first;

            change_Rec[sonId] = change_Rec[Tid];
            change_Rec[sonId][T[Tid]->split_PosId] = term;

            q.push(sonId);
        }
    }
}

void Parser_by_split::parse_by_Eta(FILE *fp, std::vector<Template *> &T, int *fa, double Eta, int &linetot) {

    char buf[MAX_LINE_SIZE];
    bool delim[128]; setDelim(delim);

    fseek(fp, 0, SEEK_SET);

    std::vector<Tree *> tree;
    std::vector<Template *> LineS;

    linetot = 0;
    while(fgets(buf, MAX_LINE_SIZE, fp)) {
        int bl = strlen(buf);
        if(buf[bl - 1] == '\n') {
            buf[bl - 1] = '\0';
            bl --;
        }
//        printf("%d: <%s>\n", linetot, buf);
        
        Template *nwLine = new Template(buf, delim);
        LineS.push_back(nwLine);

        int tId = -1;
        std::string Delim = std::string(nwLine->D.begin(), nwLine->D.end());
        for(int i = 0; i < tree.size(); i ++) if(tree[i]->if_belong_to(Delim) == true) {
            tId = i; break;
        }
        if(tId == -1) {
            tId = tree.size();
            tree.push_back(new Tree(*nwLine, Eta));
        }

        tree[tId]->insert(*nwLine, linetot, LineS);

        linetot ++ ;
    }

    int ttot = 0;
    T.clear();
    memset(fa, -1, sizeof(fa));
    for(int i = 0; i < tree.size(); i ++) {
        tree[i]->write(ttot, T, fa, delim);
    }

    for(int i = 0; i < linetot; i++) {
        if(fa[i] == -1) { puts("error: wrong fa[]"); exit(1); }
    }

    for(int i = 0; i < tree.size(); i ++) delete tree[i];
    for(int i = 0; i < LineS.size(); i ++) delete LineS[i];
}

#endif


// EpsilonParser
void EpsilonParser::init() {

}

void EpsilonParser::parse(std::string src, double param, Meta *meta) {
    FILE *fp = fopen(src.c_str(), "r");
    if(fp == NULL) {
        printf("error: cannot open file %s\n", src.c_str());
        exit(1);
    }

    
    PARSER::Parser_by_Epsilon::parse_by_epsilon(fp, meta, param);

    fclose(fp);

    return ;
}

void EpsilonParser::group(Meta *src, Meta *dest) {
    // nothing to do
}

void EpsilonParser::build(Meta *meta, const std::string &Ipath) {
    // check
    if(meta->Eid.size() != meta->linetot) { puts("Error in Meta::build(): Eid.size() != meta->linetot"); exit(1); }

    // init dict, table, index
    for(int i = 0; i < meta->dtot; i++) meta->dict.push_back(new DICT_H::Dict());
    for(int i = 0; i < meta->ttot; i++) meta->table.push_back(new Table(meta->T[i], meta->dict, meta->dict_map[i], 0));
    for(int i = 0; i < meta->ttot; i++) meta->index.push_back(new Index_Template(meta->T[i], meta->table[i], meta->dict, meta->dict_map[i]));

    // fill
    FILE *fp = fopen(Ipath.c_str(), "r");
    char buf[MAX_LINE_SIZE];
    int Lineid = 0;
    std::vector<Template_noDelim *> LineS;
    std::vector<std::vector<int>> myLine;
    for(int i = 0; i < meta->ttot; i++) myLine.push_back(std::vector<int>());
    while(fgets(buf, MAX_LINE_SIZE, fp)) {
        int bl = strlen(buf);
        if(buf[bl-1] == '\n') {
            buf[bl-1] = '\0';
            bl --;
        }
        // printf("Processing line %d\n", Lineid);

        if(meta->Eid[Lineid] < 0 || meta->Eid[Lineid] > meta->T.size()) {puts("Error: Invalid fa."); exit(1);}

        myLine[meta->Eid[Lineid]].push_back(Lineid);
        LineS.push_back(new Template_noDelim(buf, meta->delim));
        // index[Eid[Lineid]]->insert(buf, Lineid, delim);
        Lineid ++;
    }
    for(int i = 0; i < meta->ttot; i++) for(int j = 0; j < myLine[i].size(); j ++)
        meta->index[i]->insert(*LineS[myLine[i][j]], myLine[i][j]);
    for(int i = 0; i < LineS.size(); i ++) delete LineS[i];

    fclose(fp);

    for(int i = 0; i < meta->table.size(); i ++) meta->BlockCount.push_back(meta->table[i]->getBlockCount());
    for(int i = 0; i < meta->index.size(); i ++) {
        int Variable_cnt = 0;
        for(int j = 0; j < meta->T[i]->Vcnt; j ++) if(meta->T[i]->if_constant[j] == false) Variable_cnt ++;
        meta->IndexCount.push_back(Variable_cnt);
    }
}


#if 0
// TermParser
void TermParser::init() {

}

void TermParser::parse(std::string src, double param, Meta *meta) {
    char buf[MAX_LINE_SIZE]; 

    FILE *fp = fopen(src.c_str(), "r");
    if(fp == NULL) {
        printf("error: cannot open file %s\n", src.c_str());
        exit(1);
    }



    
    // round 1: get Template
    fseek(fp, 0, SEEK_SET);
    while(fgets(buf, MAX_LINE_SIZE, fp)) {
        int bl = strlen(buf);
        if(buf[bl - 1] == '\n') {
            buf[bl - 1] = '\0';
            bl --;
        }

        Template *t = new Template(buf, meta->delim);

        // tPP::print(t);

        int Tid = -1;
        for(int i = 0; i < meta->T.size(); i ++) if(t->Vcnt == meta->T[i]->Vcnt) {
            bool flag = true;
            for(int j = 0; j <t->Vcnt; j++) if(t->D[j] != meta->T[i]->D[j]) { flag = false; break; }
            if(flag) {
                Tid = i;
                break;
            }
        }

        if(Tid != -1) {
            meta->T[Tid]->merge(t);
            meta->Eid.push_back(Tid);
        }
        else {
            meta->T.push_back(new Template(buf, meta->delim));
            meta->Eid.push_back(meta->T.size() - 1);
        }
        delete t;
        meta->linetot++;
    }
    meta->ttot = meta->T.size();
    printf("Parser: sketch group complete, total sketch: %d\n", meta->ttot);

    


    // round 2: get dict count

    DICT_H::Dict *dict = new DICT_H::Dict();

    int lineId = 0;
    fseek(fp, 0, SEEK_SET);
    while(fgets(buf, MAX_LINE_SIZE, fp)) {
        int bl = strlen(buf);
        if(buf[bl - 1] == '\n') {
            buf[bl - 1] = '\0';
            bl --;
        }

        Template_noDelim *t = new Template_noDelim(buf, meta->delim);

        int Tid = meta->Eid[lineId];
        for(int i = 0; i < t->Vcnt; i++) if(meta->T[Tid]->if_constant[i] == false) {
            int TermId = dict->getId(t->T[i].getString());
            if(TermId == -1) TermId = dict->insert(t->T[i].getString());
            dict->addTermWeight(TermId, 1);
        }

        delete t;
        lineId ++;
    }
    dict->reconstruct();
    printf("Parser: build dict complete\n");




    // round 3 unique() and build

    std::vector<std::map<std::string, int>> fa(meta->ttot);
    for(int Tid = 0; Tid < meta->ttot; Tid ++) {
        std::string tfas = tPP::generate_demo(meta->T[Tid]);
        fa[Tid][tfas] = Tid;
    }

    std::map<int, int> constantTermId;
    int goodConstantTermCount = 0;
    for(int nwTermId = 0; nwTermId < dict->getTermCount(); nwTermId ++) {
        int TermId = dict->getUnSortedTermId(nwTermId);
        std::string term = dict->getTerm(TermId);
        constantTermId[TermId] = 0;

        if(TERMTAG::isPureNumber(term) == true) constantTermId[TermId] = 1;
        if(TERMTAG::isYYYYMMDD(term) == true) constantTermId[TermId] = 2;

        if(constantTermId[TermId] == 0) goodConstantTermCount ++;
        if((int)goodConstantTermCount > 10) break;
    }

    lineId = 0;
    fseek(fp, 0, SEEK_SET);
    while(fgets(buf, MAX_LINE_SIZE, fp)) {
        int bl = strlen(buf);
        if(buf[bl - 1] == '\n') {
            buf[bl - 1] = '\0';
            bl --;
        }

        int Tid = meta->Eid[lineId];
        Template *t = new Template(buf, meta->delim);
        for(int i = 0; i < t->Vcnt; i ++) t->if_constant[i] = meta->T[Tid]->if_constant[i];

        for(int i = 0; i < t->Vcnt; i ++) {
            if(meta->T[Tid]->if_constant[i] == false) { 
                int TermId = dict->getId(t->T[i].getString());
                if(constantTermId.find(TermId) != constantTermId.end()) {
                    if(constantTermId[TermId] == 0) {
                        t->if_constant[i] = true;
                    }
                }
            }
        }

        for(int i = 0; i < t->Vcnt; i ++) if(t->if_constant[i] == false) t->T[i].remov();

        std::string ts = tPP::generate_demo(t);
        if(fa[Tid].find(ts) == fa[Tid].end()) {
            int faId = meta->ttot++;
            fa[Tid][ts] = faId;
            meta->Eid[lineId] = faId;
            meta->T.push_back(t);
#if 1
            puts("Parser: add new Template");
            printf("  -  from <%s>\n  -  into <%s>\n", tPP::generate_demo(meta->T[Tid]).c_str(), ts.c_str());
#endif
        } else {
            int faId = fa[Tid][ts];
            meta->Eid[lineId] = faId;
            delete t;
        }

        lineId ++;
    }
    printf("Parser: build Template complete, total : %d\n", meta->ttot);

    
    

    // round 4 check
#if 1
    lineId = 0;
    fseek(fp, 0, SEEK_SET);
    while(fgets(buf, MAX_LINE_SIZE, fp)) {
        int bl = strlen(buf);
        if(buf[bl - 1] == '\n') {
            buf[bl - 1] = '\0';
            bl --;
        }

        Template *t = new Template(buf, meta->delim);

        int Tid = meta->Eid[lineId];
        if(!tPP::belong(meta->T[Tid], t)) {
            printf("Error in parser: template not match\n<%s>\nwith :\n<%s>\n", \
                 tPP::generate_demo(meta->T[Tid]).c_str(), tPP::generate_demo(t).c_str());
            exit(1);
        }

        delete t;
        lineId ++;
    }
    puts("Parser: check Template complete");
#endif
#if 1
    printf("constant Term count: %lu\n", constantTermId.size());
    for(auto it : constantTermId) {
        int TermId = it.first;
        int tag = it.second;
        if(tag != 0) continue;
        std::string Term = dict->getTerm(TermId);
        printf(" - <%s>\n", Term.c_str());
    }
#endif


    delete dict;

    meta->dtot = 1;
    for(int i = 0; i < meta->T.size(); i++) {
        meta->dict_map[i] = std::vector<int>();
        for(int j = 0; j < meta->T[i]->Vcnt; j++)  {
            if(meta->T[i]->if_constant[j] == false) {
                meta->dict_map[i].push_back(0);
            }
            else {
                meta->dict_map[i].push_back(-1);
            }
        }
    }
}

void TermParser::group(Meta *src, Meta *dest) {

}

void TermParser::build(Meta *meta, const std::string &Ipath) {
    
    // check
    if(meta->Eid.size() != meta->linetot) { puts("Error in Meta::build(): Eid.size() != meta->linetot"); exit(1); }

    // init dict, table, index
    for(int i = 0; i < meta->dtot; i++) meta->dict.push_back(new DICT_H::Dict());
    for(int i = 0; i < meta->ttot; i++) meta->table.push_back(new Table(meta->T[i], meta->dict, meta->dict_map[i], 0));
    for(int i = 0; i < meta->ttot; i++) meta->index.push_back(new Index_Template(meta->T[i], meta->table[i], meta->dict, meta->dict_map[i]));

    // fill
    FILE *fp = fopen(Ipath.c_str(), "r");
    char buf[MAX_LINE_SIZE];
    int Lineid = 0;
    std::vector<Template_noDelim *> LineS;
    std::vector<std::vector<int>> myLine;
    for(int i = 0; i < meta->ttot; i++) myLine.push_back(std::vector<int>());
    while(fgets(buf, MAX_LINE_SIZE, fp)) {
        int bl = strlen(buf);
        if(buf[bl-1] == '\n') {
            buf[bl-1] = '\0';
            bl --;
        }
        // printf("Processing line %d\n", Lineid);

        if(meta->Eid[Lineid] < 0 || meta->Eid[Lineid] > meta->T.size()) {puts("Error: Invalid fa."); exit(1);}

        myLine[meta->Eid[Lineid]].push_back(Lineid);
        LineS.push_back(new Template_noDelim(buf, meta->delim));
        // index[Eid[Lineid]]->insert(buf, Lineid, delim);
        Lineid ++;
    }
    for(int i = 0; i < meta->ttot; i++) for(int j = 0; j < myLine[i].size(); j ++)
        meta->index[i]->insert(*LineS[myLine[i][j]], myLine[i][j]);
    for(int i = 0; i < LineS.size(); i ++) delete LineS[i];

    fclose(fp);

    for(int i = 0; i < meta->table.size(); i ++) meta->BlockCount.push_back(meta->table[i]->getBlockCount());
    for(int i = 0; i < meta->index.size(); i ++) {
        int Variable_cnt = 0;
        for(int j = 0; j < meta->T[i]->Vcnt; j ++) if(meta->T[i]->if_constant[j] == false) Variable_cnt ++;
        meta->IndexCount.push_back(Variable_cnt);
    }
}



// PosTermParser

void PosTermParser::init() {

}

void PosTermParser::group(Meta *src, Meta *dest) {
    puts("error: this function should not be called");
    exit(1);
}

void PosTermParser::parse(std::string src, double param, Meta *meta) {
    
    char buf[MAX_LINE_SIZE]; 

    FILE *fp = fopen(src.c_str(), "r");
    if(fp == NULL) {
        printf("error: cannot open file %s\n", src.c_str());
        exit(1);
    }



    
    // round 1: get Template
    fseek(fp, 0, SEEK_SET);
    while(fgets(buf, MAX_LINE_SIZE, fp)) {
        int bl = strlen(buf);
        if(buf[bl - 1] == '\n') {
            buf[bl - 1] = '\0';
            bl --;
        }

        Template *t = new Template(buf, meta->delim);

        // tPP::print(t);

        int Tid = -1;
        for(int i = 0; i < meta->T.size(); i ++) if(t->Vcnt == meta->T[i]->Vcnt) {
            bool flag = true;
            for(int j = 0; j <t->Vcnt; j++) if(t->D[j] != meta->T[i]->D[j]) { flag = false; break; }
            if(flag) {
                Tid = i;
                break;
            }
        }

        if(Tid != -1) {
            meta->T[Tid]->merge(t);
            meta->Eid.push_back(Tid);
        }
        else {
            meta->T.push_back(new Template(buf, meta->delim));
            meta->Eid.push_back(meta->T.size() - 1);
        }
        delete t;
        meta->linetot++;
    }
    meta->ttot = meta->T.size();
    int stot = meta->ttot;
    printf("Parser: sketch group complete, total sketch: %d\n", stot);

    


    // round 2: get dict count

    std::vector<std::vector<DICT_H::Dict *>> dict;
    for(int i = 0; i < meta->ttot; i++) {
        dict.push_back(std::vector<DICT_H::Dict *>());
        for(int Pos = 0; Pos < meta->T[i]->Vcnt; Pos++) {
            if(meta->T[i]->if_constant[Pos] == false) {
                dict[i].push_back(new DICT_H::Dict());
            }
            else dict[i].push_back(nullptr);
        }
    }

    int lineId = 0;
    fseek(fp, 0, SEEK_SET);
    std::vector<int> LineCounter(meta->ttot);
    while(fgets(buf, MAX_LINE_SIZE, fp)) {
        int bl = strlen(buf);
        if(buf[bl - 1] == '\n') {
            buf[bl - 1] = '\0';
            bl --;
        }

        Template_noDelim *t = new Template_noDelim(buf, meta->delim);

        int Tid = meta->Eid[lineId];
        LineCounter[Tid] ++;
        for(int i = 0; i < t->Vcnt; i++) if(meta->T[Tid]->if_constant[i] == false) {
            int TermId = dict[Tid][i]->getId(t->T[i].getString());
            if(TermId == -1) TermId = dict[Tid][i]->insert(t->T[i].getString());
            dict[Tid][i]->addTermWeight(TermId, 1);
        }

        delete t;
        lineId ++;
    }
    for(int i = 0; i < meta->ttot; i++) {
        dict.push_back(std::vector<DICT_H::Dict *>());
        for(int Pos = 0; Pos < meta->T[i]->Vcnt; Pos++) {
            if(meta->T[i]->if_constant[Pos] == false) {
                dict[i][Pos]->reconstruct();
            }
            else {}
        }
    }
    printf("Parser: build dict complete\n");




    // round 3 unique() and build

    std::vector<std::map<std::string, int>> fa(meta->ttot);
    std::map<int, int> sketchId;
    for(int Tid = 0; Tid < meta->ttot; Tid ++) {
        std::string tfas = tPP::generate_demo(meta->T[Tid]);
        fa[Tid][tfas] = Tid;
        sketchId[Tid] = Tid;
    }

    std::map<std::pair<int, int>, std::set<int>> constantTermId;
    std::map<std::pair<int, int>, std::map<int, std::pair<int, int>>> goodConstantTermCount;
    for(int i = 0; i < meta->ttot; i ++) {
        for(int j = 0; j < meta->T[i]->Vcnt; j ++) {
            if(meta->T[i]->if_constant[j] == false) {
                constantTermId[std::make_pair(i, j)] = std::set<int>();
                goodConstantTermCount[std::make_pair(i, j)] = std::map<int, std::pair<int, int>>(); 
            }
        }
    }
    for(int Tid = 0; Tid < meta->ttot; Tid ++) {
        int nwSketchMaximumTemplate = 1;
        double LineTotal = LineCounter[Tid];
        if(LineTotal < 10000) continue;
        for(int PosId = 0; PosId < meta->T[Tid]->Vcnt; PosId ++) {
            int nwConstantTermCount = 0;
            if(meta->T[Tid]->if_constant[PosId] == false) {
                for(int nwTermId = 0; nwTermId < dict[Tid][PosId]->getTermCount(); nwTermId ++) {
                    int TermId = dict[Tid][PosId]->getUnSortedTermId(nwTermId);
                    if((double)dict[Tid][PosId]->getTermWeight(TermId)/LineTotal < DEFAU_SPLIT_ETA ) break;
                    std::string term = dict[Tid][PosId]->getTerm(TermId);

                    // if(TERMTAG::isPureNumber(term) == true) continue ;
                    // if(TERMTAG::isYYYYMMDD(term) == true) continue ;

                    constantTermId[std::make_pair(Tid, PosId)].insert(TermId);
                    goodConstantTermCount[std::make_pair(Tid, PosId)][TermId] = std::make_pair(
                        dict[Tid][PosId]->getTermWeight(TermId),
                        LineTotal
                    );

                    nwConstantTermCount ++;
                    if(nwSketchMaximumTemplate * (nwConstantTermCount + 1) > SKETCH_TEMPLATE_MAX_SIZE) break;
                }
            }
            nwSketchMaximumTemplate *= (nwConstantTermCount + 1);
            if(nwSketchMaximumTemplate > SKETCH_TEMPLATE_MAX_SIZE) break; 
        }
    }

    lineId = 0;
    fseek(fp, 0, SEEK_SET);
    while(fgets(buf, MAX_LINE_SIZE, fp)) {
        int bl = strlen(buf);
        if(buf[bl - 1] == '\n') {
            buf[bl - 1] = '\0';
            bl --;
        }

        int Tid = meta->Eid[lineId];
        Template *t = new Template(buf, meta->delim);
        for(int i = 0; i < t->Vcnt; i ++) t->if_constant[i] = meta->T[Tid]->if_constant[i];

        for(int i = 0; i < t->Vcnt; i ++) {
            if(meta->T[Tid]->if_constant[i] == false) { 
                std::pair<int, int> posInfo = std::make_pair(Tid, i);
                int TermId = dict[Tid][i]->getId(t->T[i].getString());
                if(constantTermId[posInfo].find(TermId)
                    != constantTermId[posInfo].end()) {
                    t->if_constant[i] = true;
                }
            }
        }

        for(int i = 0; i < t->Vcnt; i ++) if(t->if_constant[i] == false) t->T[i].remov();

        std::string ts = tPP::generate_demo(t);
        if(fa[Tid].find(ts) == fa[Tid].end()) {
            int faId = meta->ttot++;
            fa[Tid][ts] = faId;
            meta->Eid[lineId] = faId;
            meta->T.push_back(t);
            sketchId[faId] = Tid;
#if 0
            puts("Parser: add new Template");
            printf("  -  from <%s>\n  -  into <%s>\n", tPP::generate_demo(meta->T[Tid]).c_str(), ts.c_str());
#endif
        } else {
            int faId = fa[Tid][ts];
            meta->Eid[lineId] = faId;
            delete t;
        }

        lineId ++;
    }
    printf("Parser: build Template complete, total : %d\n", meta->ttot);

    
    

    // round 4 check
#if 1
    lineId = 0;
    fseek(fp, 0, SEEK_SET);
    while(fgets(buf, MAX_LINE_SIZE, fp)) {
        int bl = strlen(buf);
        if(buf[bl - 1] == '\n') {
            buf[bl - 1] = '\0';
            bl --;
        }

        Template *t = new Template(buf, meta->delim);

        int Tid = meta->Eid[lineId];
        if(!tPP::belong(meta->T[Tid], t)) {
            printf("Error in parser: template not match\n<%s>\nwith :\n<%s>\n", \
                 tPP::generate_demo(meta->T[Tid]).c_str(), tPP::generate_demo(t).c_str());
            exit(1);
        }

        delete t;
        lineId ++;
    }
    puts("Parser: check Template complete");
#endif
#if 1
    // printf("constant Term count: %lu\n", constantTermId.size());
    for(int i = 0; i < stot; i++) {
        printf("  -  Sketch : %d\n", i);
        for(int j = 0; j < meta->T[i]->Vcnt; j++) {
            for(const auto &it : constantTermId[std::make_pair(i, j)]) {
                int TermId = it;
                int TermWeight = goodConstantTermCount[std::make_pair(i, j)][TermId].first;
                int LineCount = goodConstantTermCount[std::make_pair(i, j)][TermId].second;
                std::string Term = dict[i][j]->getTerm(TermId);
                printf("      -    Pos %d : <%s>.    for %d in %d as %.3lf\n",
                    j, Term.c_str(),
                    TermWeight, LineCount, (double)TermWeight / LineCount
                );
            }
        }
    }
    puts("constant Term demo complete");
#endif

    for(int i = 0; i < stot; i++) {
        for(int j = 0; j < meta->T[i]->Vcnt; j++) {
            if(meta->T[i]->if_constant[j] == false) {
                delete dict[i][j];
            }
        }
    }
    puts("delete dict complete");

    if(0) {
        meta->dtot = 0;
        for(int i = 0; i < stot; i++) {
            meta->dict_map[i] = std::vector<int>();
            for(int j = 0; j < meta->T[i]->Vcnt; j++) {
                if(meta->T[i]->if_constant[j] == false) {
                    int DictId = meta->dtot ++ ;
                    meta->dict_map[i].push_back(DictId);
                }
                else {
                    meta->dict_map[i].push_back(-1);
                }
            }
        }
        for(int i = stot; i < meta->ttot; i++) {
            int nwSketchId = sketchId[i];
            meta->dict_map[i] = meta->dict_map[nwSketchId];
            for(int j = 0; j < meta->T[i]->Vcnt; j++) {
                if(meta->T[i]->if_constant[j] == true) meta->dict_map[i][j] = -1;
            }
            printf("    -   %d  ->  %d:\n    -   <%s>\n    to  <%s>\n",
                nwSketchId, i,
                tPP::generate_demo(meta->T[nwSketchId]).c_str(), tPP::generate_demo(meta->T[i]).c_str());
        }
    } else {
        meta->dtot = 0;
        for(int i = 0; i < meta->ttot; i++) {
            meta->dict_map[i] = std::vector<int>();
            for(int j = 0; j < meta->T[i]->Vcnt; j++) {
                if(meta->T[i]->if_constant[j] == false) {
                    int DictId = meta->dtot ++ ;
                    meta->dict_map[i].push_back(DictId);
                }
                else {
                    meta->dict_map[i].push_back(-1);
                }
            }
        }
    }
    puts("PosTermParser::parse() complete");
}

void PosTermParser::build(Meta *meta, const std::string &Ipath) {
    
    // check
    if(meta->Eid.size() != meta->linetot) { puts("Error in Meta::build(): Eid.size() != meta->linetot"); exit(1); }

    // init dict, table, index
    for(int i = 0; i < meta->dtot; i++) meta->dict.push_back(new DICT_H::Dict());
    for(int i = 0; i < meta->ttot; i++) meta->table.push_back(new Table(meta->T[i], meta->dict, meta->dict_map[i], 0));
    for(int i = 0; i < meta->ttot; i++) meta->index.push_back(new Index_Template(meta->T[i], meta->table[i], meta->dict, meta->dict_map[i]));

    // fill
    FILE *fp = fopen(Ipath.c_str(), "r");
    char buf[MAX_LINE_SIZE];
    int Lineid = 0;
    std::vector<Template_noDelim *> LineS;
    std::vector<std::vector<int>> myLine;
    for(int i = 0; i < meta->ttot; i++) myLine.push_back(std::vector<int>());
    while(fgets(buf, MAX_LINE_SIZE, fp)) {
        int bl = strlen(buf);
        if(buf[bl-1] == '\n') {
            buf[bl-1] = '\0';
            bl --;
        }
        // printf("Processing line %d\n", Lineid);

        if(meta->Eid[Lineid] < 0 || meta->Eid[Lineid] > meta->T.size()) {puts("Error: Invalid fa."); exit(1);}

        myLine[meta->Eid[Lineid]].push_back(Lineid);
        LineS.push_back(new Template_noDelim(buf, meta->delim));
        // index[Eid[Lineid]]->insert(buf, Lineid, delim);
        Lineid ++;
    }
    for(int i = 0; i < meta->ttot; i++) for(int j = 0; j < myLine[i].size(); j ++)
        meta->index[i]->insert(*LineS[myLine[i][j]], myLine[i][j]);
    for(int i = 0; i < LineS.size(); i ++) delete LineS[i];

    fclose(fp);

    for(int i = 0; i < meta->table.size(); i ++) meta->BlockCount.push_back(meta->table[i]->getBlockCount());
    for(int i = 0; i < meta->index.size(); i ++) {
        int Variable_cnt = 0;
        for(int j = 0; j < meta->T[i]->Vcnt; j ++) if(meta->T[i]->if_constant[j] == false) Variable_cnt ++;
        meta->IndexCount.push_back(Variable_cnt);
    }
}
#endif





// MetaParser

void MetaParser::init() {

}

void MetaParser::group(Meta *src, Meta *dest) {
    puts("error: this function should not be called");
    exit(1);
}

void MetaParser::parse(std::string src, double param, Meta *meta) {
    
    char buf[MAX_LINE_SIZE]; 

    FILE *fp = fopen(src.c_str(), "r");
    if(fp == NULL) {
        printf("error: cannot open file %s\n", src.c_str());
        exit(1);
    }



    
    // round 1: get Template
    fseek(fp, 0, SEEK_SET);
    while(fgets(buf, MAX_LINE_SIZE, fp)) {
        int bl = strlen(buf);
        if(buf[bl - 1] == '\n') {
            buf[bl - 1] = '\0';
            bl --;
        }

        Template *t = new Template(buf, meta->delim);

        // tPP::print(t);

        int Tid = -1;
        for(int i = 0; i < meta->T.size(); i ++) if(t->Vcnt == meta->T[i]->Vcnt) {
            bool flag = true;
            for(int j = 0; j <t->Vcnt; j++) if(t->D[j] != meta->T[i]->D[j]) { flag = false; break; }
            if(flag) {
                Tid = i;
                break;
            }
        }

        if(Tid != -1) {
            meta->T[Tid]->merge(t);
            meta->Eid.push_back(Tid);
            this->SketchLineS[Tid]++;
        }
        else {
            meta->T.push_back(new Template(buf, meta->delim));
            meta->Eid.push_back(meta->T.size() - 1);
            this->SketchLineS.push_back(1);
        }
        delete t;
        meta->linetot++;
    }
    meta->ttot = meta->T.size();
    int stot = meta->ttot;
    printf("Parser: sketch group complete, total sketch: %d\n", stot);


    // get dict map
    meta->dtot = 0;
    for(int i = 0; i < meta->ttot; i++) {
        meta->dict_map[i] = std::vector<int>();
        for(int j = 0; j < meta->T[i]->Vcnt; j++) {
            if(meta->T[i]->if_constant[j] == false) {
                int DictId = meta->dtot ++ ;
                meta->dict_map[i].push_back(DictId);
            }
            else {
                meta->dict_map[i].push_back(-1);
            }
        }
    }




    // round 2: get Term occurence time
    for(int i = 0; i < meta->dtot; i++) this->wei.push_back(new std::map<std::string, int>);
    for(int i = 0; i < meta->dtot; i++) this->wei[i]->clear();

    int lineId = 0;
    fseek(fp, 0, SEEK_SET);
    while(fgets(buf, MAX_LINE_SIZE, fp)) {
        int bl = strlen(buf);
        if(buf[bl - 1] == '\n') {
            buf[bl - 1] = '\0';
            bl --;
        }

        Template_noDelim *t = new Template_noDelim(buf, meta->delim);

        int Tid = meta->Eid[lineId];
        for(int i = 0; i < t->Vcnt; i++) if(meta->T[Tid]->if_constant[i] == false) {
            if(this->wei[meta->dict_map[Tid][i]]->find(t->T[i].getString()) == this->wei[meta->dict_map[Tid][i]]->end()) {
                (*this->wei[meta->dict_map[Tid][i]])[t->T[i].getString()] = 0;
            }
            (*this->wei[meta->dict_map[Tid][i]])[t->T[i].getString()] ++;
        }

        delete t;
        lineId ++;
    }

    // for(int i = 0; i < 10; i++) {
    //     if(i != 8) continue;
    //     for(int j = 0; j < meta->T[i]->Vcnt; j++) {
    //         if(j != 4) continue;
    //         if(meta->T[i]->if_constant[j] == false ) {
    //             int cnt = 0;
    //             for(const auto &p : *(this->wei[meta->dict_map[i][j]])) {
    //                 printf("T%d Pos%d   <%s> : %d\n", i, j, p.first.c_str(), p.second);
    //                 // cnt++; if(cnt > 10) break;
    //             }
    //         }
    //     }
    // }




    // round 3: decide term set to be into the unit
    // just use the wei[] is enough
    for(int Tid = 0; Tid < meta->ttot; Tid ++) {
        meta->if_unit[Tid] = std::vector<bool>();
        for(int PosId = 0; PosId < meta->T[Tid]->Vcnt; PosId ++) {
            meta->if_unit[Tid].push_back(false);
        }
    }
    for(int Tid = 0; Tid < meta->ttot; Tid ++) {
        if(SketchLineS[Tid] < LINETOT_BELOW_THIS_DO_NOT_USE_UNIT) continue;
        for(int PosId = 0; PosId < meta->T[Tid]->Vcnt; PosId ++) {
            if(meta->T[Tid]->if_constant[PosId] == false) {
                int badTermCnt = 0;
                for(const auto &p: *this->wei[meta->dict_map[Tid][PosId]]) {
                    if(p.second <= 1) badTermCnt ++;
                }
                if(badTermCnt < BAD_TERM_CNT_BELOW_THIS_DO_NOT_USE_UNIT) continue;
                meta->if_unit[Tid][PosId] = true;
            }
        }
    }
    for(int Tid = 0; Tid < meta->ttot; Tid ++) {
        int MaxBlockId = this->SketchLineS[Tid] / DEFAULT_INDEX_BLOCK_SIZE;
        if(this->SketchLineS[Tid] % DEFAULT_INDEX_BLOCK_SIZE > 0) MaxBlockId ++;
        int MaxUid = MaxBlockId / DEFAULT_UNIT_BLOCK_RATIO;
        if(MaxBlockId % DEFAULT_UNIT_BLOCK_RATIO > 0) MaxUid ++;

        this->ubtot.push_back(MaxUid);
        meta->ubtot.push_back(MaxUid);
    }




    // round4: check
    // check
    puts("PosTermParser::parse() complete");




    // gc
    // for(int i = 0; i < meta->dtot; i++) delete this->wei[i];
    fclose(fp);
    // puts("Parser: gc() complete");

}

void MetaParser::build(Meta *meta, const std::string &Ipath) {
    
    // check
    if(meta->Eid.size() != meta->linetot) { puts("Error in Meta::build(): Eid.size() != meta->linetot"); exit(1); }

    // init dict, table, index
    for(int i = 0; i < meta->dtot; i++) meta->dict.push_back(new DICT_H::Dict());
    for(int i = 0; i < meta->ttot; i++) meta->table.push_back(new Table(meta->T[i], meta->dict, meta->dict_map[i], 0));
    for(int i = 0; i < meta->ttot; i++) meta->index.push_back(new Index_Template(meta->T[i], meta->table[i], meta->dict, meta->dict_map[i]));
    for(int i = 0; i < meta->ttot; i++) meta->unit.push_back(new Unit_Template(ubtot[i], meta->T[i], meta->if_unit[i]));
    for(int i = 0; i < meta->dtot; i++) meta->ab.push_back(new Abstract(""));

    // fill
    FILE *fp = fopen(Ipath.c_str(), "r");
    if(fp == NULL) { puts("Parser::build file open fail"); exit(1); }
    char buf[MAX_LINE_SIZE];
    int Lineid = 0;
    std::vector<Template_noDelim *> LineS;
    std::vector<std::vector<int>*> myLine;
    for(int i = 0; i < meta->ttot; i++) myLine.push_back(new std::vector<int>());
    while(fgets(buf, MAX_LINE_SIZE, fp)) {
        int bl = strlen(buf);
        if(buf[bl-1] == '\n') {
            buf[bl-1] = '\0';
            bl --;
        }
        // printf("Processing line %d\n", Lineid);

        if(meta->Eid[Lineid] < 0 || meta->Eid[Lineid] >= meta->T.size()) {puts("Error: Invalid fa."); exit(1);}

        myLine[meta->Eid[Lineid]]->push_back(Lineid);
        LineS.push_back(new Template_noDelim(buf, meta->delim));
        // index[Eid[Lineid]]->insert(buf, Lineid, delim);
        Lineid ++;
    }



    // build index, dict, table, unit, abstract
    for(int i = 0; i < meta->ttot; i++) {
        for(int j = 0; j < myLine[i]->size(); j ++) {
            Template_noDelim *nw = LineS[myLine[i]->at(j)];
            for(int PosId = 0; PosId < meta->T[i]->Vcnt; PosId ++) {
                if(meta->T[i]->if_constant[PosId] == false) {
                    meta->ab[meta->dict_map[i][PosId]]->merge(Abstract(nw->T[PosId].getString()));
                    // if(i == 51 && PosId == 11) printf(" line %d:   <%s>  with  <%s>    text<%s>\n", j, Abstract(nw->T[PosId].getString()).getStr().c_str(),
                    //     meta->ab[meta->dict_map[i][PosId]]->getStr().c_str(), nw->T[PosId].getStr());
                    if(meta->if_unit[i][PosId] == true) {
                        // printf("%d %d %d: <%s>\n", i, PosId, j, nw->T[PosId].getString().c_str());
                        if((*this->wei[meta->dict_map[i][PosId]])[nw->T[PosId].getString()] <= 1) {
                            int BlockId = j / DEFAULT_INDEX_BLOCK_SIZE;
                            meta->unit[i]->insert(PosId, BlockId, nw->T[PosId].getString());
                            nw->T[PosId].set(place_holder);
                        }
                    }

                    // std::ostringstream oss; meta->ab[meta->dict_map[i][PosId]]->serialize(oss);
                    // int abTypeId = meta->ab[meta->dict_map[i][PosId]]->getTypeId();
                    // // printf("T%d Pos%d line%d:  Term <%s>   nwAbstract<%s: %d>\n", i, PosId, j, nw->T[PosId].getString().c_str(), oss.str().c_str(), abTypeId);
                    // Abstract abnw(nw->T[PosId].getString());
                    // printf("nwAbstract<%d>\n", abnw);
                    // getchar();
                }
            }
            meta->index[i]->insert(*nw, myLine[i]->at(j));
        }
    }

    fclose(fp);

    for(int i = 0; i < meta->table.size(); i ++) meta->BlockCount.push_back(meta->table[i]->getBlockCount());
    for(int i = 0; i < meta->index.size(); i ++) {
        int Variable_cnt = 0;
        for(int j = 0; j < meta->T[i]->Vcnt; j ++) if(meta->T[i]->if_constant[j] == false) Variable_cnt ++;
        meta->IndexCount.push_back(Variable_cnt);
    }



    // gc
    for(int i = 0; i < meta->dtot; i++) delete this->wei[i];
    for(int i = 0; i < LineS.size(); i ++) delete LineS[i];
    for(int i = 0; i < myLine.size(); i++) delete myLine[i];
}