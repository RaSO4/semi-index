#pragma once

#include <string>
#include <iostream>
#include <sstream>
#include <cstring>
#include <cctype>


#include "constant.h"

#include "utils.h"

namespace ABSTRACT {
    class Abs {
        public:
        virtual int getTypeId() = 0;
        virtual void serialize(std::ostringstream &oss) const = 0;
        virtual void deserialize(const std::string &data) = 0;
        virtual void set(std::string &src) = 0;
        virtual void merge(const Abs &other) = 0; // only merge the same type
        virtual bool if_belog(const Abs &other) = 0;
    };
    // class PureNumber : public Abs {
    //     public:
    //     int getTypeId()  { return 1; }
    //     void serialize(std::ostringstream &oss) const override;
    //     void deserialize(const std::string &data) override;
    //     void set(std::string &src) override;
    //     void merge(const Abs &other) override;
    //     bool if_belog(const Abs &other) override;

    //     int Maximum, Minimum;
    // };
    // class PureString : public Abs {
    //     public:
    //     int getTypeId() { return 2; }
    //     void serialize(std::ostringstream &oss) const override;
    //     void deserialize(const std::string &data) override;
    //     void set(std::string &src) override;
    //     void merge(const Abs &other) override;
    //     bool if_belog(const Abs &other) override;
    // };
    // class MixType : public Abs {
    //     public:
    //     int getTypeId() { return 0; }
    //     void serialize(std::ostringstream &oss) const override;
    //     void deserialize(const std::string &data) override;
    //     void set(std::string &src) override;
    //     void merge(const Abs &other) override;
    //     bool if_belog(const Abs &other) override;
    // };


    class CharTypeAbstract {
        public:
        inline void clear() { memset(tag, 0, sizeof(tag)); }
        CharTypeAbstract() { this->clear(); };
        CharTypeAbstract(const CharTypeAbstract &other) { for(int i = 0; i < 128; i++) this->tag[i] = other.tag[i]; };
        CharTypeAbstract& operator=(const CharTypeAbstract &other) { for(int i = 0; i < 128; i++) this->tag[i] = other.tag[i]; return *this; }
        ~CharTypeAbstract() {};

        inline void set(const std::string &src) { clear(); for(auto ch : src) this->tag[ch] = true; }

        inline bool ifExist(char ch) const { return tag[ch]; }
        // return if this covers other
        inline bool ifbigger(const CharTypeAbstract &other) const {
            for(int i = 0; i < 128; i++) {
                if(other.tag[i] == true && this->tag[i] == false) return false;
            }
            return true;
        }
        inline void upmerge(const CharTypeAbstract &other) { for(int i = 0; i < 128; i++) if(other.tag[i]) this->tag[i] = true; }
        // return if other covers this
        inline bool ifSmaller(const CharTypeAbstract &other) const {
            for(int i = 0; i < 128; i++) {
                if(this->tag[i] == true && other.tag[i] == false) return false;
            }
            return true;
        }
        inline void downmerge(const CharTypeAbstract &other) { for(int i = 0; i < 128; i++) if(!other.tag[i]) this->tag[i] = false; }

        std::string serialize() const;
        void deserialize(const std::string &data);

        private:
        bool tag[128];
    };
};

class Abstract {
    private:
    int typeId;
    ABSTRACT::CharTypeAbstract low;
    ABSTRACT::CharTypeAbstract up;
    int lenMini;
    int lenMaxi;


    // pure number
    int Maximum, Minimum;

    // pure str
    int hastypeVec[24];
    int musttypeVec[24];

    // mixtype


    int classify(const std::string &src);

    public:
    ~Abstract();
    Abstract() = delete;
    Abstract(const std::string &src);

    // 0 for mix_type
    // 1 for pure number
    // 2 for pure str
    int getTypeId() const;
    void set(const std::string &src);
    void set(const Abstract &other);
    void merge(const Abstract &other);

    bool if_belong(const Abstract & other) const;

    void serialize(std::ostringstream &oss) const;
    void deserialize(const std::string &data);
    std::string getStr() const { std::ostringstream oss; serialize(oss); return oss.str(); }
};


