1. 指针变量需要修改：*&head 必须也要引用
2. 需要遍历并对链表进行处理：**先摘链**
```cpp
void execute_task(std::vector<Task*>& ans) {
    TaskNode* prehead = heads[current_slot];  // 整体摘下
    heads[current_slot] = nullptr;            // 槽先清空
    TaskNode* cur = prehead;
    while (cur != nullptr) {
      TaskNode* nxt = cur->next;
      cur->next = nullptr;
      if (cur->time == 0) {
        ans.push_back(cur->task);
        TimingWheel* find = this;
        while (find->low != nullptr) find = find->low;
        cur->time = cur->task->getPeriod();
        find->add_task(cur);
      }
      else {
        cur->time = cur->time % interval;
        low->add_task(cur);
      }
      cur = nxt;
    }
  }
```
3. 实际上推荐写法：
```cpp
Node* insert_(Node* head, Node* cur);
Node* delete_(Node* head, Node* cur);
```
为什么？因为**不能保证**引用返回的head不是拷贝值，所以最安全的方法必然是对**头节点**重新赋值
4. 如果对链表顺序不做要求：使用**头插**！避免TLE！