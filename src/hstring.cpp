#include "hstring.h"
#include <stack>

//char字符串长度，不含'\0'
int str_len(const char* s){
    int i = 0;
    while(s[i] != '\0') {
        i++;
    }
    return i;
}

//拷贝char字符串
void str_cpy(const char* src, char* dst, int size) {
    for(int i = 0; i < size; ++i) {
        dst[i] = src[i];
    }
    dst[size] = '\0';
}

//kmp算法：查找首次出现的子串，返回子串出现的第一个位置
static int kmp_find(
    const char* text, 
    size_t text_len, 
    const char* pattern, 
    size_t pattern_len) {
    // 模式串为空或比文本串长，不可能找到
    if (pattern_len == 0 || text_len < pattern_len) {
        return -1;  
    }
    
    // 构建next数组
    int* next = new int[pattern_len];
    next[0] = -1;
    
    int i = 0, j = -1;
    while (i < static_cast<int>(pattern_len) - 1) {
        if (j == -1 || pattern[i] == pattern[j]) {
            i++;
            j++;
            if (pattern[i] != pattern[j]) {
                next[i] = j;
            } else {
                next[i] = next[j];
            }
        } else {
            j = next[j];
        }
    }

    i = 0;  // text的索引
    j = 0;  // pattern的索引
    
    while (i < static_cast<int>(text_len) && j < static_cast<int>(pattern_len)) {
        if (j == -1 || text[i] == pattern[j]) {
            i++;
            j++;
        } else {
            j = next[j];
        }
    }
    
    delete[] next; 
    
    // 如果找到，返回开始位置
    if (j == static_cast<int>(pattern_len)) {
        return i - j;
    }
    return -1;
}

//将整数转换为字符串
char* IntToChar(int num) {
    //单独处理num==0的情况
    if (num == 0) {
        char* result = new char[2];
        result[0] = '0';
        result[1] = '\0';
        return result;
    }
    
    std::stack<char> s;
    bool is_negative = false;
    
    //处理负数
    if (num < 0) {
        is_negative = true;
        num = -num;
    }
    
    //处理0的情况已经在上面处理了，这里不会出现n==0
    int n = num;
    while (n != 0) {
        int tmp = n % 10;
        s.push(tmp + '0');
        n /= 10;
    }

     //计算需要的空间：数字位数 + 负号(1或0) + 结束符
    size_t size = s.size() + (is_negative ? 1 : 0) + 1;
    char* result = new char[size];
    
    int idx = 0;
    
    // 如果有负号，先放负号
    if (is_negative) {
        result[idx++] = '-';
    }
    
    // 从栈中取出数字
    while (!s.empty()) {
        result[idx++] = s.top();
        s.pop();
    }
    
    result[idx] = '\0';
    return result;
}

hstring::hstring(){
    buffer = new char[INIT_BUFFER_SIZE];
    buffer_size = INIT_BUFFER_SIZE;
    buffer[0] = '\0';
    data_length = 0;
}

hstring::hstring(const char* str) {
    if(str == nullptr) {
        buffer = new char[INIT_BUFFER_SIZE];
        buffer_size = INIT_BUFFER_SIZE;
        buffer[0] = '\0';
        data_length = 0;
    }else{
        //当前需要存储的长度
        data_length = str_len(str);

        if(data_length + 1 <= INIT_BUFFER_SIZE) {//初始缓冲区大小足够
            buffer = new char[INIT_BUFFER_SIZE];
            buffer_size = INIT_BUFFER_SIZE;
        }else{//不够要按两倍扩展
            buffer_size = INIT_BUFFER_SIZE;
            while(buffer_size < data_length + 1) {
                buffer_size *= 2;
            }
            buffer = new char[buffer_size];
        }
        str_cpy(str, buffer, static_cast<int>(data_length));
    }
}


