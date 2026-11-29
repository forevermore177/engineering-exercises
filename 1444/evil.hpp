#ifndef EVIL_HPP
#define EVIL_HPP

#include <iostream>
#include <ostream>
using namespace std;

class Evil{
private:
    int st, ed, val;
    int *data;

public:

//构造函数
    Evil(int s=0,int e=0,int v=0){
        st=s;
        ed=e;
        val=v;
        data = new int [ed-st+1];
        for(int i = 0;i < ed-st+1;++i)
            data[i] = 0;
    }
//下标运算符重载
    int& operator [](int idx){
        if (idx<st || idx>ed) return data[0];
        return data[idx-st];
    }
//赋值运算符重载
    Evil& operator=(const Evil& right){
        if (this==&right) return *this;
        st=right.st;
        ed=right.ed;
        val=right.val;
        delete [] data;
        data = new int [ed-st+1];
        for(int i = 0;i < ed-st+1;++i)
            data[i] = right.data[i];
        return *this;
    }
//前缀++重载
    Evil& operator ++(){
        val++;
        return *this;
    }
//后缀++重载
    Evil operator++(int x){
        Evil tmp;
        tmp=*this;
        val++;
        return tmp;
    }
//输出重载
    friend ostream& operator<<(ostream& out, const Evil& e){
        out<<e.val<<" ";
        for (int i=0;i<e.ed-e.st+1;i++){
            out<<e.data[i]<<" ";
        }
        out<<"\n";
        return out;
    }
//析构函数
    ~Evil(){
        delete [] data;
    }
    void Print(){
        cout << val << " ";
        for(int i = 0;i < ed-st+1;++i)
            cout << data[i] <<" ";
        cout << endl;
    }
};

#endif//EVIL_HPP    