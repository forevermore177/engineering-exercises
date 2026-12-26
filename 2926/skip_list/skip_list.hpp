#ifndef SKIPLIST_H
#define SKIPLIST_H
#include <cstddef>
#include <iostream>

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

    Node(int key, T value, int level) : key(key), value(value), level(level) {
      forward = new Node*[level];
      for (int i = 0; i < level; i++) {
        forward[i] = nullptr;
      }
    }  // TODO : Constructor

    ~Node() {
      delete[] forward;
    }  // TODO : Destructor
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
  SkipList() : current_level(1), count(0) {
    head = new Node(0, T(), kMaxLevel);
  }

  /* TODO : Destructor
   * 在这里实现你的析构函数，释放所有节点（包括 head）的内存。
   */
  ~SkipList() {
    Node* cur = head;
    while (cur != nullptr) {
      Node* nxt = cur->forward[0];
      delete cur;
      cur = nxt;
    }
  }

  /* TODO : Size Method
   * 返回跳表中有效键值对的个数。
   */
  int size() const {
    return count;
  }

  /* TODO : Empty Method
   * 判断跳表是否为空。
   */
  bool empty() const {
    return count == 0;
  }

  /* TODO : Level Method
   * 返回跳表当前实际用到的层数（至少为 1）。
   */
  int level() const {
    return current_level;
  }

  Node* find(int key) const {
    int cur_lev = current_level - 1;
    Node* cur = head;
    while (cur_lev >= 0) {
      Node* nxt = cur->forward[cur_lev];
      while (nxt != nullptr && nxt->key < key) {
        cur = nxt;
        nxt = cur->forward[cur_lev];
      }
      cur_lev--;
    }
    if (cur == nullptr) return nullptr;
    Node* ans = cur->forward[0];
    if (ans != nullptr && key == ans->key) {
      return ans;
    }
    return nullptr;
  }

  /* TODO : Insert key-value pair
   * 函数功能：插入键值对，其中 key 代表键，value 代表值。
   * 若 key 已存在，则更新其 value，不调用 RandomLevel()；
   * 若 key 不存在，则恰好调用一次 RandomLevel() 确定新节点层数并插入。
   */
  void insert(int key, T value) {
    Node* find_ans = find(key);
    if (find_ans == nullptr) {
      int lvl = RandomLevel();
      Node* newnode = new Node(key, value, lvl);
      int cur_lvl = current_level - 1;
      Node* cur = head;
      Node* update[kMaxLevel];
      while (cur_lvl >= 0) {
        Node* nxt = cur->forward[cur_lvl];
        while (nxt != nullptr && nxt->key < key) {
          cur = nxt;
          nxt = cur->forward[cur_lvl];
        }
        update[cur_lvl] = cur;
        cur_lvl--;
      }
      for (int i = current_level; i < lvl; i++) {
        update[i] = head;
      }
      for (int i = 0; i < lvl; i++) {
        newnode->forward[i] = update[i]->forward[i];
        update[i]->forward[i] = newnode;
      }

      count++;
      if (lvl > current_level) current_level = lvl;
    }
    else {
      find_ans->value = value;
    }
  }

  /* TODO : Get value by key
   * 函数功能：查询 key 对应的 value；若不存在，返回 T()。
   */
  T get(int key) const {
    Node* findis = find(key);
    if (findis != nullptr) {
      return findis->value;
    }
    return T();
  }

  /* TODO : Contains key
   * 函数功能：判断跳表中是否存在 key。
   */
  bool contains(int key) const {
    return find(key) != nullptr;
  }

  /* TODO : Erase key
   * 函数功能：删除 key 对应的节点，成功返回 true，不存在返回 false。
   */
  bool erase(int key) {
    Node* oldnode = find(key);
    if (oldnode == nullptr) {
      return false;
    }
    else {
      int cur_lvl = current_level - 1;
      Node* cur = head;
      Node* update[kMaxLevel];

      while (cur_lvl >= 0) {
        Node* nxt = cur->forward[cur_lvl];
        while (nxt != nullptr && nxt->key < key) {
          cur = nxt;
          nxt = cur->forward[cur_lvl];
        }
        update[cur_lvl] = cur;
        cur_lvl--;
      }
      for (int i = 0; i < current_level; i++) {
        if (update[i]->forward[i] == oldnode) {
          update[i]->forward[i] = oldnode->forward[i];
        }
      }
      delete oldnode;
      while (current_level > 1 && head->forward[current_level - 1] == nullptr) {
        current_level--;
      }
      if (current_level == 0) {
        current_level = 1;  // 要求至少为1
      }
      count--;
      return true;
    }
  }

  /* TODO : Print SkipList
   * 按第 0 层从左到右的顺序逐行输出每个有效节点，空表不输出任何内容。
   * 单行输出格式：[Node] key = {key}, value = {value}, level = {level}
   * 单行输出示例：[Node] key = 15, value = 42, level = 3
   * 行与行之间以及最后一行的结尾都需要输出换行符
   */
  void print() const {
    Node* cur = head->forward[0];
    while (cur != nullptr) {
      std::cout << "[Node] key = " << cur->key << ", value = " << cur->value
                << ", level = " << cur->level << '\n';
      cur = cur->forward[0];
    }
  }
};
#endif  // SKIPLIST_H