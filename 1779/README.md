### 审题不清：
插入在头节点！

### delete出错
链表的删除，应遍历归还，而非当成数组！

### 空指针操作：
双向链表删除节点中，需要担心只有一个元素的情况：若此时
```cpp
begin = search->timeNext;// begin 已经是nullptr！！！
begin->timePre = nullptr;
```
则出错