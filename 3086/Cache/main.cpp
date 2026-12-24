#include "src.hpp"
#include <cstddef>
#include <iostream>
#include <map>
#include <string>
#include <vector>

// Simple memory model with read/write counters.
class MockMemory : public MemoryInterface {
public:
  int Read(uint32_t addr) override {
    ++reads_;
    return data_[addr];
  }

  void Write(uint32_t addr, int data) override {
    ++writes_;
    data_[addr] = data;
  }

  void Seed(uint32_t addr, int data) { data_[addr] = data; }

  void ResetCounts() {
    reads_ = 0;
    writes_ = 0;
  }

  int Reads() const { return reads_; }
  int Writes() const { return writes_; }

  int Peek(uint32_t addr) const {
    std::map<uint32_t, int>::const_iterator it = data_.find(addr);
    return it == data_.end() ? 0 : it->second;
  }

private:
  std::map<uint32_t, int> data_;
  int reads_ = 0;
  int writes_ = 0;
};

char StateChar(State s) {
  switch (s) {
  case State::INVALID:
    return 'I';
  case State::SHARED:
    return 'S';
  case State::EXCLUSIVE:
    return 'E';
  case State::MODIFIED:
    return 'M';
  }
  return '?';
}

std::string States(const std::vector<CacheController *> &cs, uint32_t addr) {
  std::string res;
  for (size_t i = 0; i < cs.size(); ++i) {
    res.push_back(StateChar(cs[i]->GetState(addr)));
  }
  return res;
}

int g_passed = 0;
int g_total = 0;

void Expect(bool cond, const std::string &label) {
  ++g_total;
  if (cond) {
    ++g_passed;
    std::cout << "[OK]   " << label << "\n";
  } else {
    std::cout << "[FAIL] " << label << "\n";
  }
}

void DemoReadOnly() {
  std::cout << "[Read Path] Direct-mapped loads (cold/hit/evict)\n";
  MockMemory mem;
  Bus bus(&mem);
  CacheController c0(0, &bus, 8, 1);
  bus.Register(&c0);

  // Two addresses in different sets and two conflicting in set 0.
  uint32_t a = 0 * BLOCK_SIZE; // set 0, tag 0
  uint32_t b = 1 * BLOCK_SIZE; // set 1, tag 0
  uint32_t c = 8 * BLOCK_SIZE; // set 0, tag 1 (conflicts with a)
  mem.Seed(a, 100);
  mem.Seed(b, 200);
  mem.Seed(c, 300);

  mem.ResetCounts();
  int va1 = c0.PrRd(a); // cold miss
  std::cout << "Read A miss -> " << va1 << " memR/W " << mem.Reads() << "/"
            << mem.Writes() << "\n";
  Expect(va1 == 100 && mem.Reads() == 1 && mem.Writes() == 0,
         "Cold miss reads from memory once");

  mem.ResetCounts();
  int va2 = c0.PrRd(a); // hit
  std::cout << "Read A hit  -> " << va2 << " memR/W " << mem.Reads() << "/"
            << mem.Writes() << "\n";
  Expect(va2 == 100 && mem.Reads() == 0, "Hit incurs no memory traffic");

  mem.ResetCounts();
  int vb = c0.PrRd(b); // different set
  std::cout << "Read B miss -> " << vb << " memR/W " << mem.Reads() << "/"
            << mem.Writes() << "\n";
  Expect(vb == 200 && mem.Reads() == 1, "Different set loads independently");

  mem.ResetCounts();
  int vc = c0.PrRd(c); // conflicts with A, should evict A
  std::cout << "Read C miss/evict A -> " << vc << " memR/W " << mem.Reads()
            << "/" << mem.Writes() << "\n";
  Expect(vc == 300 && mem.Reads() == 1, "Conflict miss loads new tag");

  mem.ResetCounts();
  int va3 = c0.PrRd(a); // A should miss again
  std::cout << "Read A after eviction -> " << va3 << " memR/W " << mem.Reads()
            << "/" << mem.Writes() << "\n";
  Expect(va3 == 100 && mem.Reads() == 1,
         "Re-reading evicted line should miss and reload\n");
}

