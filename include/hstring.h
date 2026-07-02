#pragma once
#include <iostream>

class hstring
{
private:
    char* buffer; //动态缓冲区指针
    size_t buffer_size; //缓冲区总容量
    size_t data_length; //实际占用的容量，不含'\0'
    static const size_t INIT_BUFFER_SIZE = 128; //初始缓冲区容量
public:
    //构造函数与析构函数
    hstring();
    hstring(const char* str);
    hstring(const hstring& other);
    ~hstring();

    //运算符重载
    friend std::ostream& operator<< (std::ostream& os, const hstring& obj);
    friend hstring operator+ (const hstring& lhs, const hstring& rhs);
    friend hstring operator+ (const hstring& lhs, const char* str);
    friend hstring operator- (const hstring& lhs, const char* rhs);
    hstring& operator= (int rhs);

    //接口
    int find(const char* rhs) const;
    hstring& replace(int pos, const char* old_str, const char* new_str);
    
};

