## 本题的坑
### 字符串问题
#### 复制的小坑
当使用C语言使用字符串时，`strlen`读取的是去除`\0`外的字符长度，正确的复制应当写作
```cpp
    size_t lens = strlen(answer);
    answer_ = new char[lens+1];
    for (size_t i =0;i<lens;i++){
        answer_[i]=answer[i];
    }
    answer_[lens]='\0';
```
而下面这种**错误的**写法会导致**MLE**
```cpp
    size_t lens = strlen(answer);
    answer_ = new char[lens];
    for (size_t i =0;i<lens;i++){
        answer_[i]=answer[i];
    }
```

### 指针问题
#### 变量还是数组
仅仅看指针的声明是**远远不够**的，必须看**定义中的行为**。此时需要借助`cpp`文件，不难发现实则目标是字符串，也就是**字符字符数组**
这直接关乎到**赋值**的写法以及最终**归还**的写法

### 类的问题
#### 类与const
当成员是const类型，**必须**在构造函数中以**初始化列表**的形式定义，**不能**在函数体内写。

### 逻辑问题
#### score的初始化
必须在构造中初始化0
#### 行末空格判定
需要注意的是，即使一方走完了，另一方还有输出，也可能是正确的：比如未换行，且一方有空格
```cpp
        while (i!=leni){
            if (output[i] == ' ') i++;
            else return false;
        }
        while (j!=lenj){
            if (answer_[j]==' ') j++;
            else return false;
        }
        return true;
```
这样的修改也需要注意最后`return true`
#### score的修改
必须注意取高，千万不可写
```cpp
if (!CheckAnswer(output)) score_=0;
```