#include <cstring>
#include <cctype>
#include <vector>






class Iss {
    public:
    Iss() = delete;
    ~Iss() = default;
    Iss(const std::vector<char> &src)
        : head(src.data()), tail(src.data() + src.size()) {};
    Iss(const char * src)
        : head(src), tail(src + std::strlen(src)) {};
    
    // inline int& operator>>(int &dest);
    inline int read(int &dest) {
        int num = 0;
        while(head < tail && !isdigit(*head)) head ++;
        while(head < tail && isdigit(*head)) num = (num*10) + (*head ^ 48), head ++;
        return num;
    }


    inline int diff() const { return tail - head; }
    

    private:
    const char *head;
    const char *tail;
};

class IssByte {
    public:
    IssByte() = delete;
    ~IssByte() = default;
    IssByte(const std::vector<char> &ByteStream)
        : head(ByteStream.data()), tail(ByteStream.data() + ByteStream.size()) {};
    IssByte(const char * ByteStream)
        : head(ByteStream), tail(ByteStream + strlen(ByteStream)) {};
    
    inline void read1Byte(int &dest) {
        dest = 0;
        dest |= (((static_cast<int>(*(head++))) << 0) & 0x000000ff);
    }
    inline void read2Byte(int &dest) {
        dest = 0;
        dest |= (((static_cast<int>(*(head++))) << 0) & 0x000000ff);
        dest |= (((static_cast<int>(*(head++))) << 8) & 0x0000ff00);
    }
    inline void read3Byte(int &dest) {
        dest = 0;
        dest |= (((static_cast<int>(*(head++))) << 0) & 0x000000ff);
        dest |= (((static_cast<int>(*(head++))) << 8) & 0x0000ff00);
        dest |= (((static_cast<int>(*(head++))) <<16) & 0x00ff0000);
    }
    inline void read4Byte(int &dest) {
        dest = 0;
        dest |= (((static_cast<int>(*(head++))) << 0) & 0x000000ff);
        dest |= (((static_cast<int>(*(head++))) << 8) & 0x0000ff00);
        dest |= (((static_cast<int>(*(head++))) <<16) & 0x00ff0000);
        dest |= (((static_cast<int>(*(head++))) <<24) & 0xff000000);
    }

    inline bool empty() const { return head == tail; }
    inline int diff() const { return tail - head; }

    private:
    const char *head;
    const char *tail;
};

class OssByte {
    public:
    OssByte() = delete;
    OssByte(std::vector<char>& ByteStream) : ByteStream(ByteStream) {};
    ~OssByte() = default;

    inline void write1Byte(int val) {
        ByteStream.push_back(static_cast<char>(val & 0xFF));       // 低位字节
    }
    inline void write2Byte(int val) {
        ByteStream.push_back(static_cast<char>(val & 0xFF));       // 低位字节
        ByteStream.push_back(static_cast<char>((val >> 8) & 0xFF)); // 高位字节
    }
    inline void write3Byte(int val) {
        ByteStream.push_back(static_cast<char>(val & 0xFF));         // 最低字节
        ByteStream.push_back(static_cast<char>((val >> 8) & 0xFF));   // 第二字节
        ByteStream.push_back(static_cast<char>((val >> 16) & 0xFF));  // 第三字节
    }
    inline void write4Byte(int val) {
        ByteStream.push_back(static_cast<char>(val & 0xFF));         // 最低字节
        ByteStream.push_back(static_cast<char>((val >> 8) & 0xFF));   // 第二字节
        ByteStream.push_back(static_cast<char>((val >> 16) & 0xFF));  // 第三字节
        ByteStream.push_back(static_cast<char>((val >> 24) & 0xFF));  // 最高字节
    }

    inline const std::vector<char> &data() const { return this->ByteStream; };


    private:
    std::vector<char>& ByteStream;
};