#ifndef CACHE_MESI_HPP
#define CACHE_MESI_HPP

#include <cstdint>
#include <vector>

const uint32_t BLOCK_SIZE = 64;

enum class State { INVALID, SHARED, EXCLUSIVE, MODIFIED };

struct CacheLine {
  State state = State::INVALID;
  uint32_t tag = 0;
  int data = 0;
  uint64_t last_access_time = 0;  // LRU timestamp
};

struct CacheSet {
  std::vector<CacheLine> lines;
};

class MemoryInterface {
public:
  virtual ~MemoryInterface() = default;
  virtual int Read(uint32_t addr) = 0;
  virtual void Write(uint32_t addr, int data) = 0;
};

class CacheController;

class Bus {
private:
  std::vector<CacheController*> controllers_;
  MemoryInterface* memory_;

public:
  explicit Bus(MemoryInterface* mem) : memory_(mem) {
  }

  void Register(CacheController* c) {
    controllers_.push_back(c);
  }

  int ReadMem(uint32_t addr) {
    return memory_->Read(addr);
  }
  void WriteMem(uint32_t addr, int data) {
    memory_->Write(addr, data);
  }

  bool BroadcastBusRd(int initiator_id, uint32_t addr);

  void BroadcastBusRdX(int initiator_id, uint32_t addr);
};

class CacheController {
private:
  int id_;
  Bus* bus_;
  int num_sets_;
  int associativity_;

  std::vector<CacheSet> sets_;
  uint64_t current_time_ = 0;  // LRU clock

  int get_line_idx(uint32_t addr) {
    uint32_t block_num = addr / BLOCK_SIZE;
    uint32_t set_idx = block_num % num_sets_;
    uint32_t tagis = block_num / num_sets_;
    for (int i = 0; i < sets_[set_idx].lines.size(); i++) {
      if (sets_[set_idx].lines[i].tag == tagis) {
        return i;
      }
    }
    return -1;  // not exist
  }

public:
  CacheController(int id, Bus* bus, int num_sets, int associativity);

  int GetId() const {
    return id_;
  }

  int PrRd(uint32_t addr);

  void PrWr(uint32_t addr, int val);

  bool OnBusRd(uint32_t addr);

  void OnBusRdX(uint32_t addr);

  State GetState(uint32_t addr);

private:
  int AllocateLine(int set_idx, uint32_t tag);
};

/**
 * Broadcast a BusRd to all controllers except the initiator.
 * @param initiator_id id of the requesting controller.
 * @param addr physical address.
 * @return is_shared flag.
 */
inline bool Bus::BroadcastBusRd(int initiator_id, uint32_t addr) {
  // TODO
  for (auto x : controllers_) {
    if (x->GetId() == initiator_id) continue;
    if (x->OnBusRd(addr)) return true;
  }
  return false;
}

/**
 * Broadcast a BusRdX to invalidate others.
 * @param initiator_id id of the requesting controller.
 * @param addr physical address.
 */
inline void Bus::BroadcastBusRdX(int initiator_id, uint32_t addr) {
  // TODO
  for (auto x : controllers_) {
    if (x->GetId() == initiator_id) continue;
    x->OnBusRdX(addr);
  }
}

// CacheController constructor: initialize sets/lines.
inline CacheController::CacheController(int id, Bus* bus, int num_sets, int associativity)
    : id_(id), bus_(bus), num_sets_(num_sets), associativity_(associativity) {
  sets_.resize(num_sets);
  for (std::vector<CacheSet>::iterator it = sets_.begin(); it != sets_.end(); ++it) {
    it->lines.resize(associativity);
  }
}

/**
 * Allocate a line in a set; evict LRU if needed and write back if MODIFIED.
 * @param set_idx set index.
 * @param tag tag to place.
 * @return line index within the set.
 */
inline int CacheController::AllocateLine(int set_idx, uint32_t tag) {
  // TODO
  int find_line = 0, min_time = sets_[set_idx].lines[0].last_access_time;
  for (int curline = 0; curline < sets_[set_idx].lines.size(); curline++) {
    if (sets_[set_idx].lines[curline].state == State::INVALID) {
      find_line = curline;
      break;
    }
    CacheLine curc = sets_[set_idx].lines[curline];
    if (curc.last_access_time < min_time) {
      min_time = curc.last_access_time;
      find_line = curline;
    }
  }
  if (sets_[set_idx].lines[find_line].state == State::MODIFIED) {
    int32_t its_add = (sets_[set_idx].lines[find_line].tag * num_sets_ + set_idx) * BLOCK_SIZE;
    bus_->WriteMem(its_add, sets_[set_idx].lines[find_line].data);
  }
  sets_[set_idx].lines[find_line].state = State::INVALID;
  sets_[set_idx].lines[find_line].tag = tag;
  sets_[set_idx].lines[find_line].last_access_time =
      sets_[set_idx].lines[find_line].last_access_time;
  return find_line;
}

