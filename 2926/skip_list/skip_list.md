# 跳表（Skip List）

## 题目描述

Vitalrubbish 最近在整理之前堆积如山的数据。此前那套基于哈希的分布式存储系统虽然能快速定位数据，却完全不支持「按 key 有序遍历」以及「按区间查找」这类需求。于是他打算改用一种经典的、支持有序键值存储的数据结构——**跳表**（Skip List）来重新实现存储模块。

跳表本质上是在有序单链表之上建立多级索引：
- 第 $0$ 层是一条包含所有元素的有序链表；
- 第 $i$ 层（$i \ge 1$）是第 $i - 1$ 层的一个稀疏子集，每个元素以一定概率「晋升」到更高层；
- 每个节点被分配一个层数 `level`，表示它同时出现在第 $0, 1, \dots, \text{level} - 1$ 层。

下图是一个包含 key 为 $3,7,9,12,15,20$ 的跳表示例（箭头表示 `forward` 指针）：

```
Level 3:  head --------------------------------------------> [15] ---------> nullptr
Level 2:  head ----------------> [7] ----------------------> [15] ---------> nullptr
Level 1:  head ----> [3] -----> [7] -----------> [12] -----> [15] ---> [20] -> nullptr
Level 0:  head ----> [3] -----> [7] --> [9] ---> [12] -----> [15] ---> [20] -> nullptr
```

在跳表中进行一次查找时，从最高层的 `head` 出发，沿当前层的 `forward` 指针向右走，直到再走一步就会超过（或不小于）目标 key，然后下降一层继续；期望时间复杂度为 $O(\log n)$。插入与删除同样可以先记录每层的「前驱」再在相应层上修改指针，期望时间复杂度也都是 $O(\log n)$。

为了验证这个设计，他希望用 C++ 实现一个模板类 `SkipList`，其中：
- 键 `key` 是 `int` 类型，跳表内所有元素按 `key` **严格递增**排列（不允许重复 key）；
- 值 `value` 是模板类型 `T`（在单个跳表中所有值的类型相同）。

我们用结构体 `Node` 来表示跳表中的单个节点，其有以下几个成员：
- `int key`：该节点的键；
- `T value`：该节点存储的值；
- `int level`：该节点的层数，取值范围为 $[1, \text{kMaxLevel}]$，表示节点出现在第 $0$ 到 $\text{level} - 1$ 层；
- `Node** forward`：长度为 `level` 的指针数组，`forward[i]` 指向该节点在第 $i$ 层的**下一个节点**，若已是该层末尾则为 `nullptr`。

注：你可以为 `Node` 结构体合理增设一些成员变量（如后退指针等），**但是不能修改已有的成员变量**。

我们用类 `SkipList` 来表示整个跳表，其拥有以下类成员：
- `Node* head`：头哨兵节点，其 `level` 恒为 `kMaxLevel`，`forward` 数组长度恒为 `kMaxLevel`；
	- `head` 不存储有效键值对，其 `key` 与 `value` 不具有实际含义，不参与 `print()` 输出，也不计入 `size()`；
	- 跳表为空时，所有层的 `head->forward[i]` 均为 `nullptr`。
- `int current_level`：跳表当前实际用到的层数（1-based），取值范围为 $[1, \text{kMaxLevel}]$；
	- 空表时 `current_level = 1`，表示只使用第 $0$ 层；
	- 插入新节点后，若新节点层数大于 `current_level`，则需将 `current_level` 更新为新节点层数；
	- 删除节点后，若最高若干层除 `head` 外已无任何节点，则应相应降低 `current_level`（但不低于 $1$），使其始终等于当前真正存在节点的最高层数。
- `int count`：跳表中有效键值对的个数。
- 类内还定义了常量 `static constexpr int kMaxLevel = 16`，表示跳表允许的最大层数。

注：你不能为 `SkipList` 增设任何成员变量，也不能更改已有变量的 `public/private` 属性。违者的提交会被助教手动 void。

在本题中，你们需要实现这个跳表的模板类（以下简称“跳表类”）`SkipList`，里面有如下函数：

### 节点类相关函数
你需要实现该部分的**所有**函数。
- `Node(int key, T value, int level)`：节点类的构造函数，负责初始化 `key`、`value`、`level`，并为 `forward` 分配长度为 `level` 的指针数组，将每个 `forward[i]` 初始化为 `nullptr`。
- `~Node()`：析构函数，用于释放构造函数中为 `forward` 分配的内存空间。

