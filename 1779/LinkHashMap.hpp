#ifndef FINAL_SRC_HPP
#define FINAL_SRC_HPP

#include <cstddef>
#include <string>
#include <vector>
using namespace std;

class LinkedHashMap;
struct Node{
    Node* next=nullptr;
    Node* timePre=nullptr;
    Node* timeNext=nullptr;

    int key=0;
    string value;
};

struct Data{
    int key;
    string value;
};

vector<Data> traverseByTime(const LinkedHashMap& obj);
vector<Data> traverseByIndex(const LinkedHashMap& obj);

class LinkedHashMap{
// todo: Modify "beg", "current" and related parts in the constructor as you wish.
// todo: 你可以根据自己写链表的习惯修改或删除头尾节点并对应修改构造函数。
public:
    int len;
    Node** array;
    Node* beg;
    Node* current;
    vector<Data> (*forEachMethod)(const LinkedHashMap& obj);

    LinkedHashMap(int _len_,bool forEachByTime){
        len=_len_;
        beg=nullptr;
        current=beg;
        array=new Node* [len];
        for(int i=0;i<len;i++)
            array[i]=nullptr;
        if(forEachByTime)
            forEachMethod=traverseByTime;
        else
            forEachMethod=traverseByIndex;
    }

    ~LinkedHashMap(){
        for (int i=0;i<len;i++){
            //delete [] array[i];
            Node* curp = array[i];
            Node* nexp;
            while (curp != nullptr){
                nexp = curp->next;
                delete curp;
                curp = nexp;
            }
        }
        delete [] array;
    }

    void insert(int key,string value){
        Node* newp;
        newp = new Node;
        newp->key = key;
        newp->value = value;
        if (array[key] == nullptr){
            array[key] = newp;
        }
        else{
            // ？！头插？！
            newp->next = array[key];
            array[key] = newp;
        }
        if (beg == nullptr){
            beg = current = newp;
        }
        else{
            newp->timePre = current;
            current->timeNext = newp;
            current = newp;
        }
    }

    void remove(int key,string value){
        Node* search = array[key];
        Node* pre = nullptr;
        while (search != nullptr){
            if (search->value == value){
                if (array[key] == search){
                    array[key] = search->next;
                }
                else{
                    pre->next = search->next;
                }
                if (search == beg && search == current){
                    beg = current = nullptr;
                }
                else if (beg == search){
                    beg = search->timeNext;
                    beg->timePre = nullptr;
                }
                else if (current == search){
                    current = search->timePre;
                    current->timeNext = nullptr;
                }
                else{
                    search->timePre->timeNext = search->timeNext;
                    search->timeNext->timePre = search->timePre;
                }
                delete search;
                if (pre == nullptr) search = array[key];
                else search = pre->next;
            }
            else{
                pre = search;
                search = search->next;
            }
            
        }
    }

    vector<string> ask(int key)const{
        vector<string> ans;
        Node* curp = array[key];
        while (curp != nullptr) {
            ans.push_back(curp->value);
            curp = curp->next;
        }
        return ans;
    }

    vector<Data> forEach()const{
        return forEachMethod(*this);
    }
};

vector<Data> traverseByTime(const LinkedHashMap& obj){
    vector<Data> ans;
    Node* curp = obj.beg;
    while (curp != nullptr){
        ans.push_back({curp->key,curp->value});
        curp = curp->timeNext;
    }
    return ans;
}

vector<Data> traverseByIndex(const LinkedHashMap& obj){
    vector<Data> ans;
    for (int i=0;i<obj.len;i++){
        Node* curp = obj.array[i];
        while (curp != nullptr) {
            ans.push_back({curp->key, curp->value});
            curp = curp->next;
        }
    }
    return ans;
}

#endif //FINAL_SRC_HPP