hstring::hstring(const hstring& other) {
    if(other.data_length == 0) {
        buffer = new char[INIT_BUFFER_SIZE];
        data_length = 0;
        buffer[0] = '\0';
    }else {
        data_length = other.data_length;

        if(data_length + 1 <= INIT_BUFFER_SIZE) {//初始缓冲区大小足够
            buffer = new char[INIT_BUFFER_SIZE];
            buffer_size = INIT_BUFFER_SIZE;
        }else{//不够直接创建other.buffer_size大小，因为该值一定是2倍INIT_BUFFER_SIZE的整数倍
            buffer = new char[other.data_length];
            buffer_size = other.data_length;
        }

        str_cpy(other.buffer, buffer, static_cast<int>(data_length));
    }

}

hstring::~hstring()
{
    // 释放动态分配的内存
    if (buffer != nullptr) {
        delete[] buffer;
        buffer = nullptr;
    }
    buffer_size = 0;
    data_length = 0;
}


std::ostream& operator<< (std::ostream& os, const hstring& obj) {
    os << obj.buffer;
    return os;
}

hstring operator+ (const hstring& lhs, const hstring& rhs) {
    hstring result;
    size_t newLen = lhs.data_length + rhs.data_length;

    if(newLen + 1 <= result.INIT_BUFFER_SIZE) {
        str_cpy(lhs.buffer, result.buffer, lhs.data_length);
        str_cpy(rhs.buffer, result.buffer + lhs.data_length, rhs.data_length);
        result.data_length = newLen;
        result.buffer[newLen] = '\0';
    }else {
        size_t new_size = result.INIT_BUFFER_SIZE;
        while(newLen + 1 > new_size) {
            new_size *= 2;
        }
        char* new_buffer = new char[new_size];
        str_cpy(lhs.buffer, new_buffer, lhs.data_length);
        str_cpy(rhs.buffer, new_buffer + lhs.data_length, rhs.data_length);
        
        if(result.buffer != nullptr) {
            delete[] result.buffer;
        }

        result.buffer = new_buffer;
        result.buffer_size = new_size;
        result.data_length = newLen;
        result.buffer[newLen] = '\0';   
    }
    return result;
}

hstring operator+ (const hstring& lhs, const char* str) {
    hstring result;
    size_t newLen = lhs.data_length + strlen(str);

    if(newLen + 1 <= result.INIT_BUFFER_SIZE) {
        str_cpy(lhs.buffer, result.buffer, lhs.data_length);
        str_cpy(str, result.buffer + lhs.data_length, strlen(str));
        result.data_length = newLen;
        result.buffer[newLen] = '\0';
    }else {
        size_t new_size = result.INIT_BUFFER_SIZE;
        while(newLen + 1 > new_size) {
            new_size *= 2;
        }
        char* new_buffer = new char[new_size];
        str_cpy(lhs.buffer, new_buffer, lhs.data_length);
        str_cpy(str, new_buffer + lhs.data_length, strlen(str));
        
        if(result.buffer != nullptr) {
            delete[] result.buffer;
        }

        result.buffer = new_buffer;
        result.buffer_size = new_size;
        result.data_length = newLen;
        result.buffer[newLen] = '\0';   
    }
    return result;
}

hstring operator- (const hstring& lhs, const char* rhs) {
    //子串为空，返回原字符串
    if(rhs == nullptr || rhs[0] == '\0') {
        return hstring(lhs);
    }

    int pos = kmp_find(lhs.buffer, lhs.data_length, rhs, str_len(rhs));
    if(pos == -1) {
        std::cout << "子串未找到" << std::endl;
        return hstring(lhs);
    }

    hstring result = lhs;
    size_t newLen = lhs.data_length - str_len(rhs);
    //将被删除子串的后面内容前移
    size_t dest_idx = pos;
    size_t source_idx = dest_idx + str_len(rhs);

    while (source_idx < result.data_length) {
        result.buffer[dest_idx++] = result.buffer[source_idx++];
    }

    result.data_length = newLen;
    result.buffer[newLen] = '\0';//自动截断后面的内容

    return result;  
}


int hstring::find(const char* rhs) const {
    int pos = kmp_find(this->buffer, this->data_length, rhs, str_len(rhs));
    if(pos == -1) {
        std::cout << "未找到子串" << std::endl;
    }
    return pos;
}

