#include <iostream>   // 输入输出
#include <stdexcept>  // 异常处理
// 你不可以使用任何其他的头文件!

// 下发异常类。你不需要修改这个类。
struct divided_by_zero final : std::exception {
public:
  divided_by_zero() = default;
  ~divided_by_zero() = default;
  const char* what() const noexcept override {
    return "Divided by zero!";
  };
};

// 请保留所有的接口声明，即使你没有实现它们。
// 否则可能出现编译错误，无法通过部分测试点。
template <typename _Tp>
class valarray {
public:
  // 默认构造函数, 构造空数组
  valarray() : len(0), data(nullptr) {
  }

  // 构造函数, 构造大小为 n 的数组, 元素初始化为默认值
  valarray(int n) : len(n) {
    if (n == 0) {
      data = nullptr;
      return;
    }
    data = new _Tp[n];
    for (int i = 0; i < n; i++) {
      data[i] = _Tp();
    }
  }

  // 构造函数, 构造大小为 n 的数组, 元素初始化为 val
  valarray(_Tp val, int n) : len(n) {
    if (n == 0) {
      data = nullptr;
      return;
    }
    data = new _Tp[n];
    for (int i = 0; i < n; i++) {
      data[i] = val;
    }
  }

  // 拷贝构造函数
  valarray(const valarray& rhs) : len(rhs.len) {
    if (len == 0) {
      data = nullptr;
      return;
    }
    data = new _Tp[len];
    for (int i = 0; i < len; i++) {
      data[i] = rhs.data[i];
    }
  }

  // 拷贝赋值运算符
  valarray& operator=(const valarray& rhs) {
    if (this == &rhs) return *this;
    delete[] data;
    len = rhs.len;
    if (len == 0) {
      data = nullptr;
    }
    else {
      data = new _Tp[len];
      for (int i = 0; i < len; i++) {
        data[i] = rhs.data[i];
      }
    }
    return *this;
  }

  // 析构函数
  ~valarray() {
    delete[] data;
  }

  // 下标访问运算符 (非 const)
  _Tp& operator[](size_t index) {
    return data[index];
  }

  // 下标访问运算符 (const)
  const _Tp& operator[](size_t index) const {
    return data[index];
  }

  // 取负 (单目运算符)
  valarray operator-() const {
    valarray ans(*this);
    for (int i = 0; i < len; i++) {
      ans.data[i] = -ans.data[i];
    }
    return ans;
  }

  // 与同类型同大小 valarray 的运算
  valarray operator+(const valarray& rhs) const {
    valarray ans(*this);
    for (int i = 0; i < len; i++) {
      ans.data[i] += rhs.data[i];
    }
    return ans;
  }

  valarray operator-(const valarray& rhs) const {
    valarray ans(*this);
    for (int i = 0; i < len; i++) {
      ans.data[i] -= rhs.data[i];
    }
    return ans;
  }

  valarray operator*(const valarray& rhs) const {
    valarray ans(*this);
    for (int i = 0; i < len; i++) {
      ans.data[i] *= rhs.data[i];
    }
    return ans;
  }

  valarray operator/(const valarray& rhs) const {
    valarray ans(*this);
    for (int i = 0; i < len; i++) {
      if (rhs.data[i] == _Tp()) {
        throw divided_by_zero();
      }
      else
        ans.data[i] /= rhs.data[i];
    }
    return ans;
  }

  valarray& operator+=(const valarray& rhs) {
    for (int i = 0; i < len; i++) {
      data[i] += rhs.data[i];
    }
    return *this;
  }

  valarray& operator-=(const valarray& rhs) {
    for (int i = 0; i < len; i++) {
      data[i] -= rhs.data[i];
    }
    return *this;
  }

  valarray& operator*=(const valarray& rhs) {
    for (int i = 0; i < len; i++) {
      data[i] *= rhs.data[i];
    }
    return *this;
  }

  valarray& operator/=(const valarray& rhs) {
    for (int i = 0; i < len; i++) {
      if (rhs.data[i] == _Tp()) {
        throw divided_by_zero();
      }
      else
        data[i] /= rhs.data[i];
    }
    return *this;
  }

  // 判断相等
  bool operator==(const valarray& rhs) const {
    if (len != rhs.len) return false;
    for (int i = 0; i < len; i++) {
      if (data[i] != rhs.data[i]) return false;
    }
    return true;
  }

  // 判断相等
  bool operator!=(const valarray& rhs) const {
    if (len != rhs.len) return true;
    for (int i = 0; i < len; i++) {
      if (data[i] != rhs.data[i]) return true;
    }
    return false;
  }

  // 返回数组大小
  int size() const {
    return len;
  }

  // 调整数组大小
  void resize(int n) {
    if (n == 0) {
      delete[] data;
      len = 0;
      data = nullptr;
      return;
    }
    _Tp* res_ptr;
    res_ptr = new _Tp[n];
    if (n < len) {  // 保留前几个
      for (int i = 0; i < n; i++) {
        res_ptr[i] = data[i];
      }
    }
    else {
      for (int i = 0; i < len; i++) {
        res_ptr[i] = data[i];
      }
      for (int i = len; i < n; i++) {
        res_ptr[i] = _Tp();
      }
    }
    delete[] data;
    data = res_ptr;
    len = n;
  }

  // 移位操作
  valarray shift(int n) const {
    valarray ans(len);
    for (int i = 0; i < len; i++) {
      int pre_pos = i - n;
      if (pre_pos >= 0 && pre_pos < len) {
        ans.data[i] = data[pre_pos];
      }
      else {
        ans.data[i] = _Tp();
      }
    }
    return ans;
  }

  // 循环移位操作
  valarray cshift(int n) const {
    n %= len;
    valarray ans(len);
    for (int i = 0; i < len; i++) {
      int pre_pos = (i - n + len) % len;
      ans.data[i] = data[pre_pos];
    }
    return ans;
  }

  // 输出运算符重载
  friend std::ostream& operator<<(std::ostream& os, const valarray& v) {
    if (v.len == 0) return os;
    for (int i = 0; i < v.len; i++) {
      if (i != 0) os << " ";
      os << v.data[i];
    }
    return os;
  }

private:
  _Tp* data;
  int len;
};