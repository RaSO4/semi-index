#include "abstract.h"
#include <sstream>
#include <iomanip>
#include <bitset>




Abstract::~Abstract() {

}

Abstract::Abstract(const std::string &src) {
    // low and up
    this->lenMaxi = this->lenMini = 0;

    // pure number
    this->Maximum = this->Minimum = -1;

    // pure str

    if(src == "") this->typeId = -1;
    else {
        this->set(src);
    }
}

int Abstract::getTypeId() const {
    return this->typeId;
}

int Abstract::classify(const std::string &src) {
    bool hasDigit = false;
    bool hasAlpha = false;
    
    for (char c : src) {
        if (std::isdigit(c)) {
            hasDigit = true;
        } else if (std::isalpha(c)) {
            hasAlpha = true;
        } else {
            return 0;
        }
    }
    
    if (hasDigit && hasAlpha) {
        return 0;
    } else if (hasDigit) {
        return 1;
    } else if (hasAlpha) {
        return 2;
    }
    printf("err in Abstract: fail to classify %s\n", src.c_str());
    return -1;
}

void Abstract::set(const std::string &src) {
    this->typeId = this->classify(src);
    
    low.set(src);
    up.set(src);
    lenMini = lenMaxi = src.length();


    if(typeId == 0) {
        // this->ch = src;

        return ;
    }
    if(typeId == 1) {
        this->Maximum = this->Minimum = string_to_int(src);
        // printf("%s: %d\n", src.c_str(), this->Maximum);
        return ;
    }
    if(typeId == 2) {
        
        return ;
    }
    printf("unknown typeId %d\n", typeId);
    exit(1);
}

void Abstract::set(const Abstract &other) {
    
    low = other.low;
    up = other.up;
    lenMini = other.lenMini;
    lenMaxi = other.lenMaxi;

    this->typeId = other.typeId;

    // pure number
    this->Maximum = other.Maximum;
    this->Minimum = other.Minimum;

    // pure str
}

bool Abstract::if_belong(const Abstract &other) const {
    if(up.ifbigger(other.up) == false) return false;
    if(low.ifSmaller(other.low) == false) return false;
    if(other.lenMini < lenMini) return false;
    if(other.lenMaxi > lenMaxi) return false;
    
    if(typeId == 0) {
        return true;
    }
    if(typeId == 1) {
        if(other.typeId != 1) return false;
        if(other.Maximum > this->Maximum) return false;
        if(other.Minimum < this->Minimum) return false;
        return true;
    }
    if(typeId == 2) {
        if(other.typeId != 2) {
            return false;
        } else {
            return true;
        }
    }
    if(typeId == -1) {
        puts("error in Abstract::if_belong(): uninitialize typeId");
        exit(1);
    }
    return false;
}

void Abstract::merge(const Abstract &other) {

    up.upmerge(other.up);
    low.downmerge(other.low);
    lenMini = std::min(lenMini, other.lenMini);
    lenMaxi = std::max(lenMaxi, other.lenMaxi);

    if(this->typeId == 0) {
        this->typeId = 0;
    }
    if(this->typeId == 1) {
        if(other.typeId == 0) {
            this->typeId = 0;
        }
        if(other.typeId == 1) {
            this->typeId = 1;
            this->Maximum = std::max(this->Maximum, other.Maximum);
            this->Minimum = std::min(this->Minimum, other.Minimum);
        }
        if(other.typeId == 2) {
            this->typeId = 0;
        }
    }
    if(this->typeId == 2) {
        if(other.typeId == 0) {
            this->typeId = 0;
        }
        if(other.typeId == 1) {
            this->typeId = 0;
        }
        if(other.typeId == 2) {
            this->typeId = 2;
        }
    }
    if(this->typeId == -1) {
        this->set(other);
    }
}

void Abstract::serialize(std::ostringstream &oss) const {
    oss << this->typeId << " ";

    oss << low.serialize() << " ";
    oss << up.serialize() << " ";
    oss << lenMini << " " << lenMaxi << " ";
    if(this->typeId == 0) {
        
    }
    if(this->typeId == 1) {
        oss << " " << this->Minimum << " " << this->Maximum;
    }
    if(this->typeId == 2) {
        
    }
}

void Abstract::deserialize(const std::string &data) {

    std::istringstream iss(data);
    iss >> this->typeId;

    std::string data1, data2;
    iss >> data1 >> data2;
    low.deserialize(data1);
    up.deserialize(data2);
    iss >> lenMini >> lenMaxi;

    if(this->typeId == 0) {
        
    }
    if(this->typeId == 1) {
        iss >> this->Minimum >> this->Maximum;
    }
    if(this->typeId == 2) {
        
    }
}







// ABSTRACT::CharTypeAbstract

std::string ABSTRACT::CharTypeAbstract::serialize() const {
    std::ostringstream oss;
    for (int i = 32; i < 128; i += 8) {
        // 每 8 位转换为一个字节
        uint8_t byte = 0;
        for (int j = 0; j < 8; ++j) {
            if (tag[i + j]) {
                byte |= (1 << (7 - j)); // Set bit from left to right
            }
        }
        oss << std::hex << std::setw(2) << std::setfill('0') << (int)byte;
    }
    return oss.str();
}

void ABSTRACT::CharTypeAbstract::deserialize(const std::string &data) {
    // 将十六进制字符串反序列化为 tag[128] 数组
    int byteIndex = 32;
    for (size_t i = 0; i < data.length(); i += 2) {
        std::string byteStr = data.substr(i, 2);
        uint8_t byte = std::stoi(byteStr, nullptr, 16);
        for (int j = 0; j < 8; ++j) {
            tag[byteIndex++] = (byte & (1 << (7 - j))) != 0;
        }
    }
}
