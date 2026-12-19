#ifndef LINEARSCAN_HPP
#define LINEARSCAN_HPP

// don't include other headfiles
#include <set>
#include <string>
#include <vector>

class Location {
public:
  // return a string that represents the location
  virtual std::string show() const = 0;
  virtual int getId() const = 0;
};

class Register : public Location {
private:
  int reg;

public:
  Register(int regId) {
    reg = regId;
  }
  virtual std::string show() const {
    std::string ans = "reg" + std::to_string(reg);
    return ans;
  }
  virtual int getId() const {
    return reg;
  }
};

class StackSlot : public Location {
public:
  StackSlot() {
  }
  virtual std::string show() const {
    std::string ans = "stack";
    return ans;
  }
  virtual int getId() const {
    return -1;
  }
};

struct LiveInterval {
  int startpoint;
  int endpoint;
  Location *location = nullptr;
  // here const is important!
};
struct ActiveCmp {
  bool operator()(const LiveInterval *a, const LiveInterval *b) const {
    if (a->endpoint != b->endpoint) return a->endpoint < b->endpoint;
    return a < b;
  }
};
class LinearScanRegisterAllocator {
private:
  // add necessary member variables and functions here
  int regnum;
  std::vector<int> free_reg;
  // 必须设置为指针
  std::set<LiveInterval *, ActiveCmp> active;
  std::vector<LiveInterval> stack_;
  void expireOldIntervals(LiveInterval &i) {
    if (active.empty()) return;
    /*
    for (auto it = active.begin(); it != active.end(); it++) {
      if (it->endpoint >= i.startpoint) return;
      LiveInterval tmp = *it;
      active.erase(it);
      free_reg.push_back(tmp.location->getId());
    }
    */
    std::vector<LiveInterval *> to_delete;
    for (auto it = active.begin(); it != active.end(); it++) {
      if ((*it)->endpoint >= i.startpoint) break;
      LiveInterval *tmp = *it;
      to_delete.push_back(tmp);
      free_reg.push_back((*tmp).location->getId());
    }
    for (auto s : to_delete) {
      auto it = active.find(s);
      active.erase(it);
    }
  }
  void spillAtInterval(LiveInterval &i) {
    if (!active.empty()) {
      auto it = active.rbegin();
      if ((*it)->endpoint > i.endpoint) {
        i.location = (*it)->location;
        (*it)->location = new StackSlot;
        active.erase(*it);
        active.insert(&i);
        return;
      }
    }
    i.location = new StackSlot;
  }

public:
  LinearScanRegisterAllocator(int regNum) : regnum(regNum) {
    for (int i = regNum - 1; i >= 0; i--) {
      free_reg.push_back(i);
    }
  }
  void linearScanRegisterAllocate(std::vector<LiveInterval> &intervalList) {
    // 值遍历是拷贝！
    for (auto &i : intervalList) {
      expireOldIntervals(i);
      if (active.size() == regnum) {
        spillAtInterval(i);
      }
      else {
        i.location = new Register(free_reg[free_reg.size() - 1]);
        free_reg.pop_back();
        active.insert(&i);
      }
    }
  }
};

#endif
