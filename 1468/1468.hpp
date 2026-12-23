#include <iostream>
using namespace std;

template <class T>
struct Node {
  T datas;
  Node* next;
};

template <class T>
class LinkedList {
protected:
  int sizeis;
  Node<T>* head;
  Node<T>* tail;

public:
  LinkedList() : sizeis(0), head(nullptr), tail(nullptr) {
  }
  LinkedList(const LinkedList& other) : sizeis(other.sizeis) {
    if (sizeis != 0) {
      Node<T>* other_ptr = other.head;
      Node<T>* pre = nullptr;
      for (int i = 0; i < sizeis; i++) {
        Node<T>* cur = new Node<T>;
        cur->datas = other_ptr->datas;
        if (pre != nullptr)
          pre->next = cur;
        else
          head = cur;

        pre = cur;
        other_ptr = other_ptr->next;
      }
      pre->next = nullptr;
      tail = pre;
    }
    else {
      head = tail = nullptr;
    }
  }
  void pushFront(const T& new_data) {
    Node<T>* cur = new Node<T>;
    cur->datas = new_data;

    if (sizeis == 0) {
      head = tail = cur;
      cur->next = nullptr;
    }
    else {
      cur->next = head;
      head = cur;
    }
    sizeis++;
  }
  void pushBack(const T& new_data) {
    Node<T>* cur = new Node<T>;
    cur->datas = new_data;
    if (sizeis == 0) {
      head = tail = cur;
      cur->next = nullptr;
    }
    else {
      tail->next = cur;
      cur->next = nullptr;
      tail = cur;
    }
    sizeis++;
  }
  T popFront() {
    T ans;
    if (sizeis == 0) {
    }
    else if (sizeis == 1) {  // 删完变空
      ans = head->datas;
      delete head;
      head = tail = nullptr;
      sizeis = 0;
    }
    else {
      Node<T>* to_del = head;
      head = head->next;
      ans = to_del->datas;
      delete to_del;
      sizeis--;
    }
    return ans;
  }
  T popBack() {  // 删完变空
    T ans;
    if (sizeis == 0) {
    }
    else if (sizeis == 1) {
      ans = head->datas;
      delete head;
      head = tail = nullptr;
      sizeis = 0;
    }
    else {
      Node<T>* to_del = tail;

      Node<T>* cur = head;
      while (cur->next != tail) {
        cur = cur->next;
      }
      tail = cur;
      // 注意更新指向
      cur->next = nullptr;
      ans = to_del->datas;
      delete to_del;
      sizeis--;
    }
    return ans;
  }
  int size() {
    return sizeis;
  }
  virtual ~LinkedList() {
    Node<T>* cur = head;
    while (cur != nullptr) {
      Node<T>* nxt = cur->next;
      delete cur;
      cur = nxt;
    }
    head = tail = nullptr;
  }
  void print() {
    Node<T>* cur = head;
    while (cur != nullptr) {
      cout << cur->datas << " ";
      cur = cur->next;
    }
    cout << "\n";
  }
  virtual const char* name() {
    return "wrong answer";
  };
  virtual T peak() {
    return T();
  };
  virtual T pop() {
    return T();
  };
  virtual void push(T val) {
    pushBack(val);
  };
};

template <class T>
class Stack : public LinkedList<T> {
public:
  const char* name() override {
    return "Stack";
  }
  T peak() override {
    if (LinkedList<T>::tail == nullptr) return T();
    return LinkedList<T>::tail->datas;
  }
  T pop() override {
    return LinkedList<T>::popBack();
  }
  void push(T val) override {
    LinkedList<T>::push(val);
  }
};

template <class T>
class Queue : public LinkedList<T> {
public:
  const char* name() override {
    return "Queue";
  }
  T peak() override {
    if (LinkedList<T>::head == nullptr) return T();
    return LinkedList<T>::head->datas;
  }
  T pop() override {
    return LinkedList<T>::popFront();
  }
  void push(T val) override {
    LinkedList<T>::push(val);
  }
};