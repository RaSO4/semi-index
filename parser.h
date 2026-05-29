#pragma once

#include <cstring>
#include <vector>
#include <set>
#include <queue>

#include "dict.h"
#include "table.h"
#include "index.h"

#include "meta.h"

#include "tPP.h"
#include "utils.h"

namespace PARSER {

    namespace Parser_by_Epsilon { 
        
        void parse_by_epsilon(FILE *fp, Meta *meta, double epsilon);
        
    };

    #if 0

    namespace Parser_by_Eta {
        struct Node_Template {
            int Vcnt;

            int split_PosId;
            int faId;
            std::map<std::string, int> son;

            bool if_final;

            std::vector<bool> if_constant;
            std::vector<std::set<std::string>> Dict;
            std::vector<int> LineId;

            Node_Template(int Vcnt, int faId);
            Node_Template() = delete;
            ~Node_Template();
            void insert(const Template &src, int Lineid);
        };

        class Tree {
            public:
            Tree(const Template &src, double Eta);
            Tree() = delete;
            ~Tree();

            bool if_belong_to(const std::string &src_Delim) const;
            int findTemplateId(const Template &src);
            void insert(const Template &src, int LineId, const std::vector<Template *> &LineS );

            double Eta;

            /**
             * @brief translate Tid in this Tree into global Tid & generate fa[]
             */
            void write(int &ttot, std::vector<Template *> &t, int *fa, bool *delim);

            private:
            int NewNode(int faId, std::string Term);
            void split(int Tid, int PosId, const std::vector<Template *> &LineS);

            int getDictSize(int Tid, int PosId) const;
            int getLineTot(int Tid) const;
            double getDensity(int Tid, int PosId) const;
            bool if_split(int Tid, int PosId);

            // tree
            int root;
            std::vector<Node_Template *> T;

            // template infoS
            int Vcnt;
            std::string DelimS;

            // line record
            std::vector<int> MyLineId;
        };

        void parse_by_Eta(FILE *fp, Meta *meta);
    }
    #endif

}

class Parser {
    public:
    virtual void init() = 0;
    virtual void parse(std::string src, double param, Meta *meta) = 0;
    virtual void group(Meta *src, Meta *dest) = 0;
    virtual void build(Meta *meta, const std::string &Ipath) = 0;
};

class EpsilonParser : public Parser { 
    public:
    void init() override;
    void parse(std::string src, double param, Meta *meta) override;
    void group(Meta *src, Meta *dest) override; // not finished
    void build(Meta *meta, const std::string &Ipath) override;
};
#if 0
class TermParser : public Parser { 
    public:
    void init() override;
    void parse(std::string src, double param, Meta *meta) override;
    void group(Meta *src, Meta *dest) override;
    void build(Meta *meta, const std::string &Ipath) override;
};

class PosTermParser : public Parser {
    public:
    void init() override;
    void parse(std::string src, double param, Meta *meta) override;
    void group(Meta *src, Meta *dest) override;
    void build(Meta *meta, const std::string &Ipath) override;
};
#endif
#if 0
class MetaParser : public Parser {
    public:
    void init() override;
    void parse(std::string src, double param, Meta *meta) override;
    void group(Meta *src, Meta *dest) override;
    void build(Meta *meta, const std::string &Ipath) override;

    std::vector<std::map<std::string, int> *> wei;
    std::vector<int> SketchLineS;
    std::vector<int> ubtot;
};
#else 
class MetaParser {
    public:
    void init();
    void parse(std::string src, double param, Meta *meta);
    void group(Meta *src, Meta *dest);
    void build(Meta *meta, const std::string &Ipath);

    std::vector<std::map<std::string, int> *> wei;
    std::vector<int> SketchLineS;
    std::vector<int> ubtot;

    MetaParser() {};
    ~MetaParser() {
        puts("~MetaParser()");
    };
};
#endif

#if 0
class EtaParser : public Parser { 
    public:
    void init() override;
    void parse(std::string src, double param, Meta *meta) override;
    void group(Meta *src, Meta *dest) override;
};
#endif