### 辅助函数
你**无需实现**下面这个辅助函数，只需要理解并调用它即可。
- `int RandomLevel()`：以固定种子的线性同余发生器生成新节点的层数，返回值为 $[1, \text{kMaxLevel}]$ 内的整数；每调用一次，以 $\frac{1}{2}$ 的概率将层数加一，直到达到 `kMaxLevel`。使用固定种子是为了保证评测时随机序列可复现。

**重要**：实现 `insert()` 时，每插入一个**新的** key 必须且只能调用 `RandomLevel()` **恰好一次**（key 已存在、只更新 value 的情况下不得调用）。请不要修改 `RandomLevel()` 的实现，否则与层数相关的测试点将无法通过。

### 跳表类相关函数
你需要实现该部分的**所有**函数。
- `SkipList()`：跳表类的构造函数，构造空的跳表。
	- 使用 `new Node(0, T(), kMaxLevel)` 创建 `head`；
	- 初始化 `current_level = 1`，`count = 0`。
- `~SkipList()`：跳表类的析构函数，用于释放包括 `head` 在内的所有节点占用的内存空间。
- `int size() const`：返回跳表中的有效键值对个数 `count`。
- `bool empty() const`：当 `count == 0` 时返回 `true`，否则返回 `false`。
- `int level() const`：返回 `current_level`，即跳表当前实际用到的层数。
- `void insert(int key, T value)`：插入或修改键值对。
	- 若 `key` 已存在，则将该节点的 `value` 更新为给定的 `value`，不新增节点、不调用 `RandomLevel()`、`count` 不变；
	- 若 `key` 不存在，则调用一次 `RandomLevel()` 得到新节点层数 `lvl`，按跳表规则把新节点插入到第 $0$ 到 $\text{lvl} - 1$ 层，并令 `count` 加一；若 `lvl > current_level`，还需令 `current_level = lvl`。
	- 插入完成后，第 $0$ 层按 `key` 严格递增。
- `T get(int key) const`：查找 `key` 对应的值。若存在，返回其 `value`；否则返回 `T()`。
- `bool contains(int key) const`：判断跳表中是否存在 `key`，存在返回 `true`，否则返回 `false`。
- `bool erase(int key)`：删除 `key` 对应的节点。
	- 若 `key` 不存在，返回 `false`；
	- 若 `key` 存在，删除该节点并释放其内存，同时维护各层指针与 `current_level`、`count`，返回 `true`。
- `void print() const`：按第 $0$ 层从左到右的顺序，依次输出每个有效节点，每个节点输出一行。单行输出格式如下。
```
[Node] key = {key}, value = {value}, level = {level}
示例：
[Node] key = 15, value = 42, level = 3
```
行与行之间以及最后一行的结尾都需要输出换行符；当跳表为空时不输出任何内容。

### 实现思路

下面给出一种经典且可行的实现方式，评测只会对功能的正确性、输出与时间/内存性能进行测试，不会检查你的具体实现。

查找某个 `key` 时，可以从 `head` 的最高层 `current_level - 1` 出发，在每一层 $i$ 上不断向右走，只要 `forward[i]` 不为空且其后继的 `key < 目标 key` 就前进；随后下降一层。循环结束后，第 $0$ 层的后继即为目标位置：若它非空且 `key` 相等，则查找成功，否则失败。

记录每一层最后停留的节点 `update[i]`（即目标位置在第 $i$ 层的前驱），就可以直接支持插入与删除：
- **插入**：设新节点层数为 `lvl`。对于 $0 \le i < \text{lvl}$，令 `newnode->forward[i] = update[i]->forward[i]`，再令 `update[i]->forward[i] = newnode`。当 `lvl > current_level` 时，对于 $\text{current\_level} \le i < \text{lvl}$，有 `update[i] = head`。
- **删除**：对 $0 \le i < \text{current\_level}$，若 `update[i]->forward[i]` 指向待删节点，则令其跳过该节点；最后 `delete` 该节点，并从最高层向下检查 `head->forward[i] == nullptr` 以缩减 `current_level`。

