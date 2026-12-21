#include <cassert>
#include <vector>

#include "fstream.h"

// 磁盘事件类型：正常、故障、更换
enum class EventType {
  NORMAL,   // 正常：所有磁盘工作正常
  FAILED,   // 故障：指定磁盘发生故障（文件被删除）
  REPLACED  // 更换：指定磁盘被更换（文件被清空）
};

class RAID5Controller {
private:
  std::vector<sjtu::fstream*> drives_;  // 磁盘文件对应的 fstream 对象
  int blocks_per_drive_;                // 每个磁盘的块数
  int block_size_;                      // 每个块的大小
  int num_disks_;                       // 磁盘数
  // self define
  int fail_id = -1;  // 默认全部正常

  void simple_read(int colume_id, int group, char* result) {
    drives_[colume_id]->seekg(group * block_size_);
    drives_[colume_id]->read(result, block_size_);
  }
  void simple_write(int colume_id, int group, const char* data) {
    drives_[colume_id]->seekp(group * block_size_);
    drives_[colume_id]->write(data, block_size_);
  }
  void char_xor(char* l, const char* r) {
    for (int i = 0; i < block_size_; i++) {
      l[i] ^= r[i];
    }
  }
  int check_id_is(int group) {
    group %= num_disks_;
    return (num_disks_ - 1 - group) % num_disks_;
  }
  int column_id(int block_id) {
    int group = block_id / (num_disks_ - 1);
    int check_c = check_id_is(group);
    int temp_c = block_id % (num_disks_ - 1);
    if (temp_c < check_c) return temp_c;
    return temp_c + 1;
  }

public:
  RAID5Controller(std::vector<sjtu::fstream*> drives, int blocks_per_drive, int block_size = 4096)
      : blocks_per_drive_(blocks_per_drive), block_size_(block_size), num_disks_(drives.size()) {
    // 输入“磁盘”（文件）对应的 fstream* 对象。
    // drives.size() 即为磁盘个数
    // 文件已经存在且大小为 block_size * blocks_per_drive
    // 文件初始数据为全 0
    const std::vector<char> zeros(block_size_, 0);
    for (auto x : drives) {
      drives_.push_back(x);
    }
    for (int i = 0; i < num_disks_; i++) {
      assert(drives[i]->is_open());
      for (long pos = 0; pos < block_size_ * blocks_per_drive_; pos += block_size_) {
        drives_[i]->write(zeros.data(), block_size_);
      }
    }
  }

  /**
   * @brief 启动 RAID5 系统
   * @param event_type_ 磁盘事件类型
   * @param drive_id 发生事件的磁盘编号（如果是 NORMAL 则忽略）
   *
   * 如果是 FAILED，对应的磁盘文件会被删除。此时不可再对该文件进行读写。
   * 如果是 REPLACED，对应的磁盘文件会被清空（但文件依然存在）
   * 如果是 NORMAL，所有磁盘正常工作
   * 注：磁盘被替换之前不一定损坏。
   */
  void Start(EventType event_type_, int drive_id) {
    if (event_type_ == EventType::FAILED) {
      // to do
      fail_id = drive_id;
    }
    else if (event_type_ == EventType::REPLACED) {
      std::vector<char> tmp(block_size_);
      for (int g = 0; g < blocks_per_drive_; g++) {
        std::vector<char> zeros(block_size_, 0);
        for (int c = 0; c < num_disks_; c++) {
          if (c == drive_id) continue;
          simple_read(c, g, tmp.data());
          char_xor(zeros.data(), tmp.data());
        }
        long pos = block_size_ * g;
        drives_[drive_id]->seekp(pos);
        drives_[drive_id]->write(zeros.data(), block_size_);
      }
      fail_id = -1;
    }
  }

  void Shutdown() {
    // 关闭所有打开的文件，以防未定义行为发生。
    for (int i = 0; i < num_disks_; i++) {
      if (drives_[i] != nullptr) drives_[i]->close();
    }
  }

  void ReadBlock(int block_id, char* result) {
    // 读取第 block_id 个块的内容，写入 result 中
    // TODO
    int g = block_id / (num_disks_ - 1);
    int c = column_id(block_id);
    if (fail_id != c) {
      simple_read(c, g, result);
    }
    else {  // 由于至多一个坏，那么校验盘一定好
      int check_c = check_id_is(g);
      simple_read(check_c, g, result);
      for (int curc = 0; curc < num_disks_; curc++) {
        if (curc == c || curc == check_c) {
          continue;
        }
        std::vector<char> tmp(block_size_);
        simple_read(curc, g, tmp.data());
        char_xor(result, tmp.data());
      }
    }
  }

  void WriteBlock(int block_id, const char* data) {
    // 将 data 中的内容写入第 block_id 个块中
    // TODO
    int g = block_id / (num_disks_ - 1);
    int c = column_id(block_id);
    int check_c = check_id_is(g);
    if (fail_id != c && fail_id != check_c) {
      std::vector<char> old_data(block_size_);
      std::vector<char> old_check(block_size_);
      simple_read(c, g, old_data.data());
      simple_read(check_c, g, old_check.data());
      char_xor(old_check.data(), old_data.data());
      char_xor(old_check.data(), data);
      simple_write(c, g, data);
      simple_write(check_c, g, old_check.data());
    }
    else if (fail_id != c) {  // 校验盘损坏
      simple_write(c, g, data);
    }
    else {
      std::vector<char> new_check(block_size_);
      for (int i = 0; i < block_size_; i++) {
        new_check[i] = data[i];
      }
      for (int i = 0; i < num_disks_; i++) {
        if (i == c || i == check_c) continue;
        std::vector<char> cur(block_size_);
        simple_read(i, g, cur.data());
        char_xor(new_check.data(), cur.data());
      }
      simple_write(check_c, g, new_check.data());
    }
  }

  int Capacity() {
    // 返回磁盘阵列能写入的块的数量（你无需改动此函数）
    return (num_disks_ - 1) * blocks_per_drive_;
  }
};