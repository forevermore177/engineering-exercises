#pragma once

#include <vector>

#include "Task.hpp"
// 你不可以添加任何头文件

class TaskNode {
  friend class TimingWheel;
  friend class Timer;

public:
  // 你需要完成这个类，并且可以添加任意成员变量或者函数（STL容器除外）
  // 由于对任务顺序不做要求，且尾插慢，改为头插
  friend TaskNode* insert_(TaskNode*& head, TaskNode*& newTask) {
    newTask->next = head;
    head = newTask;
    return head;
  }

  friend TaskNode* delete_(TaskNode*& head, TaskNode*& oldtask) {
    if (oldtask == head) {
      TaskNode* nxt = head->next;
      delete head;
      head = nxt;
    }
    else {
      TaskNode* pre = head;
      TaskNode* cur = pre->next;
      while (cur != oldtask) {
        pre = cur;
        cur = cur->next;
      }
      pre->next = cur->next;
      delete cur;
    }
    return head;
  }
  friend void return_space(TaskNode*& head) {
    if (head == nullptr) return;
    TaskNode* cur = head;
    TaskNode* nxt = cur->next;
    while (nxt != nullptr) {
      delete cur;
      cur = nxt;
      nxt = nxt->next;
    }
    delete cur;
  }

private:
  Task* task;      // 需要触发的任务，你无需关心其内存管理
  TaskNode* next;  //, *prev; // 双向链表，你可以按你自己的想法修改
  int time;        // 任务距离触发的时间，可以参考示例中的伪代码
                   // 以秒为单位
};

class TimingWheel {
  friend class Timer;

public:
  // 你需要完成这个类，并且可以添加任意成员变量或者函数（STL容器除外）
  TimingWheel* high;  // 更高阶的时间轮
  TimingWheel* low;   // 更低阶的时间轮
  // 返回秒为单位下当前1的大小

  // 首次加入任务,并返回tasknode指针
  // 上传当前时间单位下的可能位置与秒单位下的实际发生时长
  TaskNode* add_task(TaskNode* task) {
    if (task->time / interval <= size) {
      int pos = (current_slot + task->time / interval) % size;
      task->next = nullptr;
      task->time %= interval;
      heads[pos] = insert_(heads[pos], task);
      return task;
    }
    else {
      task->time += current_slot * interval;
      if (high == nullptr) {
        return nullptr;
        delete task;
      }
      return high->add_task(task);
    }
  }
  // 执行任务，同时把下一次触发计入,同时更新当前时间所有需要执行的任务列表
  // 同时，由于前面改成了头插，故此时执行任务不会重复执行新加入的任务节点
  /*void execute_task(std::vector<Task*>& ans) {
    TaskNode* head = heads[current_slot];
    TaskNode* cur = head;

    while (cur != nullptr) {
      TaskNode* nxt = cur->next;
      // 立即执行
      if (heads[current_slot] == cur) {
        heads[current_slot] = cur->next;
      }
      else {
        heads[current_slot]->next = nxt;
      }
      if (cur->time == 0) {
        ans.push_back(cur->task);
        TimingWheel* pre = low;
        TimingWheel* find = this;
        while (pre != nullptr) {
          find = pre;
          pre = pre->low;
        }
        cur->time = cur->task->getPeriod();
        find->add_task(cur);
      }
      // 回退
      else {
        cur->time = cur->time % interval;
        low->add_task(cur);
      }
      cur = nxt;
    }
  }*/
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

  // 找到时间盘上的任务并删除，如果未找到返回false
  bool delete_task(TaskNode* task) {
    for (int i = 0; i < size; i++) {
      TaskNode* head = heads[i];
      TaskNode* cur = head;
      while (cur != nullptr) {
        if (cur == task) {
          heads[i] = delete_(head, cur);
          return true;
        }
        cur = cur->next;
      }
    }
    return false;
  }
  // 时间前进一个单位后,返回所有执行的任务
  std::vector<Task*> tick() {
    std::vector<Task*> ans;
    current_slot = (current_slot + 1) % size;
    // execute_task(ans);
    if (current_slot == 0 && high != nullptr) {
      std::vector<Task*> to_merge = high->tick();
      for (auto x : to_merge) {
        ans.push_back(x);
      }
    }
    execute_task(ans);
    return ans;
  }

  TimingWheel(size_t size, size_t interval) : size(size), interval(interval) {
    for (size_t i = 0; i < size; i++) {
      heads.push_back(nullptr);
    }
  }
  ~TimingWheel() {
    for (size_t i = 0; i < size; i++) {
      return_space(heads[i]);
    }
  }

private:
  const size_t size, interval;  // 时间轮的大小，以及每个槽位代表的时间间隔
  size_t current_slot = 0;      // 当前指向的槽位
  //======================================
  std::vector<TaskNode*> heads;  // 每个槽位的任务头
};

class Timer {
public:
  // 不需要考虑拷贝构造和赋值运算符
  Timer(const Timer&) = delete;
  Timer& operator=(const Timer&) = delete;
  Timer(Timer&&) = delete;
  Timer& operator=(Timer&&) = delete;

  // 你需要完成下面的函数
  // 你需要在里面添加秒，分，时三个时间轮
  // 你可以添加任意成员变量或者函数（STL容器除外）
  // TODO

  Timer() : second(60, 1), minute(60, 60), hour(24, 3600) {
    second.low = nullptr;
    second.high = &minute;
    minute.low = &second;
    minute.high = &hour;
    hour.low = &minute;
    hour.high = nullptr;
  }

  ~Timer() {
  }

  // 添加一个任务，并且返回指向该任务对应的 TaskNode 的指针。
  TaskNode* addTask(Task* task) {
    TaskNode* new_task = new TaskNode;
    new_task->next = nullptr;
    new_task->task = task;
    new_task->time = task->getFirstInterval();
    return second.add_task(new_task);
  }

  // 通过指向 TaskNode 的指针取消一个任务，将其从时间轮上移除。
  void cancelTask(TaskNode* p) {
    if (!second.delete_task(p)) {
      if (!minute.delete_task(p)) {
        hour.delete_task(p);
      }
    }
  }

  // 最低时间轮前进一格，返回在此时刻需要执行的任务列表，无需关心列表中的任务顺序。需要注意时间轮的进位。
  std::vector<Task*> tick() {
    return second.tick();
  }

private:
  TimingWheel second, minute, hour;
};