/**
 * Processor read.
 * @param addr physical address.
 * @return data value.
 */
inline int CacheController::PrRd(uint32_t addr) {
  current_time_++;
  // TODO
  uint32_t block_num = addr / BLOCK_SIZE;
  uint32_t set_idx = block_num % num_sets_;
  uint32_t tagis = block_num / num_sets_;
  int line_idx = get_line_idx(addr);
  if (line_idx != -1 && sets_[set_idx].lines[line_idx].state != State::INVALID) {
    sets_[set_idx].lines[line_idx].last_access_time = current_time_;
    return sets_[set_idx].lines[line_idx].data;
  }
  else {
    int newline = AllocateLine(set_idx, tagis);
    bool flag = bus_->BroadcastBusRd(GetId(), addr);
    int ans;
    ans = sets_[set_idx].lines[newline].data = bus_->ReadMem(addr);
    if (flag)
      sets_[set_idx].lines[newline].state = State::SHARED;
    else
      sets_[set_idx].lines[newline].state = State::EXCLUSIVE;
    sets_[set_idx].lines[newline].tag = tagis;
    sets_[set_idx].lines[newline].last_access_time = current_time_;
    return ans;
  }
}

/**
 * Processor write.
 * @param addr physical address.
 * @param val value to write.
 */
inline void CacheController::PrWr(uint32_t addr, int val) {
  current_time_++;
  // TODO
  uint32_t block_num = addr / BLOCK_SIZE;
  uint32_t set_idx = block_num % num_sets_;
  uint32_t tagis = block_num / num_sets_;
  int line_idx = get_line_idx(addr);
  if (line_idx != -1 && sets_[set_idx].lines[line_idx].state != State::INVALID) {
    if (sets_[set_idx].lines[line_idx].state == State::SHARED) {
      bus_->BroadcastBusRdX(GetId(), addr);
    }
  }
  else {
    line_idx = AllocateLine(set_idx, tagis);
    bus_->BroadcastBusRdX(GetId(), addr);
    sets_[set_idx].lines[line_idx].data = bus_->ReadMem(addr);
  }
  sets_[set_idx].lines[line_idx].state = State::MODIFIED;
  sets_[set_idx].lines[line_idx].data = val;
  sets_[set_idx].lines[line_idx].last_access_time = current_time_;
}

/**
 * Handle BusRd from another controller.
 * @param addr physical address.
 * @return true if this cache supplies/has the block.
 */
inline bool CacheController::OnBusRd(uint32_t addr) {
  // TODO
  uint32_t block_num = addr / BLOCK_SIZE;
  uint32_t set_idx = block_num % num_sets_;
  uint32_t tagis = block_num / num_sets_;
  int line_idx = get_line_idx(addr);
  if (line_idx != -1) {
    CacheLine& curc = sets_[set_idx].lines[line_idx];
    if (curc.state == State::MODIFIED) {
      bus_->WriteMem(addr, curc.data);
    }
    if (curc.state == State::INVALID) return false;
    curc.state = State::SHARED;
    return true;
  }
  else {
    return false;
  }
}

/**
 * Handle BusRdX from another controller.
 * @param addr physical address.
 */
inline void CacheController::OnBusRdX(uint32_t addr) {
  // TODO
  uint32_t block_num = addr / BLOCK_SIZE;
  uint32_t set_idx = block_num % num_sets_;
  uint32_t tagis = block_num / num_sets_;
  int line_idx = get_line_idx(addr);
  if (line_idx != -1) {
    CacheLine& curc = sets_[set_idx].lines[line_idx];
    if (curc.state == State::MODIFIED) {
      bus_->WriteMem(addr, curc.data);
    }
    curc.state = State::INVALID;
  }
}

/**
 * Query state for the given address.
 * @param addr physical address.
 * @return cached state or INVALID if requested block is not in this cache.
 */
inline State CacheController::GetState(uint32_t addr) {
  // TODO
  uint32_t block_num = addr / BLOCK_SIZE;
  uint32_t set_idx = block_num % num_sets_;
  uint32_t tagis = block_num / num_sets_;
  int line_idx = get_line_idx(addr);
  if (line_idx != -1) {
    return sets_[set_idx].lines[line_idx].state;
  }
  return State::INVALID;
}

#endif