void DemoWriteLRU() {
  std::cout << "[Write/LRU] Single cache: E->M, dirty eviction, per-set LRU\n";
  MockMemory mem;
  Bus bus(&mem);
  CacheController c0(0, &bus, 2, 2); // 2 sets, 2 ways
  bus.Register(&c0);

  uint32_t s0a = 0 * BLOCK_SIZE; // set 0 tag 0
  uint32_t s0b = 2 * BLOCK_SIZE; // set 0 tag 1
  uint32_t s0c = 4 * BLOCK_SIZE; // set 0 tag 2 (evicts)
  uint32_t s1d = 1 * BLOCK_SIZE; // set 1 tag 0

  mem.Seed(s0a, 10);
  mem.Seed(s0b, 20);
  mem.Seed(s0c, 30);
  mem.Seed(s1d, 40);

  // Read A -> E, then write to M silently.
  mem.ResetCounts();
  c0.PrRd(s0a);
  std::cout << "A read (miss->E) memR/W " << mem.Reads() << "/" << mem.Writes()
            << " state " << StateChar(c0.GetState(s0a)) << "\n";
  Expect(mem.Reads() == 1 && mem.Writes() == 0 &&
             c0.GetState(s0a) == State::EXCLUSIVE,
         "Read miss enters E with one memory read");
  mem.ResetCounts();
  c0.PrWr(s0a, 101);
  std::cout << "A write (E->M silent) memR/W " << mem.Reads() << "/"
            << mem.Writes() << " state " << StateChar(c0.GetState(s0a)) << "\n";
  Expect(mem.Reads() == 0 && mem.Writes() == 0 &&
             c0.GetState(s0a) == State::MODIFIED,
         "Write hit on E upgrades to M without traffic");

  // Write B -> M, then access A to make B LRU, then bring C to evict B.
  mem.ResetCounts();
  c0.PrWr(s0b, 202);
  std::cout << "B write (miss->M) memR/W " << mem.Reads() << "/" << mem.Writes()
            << "\n";
  Expect(mem.Reads() == 1 && mem.Writes() == 0,
         "Write miss allocates with one memory read");

  c0.PrRd(s0a); // refresh A so B becomes LRU
  mem.ResetCounts();
  c0.PrWr(s0c, 303); // should evict dirty B and write back
  std::cout << "C write (evicts B) memR/W " << mem.Reads() << "/"
            << mem.Writes() << " mem[B]=" << mem.Peek(s0b) << "\n";
  Expect(mem.Reads() == 1 && mem.Writes() == 1 && mem.Peek(s0b) == 202,
         "Dirty victim is written back; new line read");

  // Cross-set isolation: D should still miss->E, no side effects.
  mem.ResetCounts();
  c0.PrRd(s1d);
  std::cout << "D read other set memR/W " << mem.Reads() << "/" << mem.Writes()
            << " state " << StateChar(c0.GetState(s1d)) << "\n";
  Expect(mem.Reads() == 1 && mem.Writes() == 0 &&
             c0.GetState(s1d) == State::EXCLUSIVE,
         "Other set unaffected and loads normally\n");
}

void DemoCoherence() {
  std::cout
      << "[Coherence] Two caches: sharing, invalidation, flush ordering\n";
  MockMemory mem;
  Bus bus(&mem);
  CacheController c0(0, &bus, 4, 1);
  CacheController c1(1, &bus, 4, 1);
  bus.Register(&c0);
  bus.Register(&c1);

  uint32_t a = 0 * BLOCK_SIZE; // shared target
  uint32_t b = 4 * BLOCK_SIZE; // conflict for eviction test
  mem.Seed(a, 1);
  mem.Seed(b, 999);

  // c0 read -> E
  mem.ResetCounts();
  c0.PrRd(a);
  std::cout << "Step1 c0 read A -> " << States({&c0, &c1}, a) << " memR/W "
            << mem.Reads() << "/" << mem.Writes() << "\n";
  Expect(States({&c0, &c1}, a) == "EI" && mem.Reads() == 1 && mem.Writes() == 0,
         "First reader gets E when unshared");

  // c1 read -> S/S
  mem.ResetCounts();
  int val = c1.PrRd(a);
  std::cout << "Step2 c1 read A (val=" << val << ") -> "
            << States({&c0, &c1}, a) << " memR/W " << mem.Reads() << "/"
            << mem.Writes() << "\n";
  Expect(val == 1 && States({&c0, &c1}, a) == "SS" && mem.Reads() == 1,
         "Second reader forces sharing");

  // c0 write -> invalidate c1, c0 M
  mem.ResetCounts();
  c0.PrWr(a, 42);
  std::cout << "Step3 c0 write A -> " << States({&c0, &c1}, a) << " memR/W "
            << mem.Reads() << "/" << mem.Writes() << "\n";
  Expect(States({&c0, &c1}, a) == "MI" && mem.Reads() == 0 && mem.Writes() == 0,
         "Write on S issues invalidation, no memory traffic");

  // c1 read should force c0 flush then both S with fresh data
  mem.ResetCounts();
  int val2 = c1.PrRd(a);
  std::cout << "Step4 c1 read A after c0 write (val=" << val2 << ") -> "
            << States({&c0, &c1}, a) << " memR/W " << mem.Reads() << "/"
            << mem.Writes() << " mem[A]=" << mem.Peek(a) << "\n";
  Expect(val2 == 42 && States({&c0, &c1}, a) == "SS" && mem.Reads() >= 1 &&
             mem.Writes() == 1 && mem.Peek(a) == 42,
         "Dirty owner flushes before remote read");

  // c1 write to A should invalidate c0 and take M
  mem.ResetCounts();
  c1.PrWr(a, 77);
  std::cout << "Step5 c1 write A -> " << States({&c0, &c1}, a) << " memR/W "
            << mem.Reads() << "/" << mem.Writes() << " mem[A]=" << mem.Peek(a)
            << "\n";
  Expect(States({&c0, &c1}, a) == "IM" && mem.Reads() == 0 &&
             mem.Writes() == 0 && mem.Peek(a) == 42,
         "Write hit on S invalidates sharers without extra memory traffic");

  // Evict dirty in c1 by reading conflicting B
  mem.ResetCounts();
  c1.PrRd(b);
  std::cout << "Step6 c1 read B (evicts A) -> " << States({&c0, &c1}, a)
            << " memR/W " << mem.Reads() << "/" << mem.Writes()
            << " mem[A]=" << mem.Peek(a) << "\n";
  Expect(mem.Reads() == 1 && mem.Writes() == 1 && mem.Peek(a) == 77,
         "Dirty eviction writes back before replacement\n");
}

int main() {
  // 1 cache, n sets, 1 way, readonly, no state-test
  DemoReadOnly();
  // 1 cache, 1 set, n ways
  DemoWriteLRU();
  // n caches, n sets, 1 way
  DemoCoherence();
  std::cout << "Summary: " << g_passed << "/" << g_total << " checks passed\n";
}
