 ## 1. 再一次出现的**TLE**
链表插到尾部，同样应当**维护尾节点**！

2. 这一段代码曾经写错，引以为戒
```cpp
// ✅
  friend void insert_(Node*& prehead, Node*& pretail, Node* cur) {
    cur->next = nullptr;
    if (pretail == nullptr) {
      prehead = cur;
    }
    else {
      pretail->next = cur;
    }
    pretail = cur;
  }
// ❌
  friend void insert_(Node*& prehead, Node*& pretail, Node* cur) {
    pretail = cur;
    cur->next = nullptr;
    if (pretail == nullptr) {
      prehead = cur;
    }
    else {
      pretail->next = cur;
    }
  }
```
3. 老老实实写`nullptr`更加保险！
```cpp
if (heads) delete[] heads;//不要写错成!heads
```
4. 做题中的“龙场悟道”：注意`dynamic_cast`中的类型，可能是**const**；另外，不支持常量指针的赋值，所以定义的时候也要定义成常量指针！
```cpp
class Node {
public:
  const Event* cur_e;
  Node* next;
  Node(const Event* e) {
    cur_e = e;
    next = nullptr;
  }
}
```

## 5. 一定要初始化
```cpp
Memo(int duration) : duration(duration) {
    // TODO(student): Implement this function
    heads = new Node*[duration + 1];
    tails = new Node*[duration + 1];
    // 初始化
    for (int i = 0; i <= duration; i++) {
      heads[i] = tails[i] = nullptr;
    }
  }
```
如果没有初始化，
## 数组里面的指针都是垃圾值！

## 6. 再次强调：每次`->next`前检查有没有可能是nullptr

7. 如果没用了别忘记删除，否则内存泄漏！
``` cpp
if (to_time <= duration)
    insert_(heads[to_time], tails[to_time], cur);
else
    delete cur;
```