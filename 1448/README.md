## 补充与学习
### 1. pair的用法
1. 创建
```cpp
pair<class1,class2> name;//显示指出变量类型
make_pair(var1,var2);//自动推断变量类型
```
2. 与函数关联
```cpp
void Print(const pair<string,int>& name);//作参数
pair<string,int> cal();//作返回值
```
3. 解析pair
```cpp
pair<string,int> name;
string s = name.first;
int t = name.second;
//注意是“.”
```
### 2. 声明迭代器变量
以  `vector` 为例，
```cpp
std::vector<Task>::iterator it
// it 为 vector 的迭代器
```
