#ifndef ARRAY_LIST_HPP
#define ARRAY_LIST_HPP


#include <iostream>

#define USE_OS

// Don't delete the error class below.
// 不要删除下面的错误类
class error : public std::exception {
private:
    std::string msg;

public:
    explicit error(const char *_msg_) : msg(_msg_) {}

    const char *toString() {
        return msg.c_str();
    }
};

template<class T>
class ArrayList {
    // todo
private:
    T* arr;
    int length;
public:
    ArrayList(){
        length = 0;
        arr =nullptr;
    }
    // constructor with a given array (T* arr, int length) 从已有的数组构造
    ArrayList(T* arr, int length){
        if (length<0) {
            throw error("invalid length");
        }
        this->length = length;
        this->arr = new T [length];
        for (int i=0;i<length;i++){
            this->arr[i]=arr[i];
        }
    }
    // constructor with fixed length (int length) 构造一个固定长度的数组
    ArrayList(int length){
        if (length<0) {
            throw error("invalid length");
        }
        this->length = length;
        this->arr = new T [length];
    }
    // copy constructor拷贝构造函数
    ArrayList(const ArrayList& brr){
        length = brr.length;
        arr = new T [length];
        for (int i=0;i<length;i++){
            arr[i]=brr.arr[i];
        }
    }
    
    // size()
    int size(){
        return length;
    }
    // operator[]
    // left
    T& operator[](int idx){
        if (idx <0 || idx>=length){
            throw error("index out of bound");
        }
        return arr[idx];
    }
    // right
    const T& operator[](int idx) const{
        if (idx <0 || idx>=length){
            throw error("index out of bound");
        }
        return arr[idx];
    }
    // operator+ 
    friend ArrayList operator+(const ArrayList& a,const ArrayList& b){
        ArrayList c;
        c.length = a.length+b.length;
        c.arr = new T [c.length];
        for (int i=0;i<a.length;i++){
            c.arr[i]=a.arr[i];
        }
        for (int i=0;i<b.length;i++){
            c.arr[i+a.length]=b.arr[i];
        }
        return c;
    }
    // operator=
    ArrayList& operator = (const ArrayList& other){
        if (this == &other) return *this;
        length =other.length;
        delete  [] arr;
        arr=new T[length];
        for (int i=0;i<length;i++){
            arr[i]=other[i];
        }
        return *this;
    }
    // operator==
    friend bool operator == (const ArrayList& a, const ArrayList& b){
        if (a.length!=b.length) return false;
        for (int i=0;i<a.length;i++){
            if (a.arr[i]!=b.arr[i]) return false;
        }
        return true;
    }
    // operator!=
    friend bool operator != (const ArrayList& a, const ArrayList& b){
        if (a.length!=b.length) return true;
        for (int i=0;i<a.length;i++){
            if (a.arr[i]!=b.arr[i]) return true;
        }
        return false;
    }
#ifdef USE_OS
    // operator<<
    friend std::ostream& operator << (std::ostream& os,const ArrayList& a){
        for (int i=0;i<a.length;i++){
            os<<a.arr[i]<<" ";
        }
        return os;
    }

#else
    // Notice: if you don't know how to implement operator<<,
    // you can use the following two print() functions AND COMMENT
    // "#define USE_OS" IN LINE 6 to enable your print functions.
    // 如果你不知道如何重载operator<< ，请并注释掉
    // 第六行的 "#define USE_OS" 使得你的print() 函数能够正常使用。
    void print() {
        for (int i = 0; i < length; i++)
            std::cout << arr[i] << " ";
    }
    void print() const {
        for (int i = 0; i < length; i++)
            std::cout << arr[i] << " ";
    }

#endif

    //destructor析构函数
    ~ArrayList(){
        delete [] arr;
    }
};

#endif // ARRAY_LIST_HPP

template<class T>
void printList(ArrayList<T> list) {
#ifdef USE_OS
    std::cout << list << "\n";
#else
    list.print();
    std::cout << "\n";
#endif
}