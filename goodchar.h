#ifndef STRING_ARRAY_H
#define STRING_ARRAY_H

#include <cstring>  // For strcpy, strlen, etc.
#include <stdexcept>  // For std::out_of_range

class StringArray {
public:
    // 构造函数，初始化字符串数组的大小
    explicit StringArray(size_t size = 0) : size_(size), array_(nullptr) {
        if (size_ > 0) {
            array_ = new char*[size_];
            for (size_t i = 0; i < size_; ++i) {
                array_[i] = nullptr;
            }
        }
    }

    // 析构函数，释放所有内存
    ~StringArray() {
        clear();
    }

    // 禁止拷贝构造函数和赋值操作符，避免浅拷贝
    StringArray(const StringArray&) = delete;
    StringArray& operator=(const StringArray&) = delete;

    // 移动构造函数
    StringArray(StringArray&& other) noexcept : size_(other.size_), array_(other.array_) {
        other.size_ = 0;
        other.array_ = nullptr;
    }

    // 移动赋值操作符
    StringArray& operator=(StringArray&& other) noexcept {
        if (this != &other) {
            clear();
            size_ = other.size_;
            array_ = other.array_;
            other.size_ = 0;
            other.array_ = nullptr;
        }
        return *this;
    }

    // 获取数组大小
    size_t size() const {
        return size_;
    }

    // 获取某一项字符串，返回指向该字符串的指针
    const char* get(size_t index) const {
#ifndef NEVER_CHECK_AND_NO_EXCEPTION
        if (index >= size_) {
            throw std::out_of_range("Index out of range");
        }
#endif
        return array_[index];
    }

    // 设置某一项字符串，注意：需要确保传入的字符串不超过最大长度
    void set(size_t index, const char* str) {
#ifndef NEVER_CHECK_AND_NO_EXCEPTION
        if (index >= size_) {
            throw std::out_of_range("Index out of range");
        }
#endif
        delete[] array_[index];
        array_[index] = allocate_and_copy(str);
    }

    // 清空数组，释放所有内存
    void clear() {
        if (array_ != nullptr) {
            for (size_t i = 0; i < size_; ++i) {
                delete[] array_[i];
            }
            delete[] array_;
            array_ = nullptr;
        }
        size_ = 0;
    }

private:
    // 内部函数：分配内存并复制字符串
    char* allocate_and_copy(const char* str) const {
        size_t len = strlen(str) + 1;  // +1 for null terminator
        char* new_str = new char[len];
        std::memcpy(new_str, str, len);
        return new_str;
    }

    size_t size_;  // 数组大小
    char** array_; // 字符串数组
};

#endif // STRING_ARRAY_H