// typeVec

/*
0 	00 	NUL 	空字符 0
1 	01 	SOH 	标题开始 1
2 	02 	STX 	正文开始
3 	03 	ETX 	正文结束
4 	04 	EOT 	传输结束
5 	05 	ENQ 	请求
6 	06 	ACK 	确认
7 	07 	BEL 	响铃
8 	08 	BS 	退格
9 	09 	HT 	水平制表符
10 	0A 	LF 	换行符
11 	0B 	VT 	垂直制表符
12 	0C 	FF 	换页符
13 	0D 	CR 	回车符
14 	0E 	SO 	移出
15 	0F 	SI 	输入
16 	10 	DLE 	数据链路转义
17 	11 	DC1 	设备控制1
18 	12 	DC2 	设备控制2
19 	13 	DC3 	设备控制3
20 	14 	DC4 	设备控制4
21 	15 	NAK 	拒绝
22 	16 	SYN 	同步
23 	17 	ETB 	传输块结束
24 	18 	CAN 	取消
25 	19 	EM 	结束标记
26 	1A 	SUB 	替换
27 	1B 	ESC 	转义
28 	1C 	FS 	文件分隔符
29 	1D 	GS 	字符分隔符
30 	1E 	RS 	记录分隔符
31 	1F 	US 	单元分隔符
32 	20 	空格 	空格符 2
33 	21 	! 	感叹号
34 	22 	" 	双引号
35 	23 	# 	井号
36 	24 	$ 	美元符号
37 	25 	% 	百分号
38 	26 	& 	和符号
39 	27 	' 	单引号
40 	28 	( 	左圆括号
41 	29 	) 	右圆括号
42 	2A 	* 	星号
43 	2B 	+ 	加号
44 	2C 	, 	逗号
45 	2D 	- 	减号
46 	2E 	. 	句点
47 	2F 	/ 	斜线
48 	30 	0 	数字0
49 	31 	1 	数字1
50 	32 	2 	数字2
51 	33 	3 	数字3
52 	34 	4 	数字4
53 	35 	5 	数字5
54 	36 	6 	数字6
55 	37 	7 	数字7
56 	38 	8 	数字8
57 	39 	9 	数字9
58 	3A 	: 	冒号
59 	3B 	; 	分号
60 	3C 	< 	小于号
61 	3D 	= 	等号
62 	3E 	> 	大于号
63 	3F 	? 	问号
64 	40 	@ 	@符号
65 	41 	A 	大写字母A
66 	42 	B 	大写字母B
67 	43 	C 	大写字母C
68 	44 	D 	大写字母D
69 	45 	E 	大写字母E
70 	46 	F 	大写字母F
71 	47 	G 	大写字母G
72 	48 	H 	大写字母H
73 	49 	I 	大写字母I
74 	4A 	J 	大写字母J
75 	4B 	K 	大写字母K
76 	4C 	L 	大写字母L
77 	4D 	M 	大写字母M
78 	4E 	N 	大写字母N
79 	4F 	O 	大写字母O
80 	50 	P 	大写字母P
81 	51 	Q 	大写字母Q
82 	52 	R 	大写字母R
83 	53 	S 	大写字母S
84 	54 	T 	大写字母T
85 	55 	U 	大写字母U
86 	56 	V 	大写字母V
87 	57 	W 	大写字母W
88 	58 	X 	大写字母X
89 	59 	Y 	大写字母Y
90 	5A 	Z 	大写字母Z
91 	5B 	[ 	左方括号
92 	5C 	\ 	反斜杠
93 	5D 	] 	右方括号
94 	5E 	^ 	插入符号
95 	5F 	_ 	下划线
96 	60 	` 	反引号
97 	61 	a 	小写字母a
98 	62 	b 	小写字母b
99 	63 	c 	小写字母c
100 	64 	d 	小写字母d
101 	65 	e 	小写字母e
102 	66 	f 	小写字母f
103 	67 	g 	小写字母g
104 	68 	h 	小写字母h
105 	69 	i 	小写字母
*/