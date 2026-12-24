## 通过后的错误、问题总结
1. `new [n]`中一定要检查**n是否为0**，后者出错。常见情况比如：赋值、初始化一个**空数据结构**；调整为空
2. 移位操作的**画蛇添足**：n为实际移位数，**不需要**取模
3. 然而（幸好这次想到）对于循环移位，**需要取模**
```cpp
    n %= len;
    valarray ans(len);
    for (int i = 0; i < len; i++) {
      int pre_pos = (i - n + len) % len;
      ans.data[i] = data[pre_pos];
    }
    return ans;
```