hstring& hstring::operator= (int rhs) {
    char* tmp = IntToChar(rhs);
    size_t newLen = str_len(tmp);

    if (buffer_size >= newLen + 1) {
        str_cpy(tmp, buffer, newLen);
        data_length = newLen;
    } else {
        size_t new_size = INIT_BUFFER_SIZE;
        while (new_size < newLen + 1) {
            new_size *= 2;
        }

        char* new_buffer = new char[new_size];
        str_cpy(tmp, new_buffer, newLen);

        delete[] buffer;

        buffer = new_buffer;
        buffer_size = new_size;
        data_length = newLen;
    }

    delete[] tmp;

    return *this;
}


//从pos位置查找old_str,并把它替换为new_str
hstring& hstring::replace(int pos, const char* old_str, const char* new_str) {    
    int old_len = str_len(old_str);
    int new_len = str_len(new_str);
    
    if (pos >= data_length) {
        std::cout << "pos越界" << std::endl;
        return *this;
    }
    
    //调用kmp查找：从pos位置开始，查找old_str
    int find_pos = kmp_find(buffer + pos, data_length - pos, old_str, old_len);
    
    if (find_pos == -1) {
        std::cout << "子串未找到" << std::endl;
        return *this;
    }
    
    //old_str在buffer中的下标
    int actual_pos = pos + find_pos;
    
    //计算替换后的新长度
    int old_total_len = data_length;
    int new_total_len = data_length - old_len + new_len;
    
    if (new_total_len + 1 <= buffer_size) {
        //不需要扩容buffer，原地修改
        if (new_len == old_len) {
            // 长度相同，直接覆盖
            for (int i = 0; i < new_len; ++i) {
                buffer[actual_pos + i] = new_str[i];
            }
        } else if (new_len < old_len) {
            for (int i = 0; i < new_len; ++i) {
                buffer[actual_pos + i] = new_str[i];
            }
            //后面的字符要前移
            int chars_to_move = old_total_len - (actual_pos + old_len);
            int dest = actual_pos + new_len;
            int src = actual_pos + old_len;
            for (int i = 0; i < chars_to_move; ++i) {
                buffer[dest + i] = buffer[src + i];
            }
            data_length = new_total_len;
            buffer[data_length] = '\0';
        } else {
            //新串比旧串长，需要后移后面的字符
            int chars_to_move = old_total_len - (actual_pos + old_len);
            for (int i = chars_to_move; i > 0; --i) {
                int src_idx = actual_pos + old_len + i - 1;
                int dest_idx = actual_pos + new_len + i - 1;
                buffer[dest_idx] = buffer[src_idx];
            }
            
            //复制新字符串到位置
            for (size_t i = 0; i < new_len; ++i) {
                buffer[actual_pos + i] = new_str[i];
            }
            data_length = new_total_len;
            buffer[data_length] = '\0';
        }
    } else {
        //需要扩大buffer容量
        int new_buffer_size = buffer_size;
        while (new_buffer_size < new_total_len + 1) {
            new_buffer_size *= 2;
        }
        char* new_buffer = new char[new_buffer_size];
        //先复制替换点之前的部分
        for (int i = 0; i < actual_pos; ++i) {
            new_buffer[i] = buffer[i];
        }
        
        //再复制新字符串
        for (int i = 0; i < new_len; ++i) {
            new_buffer[actual_pos + i] = new_str[i];
        }
        
        //最后复制替换点之后剩余的部分
        int src_idx = actual_pos + old_len;
        int dest_idx = actual_pos + new_len;
        int remaining_chars = old_total_len - src_idx;
        
        for (int i = 0; i < remaining_chars; ++i) {
            new_buffer[dest_idx + i] = buffer[src_idx + i];
        }
        
        new_buffer[new_total_len] = '\0';
        delete[] buffer;
        buffer = new_buffer;
        buffer_size = new_buffer_size;
        data_length = new_total_len;
    }
    
    return *this;
}
