#ifndef MEMO_HPP
#define MEMO_HPP

#include <iostream>

#include "event.h"

inline std::string CustomNotifyLateEvent::GetNotification(int n) const {
  // TODO(student): Implement this function
  // Implementation detail of this function is in event.h
  std::string ans;
  ans = NotifyLateEvent::GetNotification(n);
  ans += generator_(n);
  return ans;
}

class Node {
public:
  const Event* cur_e;
  Node* next;

  Node(const Event* e) {
    cur_e = e;
    next = nullptr;
  }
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
};
class Memo {
public:
  // 显示删除默认构造函数
  Memo() = delete;

  // 构造函数，参数duration表示需要模拟第1~duration小时的备忘录
  Memo(int duration) : duration(duration) {
    // TODO(student): Implement this function
    heads = new Node*[duration + 1];
    tails = new Node*[duration + 1];
    // 预处理
    for (int i = 0; i <= duration; i++) {
      heads[i] = tails[i] = nullptr;
    }
  }

  // 析构函数，需保证没有内存泄漏
  ~Memo() {
    // TODO(student): Implement this function
    for (int i = 0; i <= duration; i++) {
      if (heads[i] == nullptr) continue;
      Node* cur = heads[i];
      while (cur != nullptr) {
        Node* nxt = cur->next;
        delete cur;
        cur = nxt;
      }
    }
    if (heads) delete[] heads;
    if (tails) delete[] tails;
  }

  // 向备忘录中加入一项事件。传入一个Event指针，需根据实际派生类类型进行具体操作
  void AddEvent(const Event* event) {
    // TODO(student): Implement this function
    int ins_time;
    if (dynamic_cast<const NotifyBeforeEvent*>(event)) {
      const NotifyBeforeEvent* changed = dynamic_cast<const NotifyBeforeEvent*>(event);
      ins_time = changed->GetNotifyTime();
    }
    else {
      ins_time = event->GetDeadline();
    }
    if (ins_time > duration) return;
    Node* cur = new Node(event);
    insert_(heads[ins_time], tails[ins_time], cur);
  }

  // 模拟时间流逝，进行下一个小时的事件提醒
  void Tick() {
    curt++;
    if (curt > duration) return;

    Node* head = heads[curt];
    if (head == nullptr) return;

    Node* cur = head;
    Node* nxt = cur->next;

    heads[curt] = nullptr;
    tails[curt] = nullptr;
    while (cur != nullptr) {
      nxt = cur->next;
      if (cur->cur_e->IsComplete()) {
        delete cur;
      }
      else {
        if (dynamic_cast<const NormalEvent*>(cur->cur_e)) {
          std::cout << cur->cur_e->GetNotification(0) << '\n';
          delete cur;
        }
        else if (dynamic_cast<const NotifyBeforeEvent*>(cur->cur_e)) {
          const NotifyBeforeEvent* changed = dynamic_cast<const NotifyBeforeEvent*>(cur->cur_e);
          if (curt == changed->GetNotifyTime()) {
            std::cout << changed->GetNotification(0) << '\n';
            int to_time = changed->GetDeadline();
            if (to_time <= duration)
              insert_(heads[to_time], tails[to_time], cur);
            else
              delete cur;
          }
          else {
            std::cout << cur->cur_e->GetNotification(1) << '\n';
            delete cur;
          }
        }
        else if (dynamic_cast<const NotifyLateEvent*>(cur->cur_e)) {
          const NotifyLateEvent* changed = dynamic_cast<const NotifyLateEvent*>(cur->cur_e);
          int times = (curt - changed->GetDeadline()) / changed->GetFrequency();
          std::cout << changed->GetNotification(times) << '\n';
          int to_time = curt + changed->GetFrequency();
          if (to_time <= duration)
            insert_(heads[to_time], tails[to_time], cur);
          else
            delete cur;
        }
      }
      cur = nxt;
    }
  }

private:
  // TODO(student): Add your variables/functions here
  int curt = 0;
  int duration;
  Node** heads = nullptr;
  // 遍历会导致tle
  Node** tails = nullptr;
};
#endif