### 代码模板
```c++
#ifndef SKIPLIST_H
#define SKIPLIST_H
#include <iostream>
#include <cstddef>

template <typename T>
class SkipList {
public:
    static constexpr int kMaxLevel = 16;

    struct Node {
        // 你可以为 Node 结构体添加更多的成员变量，但是不能修改已有的成员变量
        int key = 0;
        T value = T();
        int level = 1;
        Node** forward = nullptr;

        Node(int key, T value, int level) {} // TODO : Constructor

        ~Node() {} // TODO : Destructor
    };

private:
    // 你不能添加更多的成员变量
    Node* head = nullptr;
    int current_level = 1;
    int count = 0;

    /* 这是生成新节点层数的辅助函数，返回 [1, kMaxLevel] 内的整数。
     * 你无需关注这个函数的实现细节，也不应修改它，
     * 只需要在 insert() 插入新节点时恰好调用一次即可。
     */
    static int RandomLevel() {
        static unsigned int seed = 20261220u;
        int lvl = 1;
        while (lvl < kMaxLevel) {
            seed = seed * 1664525u + 1013904223u;
            if ((seed >> 16) & 1u) {
                break;
            }
            ++lvl;
        }
        return lvl;
    }

public:

    /* TODO : Constructor
     * 构造一个空的跳表。
     * head 是哨兵节点，使用 new Node(0, T(), kMaxLevel) 创建；
     * current_level 初始化为 1，count 初始化为 0。
     */
    SkipList() {}

    /* TODO : Destructor
     * 在这里实现你的析构函数，释放所有节点（包括 head）的内存。
     */
    ~SkipList() {}

    /* TODO : Size Method
     * 返回跳表中有效键值对的个数。
     */
    int size() const {}

    /* TODO : Empty Method
     * 判断跳表是否为空。
     */
    bool empty() const {}

    /* TODO : Level Method
     * 返回跳表当前实际用到的层数（至少为 1）。
     */
    int level() const {}

    /* TODO : Insert key-value pair
     * 函数功能：插入键值对，其中 key 代表键，value 代表值。
     * 若 key 已存在，则更新其 value，不调用 RandomLevel()；
     * 若 key 不存在，则恰好调用一次 RandomLevel() 确定新节点层数并插入。
     */
    void insert(int key, T value) {}

    /* TODO : Get value by key
     * 函数功能：查询 key 对应的 value；若不存在，返回 T()。
     */
    T get(int key) const {}

    /* TODO : Contains key
     * 函数功能：判断跳表中是否存在 key。
     */
    bool contains(int key) const {}

    /* TODO : Erase key
     * 函数功能：删除 key 对应的节点，成功返回 true，不存在返回 false。
     */
    bool erase(int key) {}

    /* TODO : Print SkipList
     * 按第 0 层从左到右的顺序逐行输出每个有效节点，空表不输出任何内容。
     * 单行输出格式：[Node] key = {key}, value = {value}, level = {level}
     * 单行输出示例：[Node] key = 15, value = 42, level = 3
     * 行与行之间以及最后一行的结尾都需要输出换行符
     */
    void print() const {}
};
#endif //SKIPLIST_H
```

注：评测使用的模板类型 `T` 均支持默认构造、拷贝赋值以及 `operator<<` 输出（例如 `int`、`std::string`）。

## 输入格式

无

## 输出格式

见题面或者下发文件

## 数据范围

| 测试点编号  | 测试内容  |  直接依赖的测试点编号  | 元素数 n | 操作总次数 m | 内存检查 | 分值 |
| :------------: | :------------: | :------------: | :------------: | :-----------: | :----------: | :------------: |
| $1$  | 节点构造函数  | $0$ | - | - | 无 | $10$ |
| $2$  | 跳表构造函数，size()、empty()、level()、print()  | $1$ | $\le 20$  | - | 无  | $10$ |
| $3$  | 析构函数 | $2$ | $\le 20$  | - | 有 | $5$ |
| $4$  | insert()  | $2$ |  $\le 50$ | $\le 100$  | 无 | $15$ |
| $5$  | insert()  | $4$ | $\le 50$ | $\le 100$ | 有 | $5$ |
| $6$  | get()、contains()  | $4$ | $\le 50$ | $\le 500$ | 无 | $10$ |
| $7$  | erase()  | $6$ | $\le 50$ | $\le 500$ | 无 | $15$ |
| $8$  | erase()  | $7$ | $\le 50$ | $\le 500$ | 有 | $5$ |
| $9$  | 综合测试 | $8$ | $\le 1000$ | $\le 4000$ | 无 | $10$ |
| $10$ | 性能测试 | $8$ | $\le 2\times10^5$  | $\le 2 \times 10^5$  | 无 | $15$ |

表中 $m$ 为单个测试点中 `insert()`、`erase()`、`get()`、`contains()` 的调用次数之和；$n$ 为测试过程中跳表内元素数量的最大值。内存检查会检测内存泄漏与非法访问（如越界、重复释放）。

**友情提醒**：除性能测试外的所有数据点都不需要刻意优化常数，但性能测试要求单次操作的期望复杂度为 $O(\log n)$；若退化为单链表遍历，将无法通过测试点 $10$。
