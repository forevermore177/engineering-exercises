本题主要考察对于STL容器的进一步理解。需要注意的点有：
1. 对于vector的遍历
```cpp
for (auto x:v){...} 
```
x是值遍历！即，如果需要修改x的值，必须写为`&x`
2. 关于set的删除
假如想要删除多个元素，下面这种写法是**错误的**
```cpp
for (auto it = active.begin(); it != active.end(); it++) {
      if (it->endpoint >= i.startpoint) return;
      LiveInterval tmp = *it;
      active.erase(it);
      free_reg.push_back(tmp.location->getId());
    }
```
原因是在循环中删除时造成了**迭代器失效**，导致++、end等等无法正常进行。一种无脑的修补方式是
```cpp
std::vector<LiveInterval> to_delete;
    for (auto it = active.begin(); it != active.end(); it++) {
      // 注意此处是break而不是return，否则会造成未删除
      if (it->endpoint >= i.startpoint) break;
      LiveInterval tmp = *it;
      to_delete.push_back(tmp);
      free_reg.push_back(tmp.location->getId());
    }
    for (auto s : to_delete) {
      auto it = active.find(s);
      active.erase(it);
    }
```
3. set中自定义比较。一般而言，需要比较的是自定义的结构体。那么可以引入
```cpp
struct self_define{
    // members
    // ...
    bool operator <(const self_define& other) const{
        // ...
    }
};
```
注意上面` const{`不可去掉const，原因是set比较要求**比较const元素**，否则会导致编译错误，非常致命

4. 原先的spill是**完全错误的**
```cpp
void spillAtInterval(LiveInterval &i) {
    if (!active.empty()) {
      auto it = active.rbegin();
      if (it->endpoint > i.endpoint) {
        i.location = it->location;
        LiveInterval tmp = *it;
        active.erase(*it);
        tmp.location = new StackSlot;
        active.insert(i);
        return;
      }
    }
    i.location = new StackSlot;
  }
```
因为这样只是删掉了active中的对象，而active是拷贝而来（insert、erase）等等。所以需要改动本身的`std::vector<LiveInterval> &intervalList`,就**必须**把最开始的active设置成**指针**