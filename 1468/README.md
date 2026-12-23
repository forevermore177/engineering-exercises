1. 链表中常见需要**审核**的情况：
    - 空链表
    - 单元素（头=尾，不可拆开if&else处理）
    - 第一次插入（头插、尾插）
    - 一个元素删除（头删、尾删）
2. 本题实际上给出了大部分情况下链表处理的**模版**，可以作为参考！
```cpp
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
  // 复制另外一个链表中的数据，注意考虑空
  LinkedList(const LinkedList& other) : sizeis(other.sizeis) {
    if (sizeis != 0) {
      Node<T>* other_ptr = other.head;
      Node<T>* pre = nullptr;// 便于head的检验、tail的维护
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
      // 维护tail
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
};



```