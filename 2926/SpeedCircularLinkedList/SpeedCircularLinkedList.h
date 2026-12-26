#ifndef SPEEDCIRCULARLIST_H
#define SPEEDCIRCULARLIST_H
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <iostream>
#include <map>
#include <string>
#include <vector>

constexpr int s_prime = 31;

inline int log2(int x) {
  int ans = 0;
  while (x != 1) {
    x /= 2;
    ++ans;
  }
  return ans;
}

template <typename T, int b_prime>
class SpeedCircularLinkedList {
public:
  struct Node {
    // 你可以为 Node 结构体添加更多的成员变量，但是不能修改已有的成员变量
    std::map<std::string, T> kv_map;
    int bound = 0;
    Node* next = nullptr;
    Node** fast_search_list = nullptr;
    // 建立从head开始的绝对id，便于边界检查等等
    int id = -1;

    Node(int bound, int fast_search_list_size) : bound(bound) {
      if (fast_search_list_size != 0) {
        fast_search_list = new Node*[fast_search_list_size];
      }
    }  // TODO : Constructor

    ~Node() {
      delete[] fast_search_list;
    }  // TODO : Destructor
    // 建表
    void init_(int fast_search_list_size, int idis) {
      id = idis;
      Node* cur = next;
      fast_search_list[0] = cur;
      for (int i = 1; i < fast_search_list_size; i++) {
        // 当i大于0时，相比上一个位置又走过了 2^(i-1)个节点
        for (int step = 0; step < (1 << (i - 1)); step++) {
          cur = cur->next;
        }
        fast_search_list[i] = cur;
      }
    }
    // 插入一个键值对
    void insert_(std::string s, T v) {
      kv_map.insert({s, v});
    }
    // 查找一个键值对
    T find_(std::string s) {
      auto it = kv_map.find(s);
      if (it == kv_map.end()) return T();
      return it->second;
    }
  };

private:
  // 你不能添加更多的成员变量
  Node* head = nullptr;
  int fast_search_list_size = 0;
  int list_size = 0;

  /* 这是将字符串映射到整数的哈希函数，用于决定键值对的存储位置。
   * 你无需关注这个函数的实现细节，只需要在 put 和 get 函数调用它即可。
   */
  static int GetHashCode(std::string str) {
    long long ans = 0;
    for (auto& ch : str) {
      ans = (ans * s_prime + ch) % b_prime;
    }
    return static_cast<int>((ans + b_prime) % b_prime);
  }

  /* TODO : Build your fast search list.
   * 题面描述中给出了一种快速查找表的构建方式，你也可以按照自己的方式构造快速查找表。
   * 我们只会对快速查找的正确性和时间性能进行测试，不会测试你的具体实现。
   * 如果你暂时没有实现快速查找功能，请留空这个函数。
   */
  void BuildFastSearchList() {
    if (list_size == 0) return;

    Node* cur = head;
    for (int i = 0; i < list_size; ++i) {
      if (fast_search_list_size > 0) {
        cur->fast_search_list[0] = cur->next;
      }
      cur->id = i;
      cur = cur->next;
    }

    for (int level = 1; level < fast_search_list_size; ++level) {
      cur = head;
      for (int i = 0; i < list_size; ++i) {
        Node* mid = cur->fast_search_list[level - 1];
        cur->fast_search_list[level] = mid->fast_search_list[level - 1];
        cur = cur->next;
      }
    }
  }

public:
  /* TODO : Constructor
   * 在这里实现你的加速循环链表类的构造函数。
   * node_bounds 存储了加速循环链表各节点的存储上界。
   * 题目保证 node_bounds 非严格递增，允许重复，且最后一项等于 b_prime。
   * 构造函数的最后一行应当是 BuildFastSearchList()，如果没有实现可以将其注释掉。
   */
  explicit SpeedCircularLinkedList(std::vector<int> node_bounds) : list_size(node_bounds.size()) {
    fast_search_list_size = log2(list_size);
    if (list_size != 0) {
      head = new Node(node_bounds[0], fast_search_list_size);
      Node* pre = head;
      for (int i = 1; i < list_size; i++) {
        Node* cur = new Node(node_bounds[i], fast_search_list_size);
        pre->next = cur;
        pre = cur;
      }
      pre->next = head;
    }
    BuildFastSearchList();
  }

  /* TODO : Destructor
   * 在这里实现你的析构函数
   */
  ~SpeedCircularLinkedList() {
    Node* cur = head;
    for (int i = 0; i < list_size; i++) {
      assert(cur != nullptr);
      Node* nxt = cur->next;
      delete cur;
      cur = nxt;
    }
  }
  // 根据给定的code找到第一个满足bound 大于等于 code 的节点。如果不存在，返回nullptr
  // 函数递归调用时提供当前节点和结束条件，这里的end是不可取的节点
  Node* first_place(int code, int max_level) {
    if (head->bound >= code) return head;
    Node* cur = head;
    for (int i = max_level; i >= 0; i--) {
      while (true) {
        Node* nxt = cur->fast_search_list[i];
        if (nxt->id <= cur->id) break;
        if (nxt->bound >= code) break;
        cur = nxt;
      }
    }
    Node* ans = cur->next;
    if (ans->id == 0) return nullptr;
    return ans;
  }
  // 基础版本
  Node* naive_find(int code) {
    Node* cur = head;
    for (int i = 0; i < list_size; i++) {
      if (cur->bound >= code) {
        return cur;
      }
      cur = cur->next;
    }
    return nullptr;
  }

  /* TODO : Put key-value pair
   * 函数功能：插入一个键值对，其中 str 代表键，value 代表值
   * 在函数的开始，需要通过调用 GetHashCode() 来获取 str 映射到的整数 code
   * 根据 code 和各个节点 bound 的关系找到存储该键值对的节点
   */
  void put(std::string str, T value) {
    int code = GetHashCode(str);
    // 请不要修改上面这行代码

    Node* ptr = first_place(code, fast_search_list_size - 1);
    // Node* ptr = naive_find(code);
    assert(ptr != nullptr);
    ptr->insert_(str, value);
  }

  /* TODO : Get key-value pair
   * 函数功能：查询 str 对应的 value
   * 在函数的开始，需要通过调用 GetHashCode() 来获取 str 映射到的整数 code
   */
  T get(std::string str) {
    int code = GetHashCode(str);
    // 请不要修改上面这行代码

    Node* ptr = first_place(code, fast_search_list_size - 1);
    // Node* ptr = naive_find(code);
    if (ptr == nullptr) return T();  // 返回T类型默认构造函数产生的值
    return ptr->find_(str);
  }

  /* TODO : Print SpeedCircularList
   * 从 head 出发按链表顺序逐个输出节点，上界相同的节点也要分别输出。
   * 单行输出格式：[Node] Bound = {bound}, kv_map_size = {size}
   * 单行输出示例：[Node] Bound = 104, kv_map_size = 1
   * 行与行之间以及最后一行的结尾都需要输出换行符
   */
  void print() {
    Node* cur = head;
    for (int i = 0; i < list_size; i++) {
      std::cout << "[Node] Bound = " << cur->bound << ", kv_map_size = " << cur->kv_map.size()
                << '\n';
      cur = cur->next;
    }
  }

  /* TODO Size Method
   * 获取链表大小
   */
  int size() const {
    return list_size;
  }
};
#endif  // SPEEDCIRCULARLIST_H
