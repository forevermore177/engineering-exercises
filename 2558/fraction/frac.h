#include <iostream>   // 输入输出
#include <stdexcept>  // 异常处理
// 你不可以使用任何其他的头文件!

// 下发异常类。你不需要修改这个类。
struct divided_by_zero final : std::exception {
public:
  divided_by_zero() = default;
  ~divided_by_zero() = default;
  const char *what() const noexcept override {
    return "Divided by zero!";
  };
};

// 请保留所有的接口声明，即使你没有实现它们。
// 否则可能出现编译错误，无法通过部分测试点。
template <typename _Tp>
struct fraction {
private:
  static constexpr _Tp one = (_Tp)1;
  static constexpr _Tp zero = (_Tp)0;
  _Tp up;
  _Tp down;
  _Tp gcd(_Tp x, _Tp y) {
    if (x < 0) x = -x;
    if (y < 0) y = -y;
    while (y) {
      x %= y;
      std::swap(x, y);
    }
    return x;
  }
  void refraction() {
    _Tp g = gcd(up, down);
    up /= g;
    down /= g;
    if (down < zero) {
      up = -up;
      down = -down;
    }
  }

public:
  fraction() {
    up = zero;
    down = one;
  }
  fraction(_Tp x) {
    up = x;
    down = one;
  }
  fraction(_Tp x, _Tp y) {
    if (y < zero) {
      up = -x;
      down = -y;
    }
    else {
      up = x;
      down = y;
    }
    refraction();
  }
  fraction(const fraction &other) {
    up = other.up;
    down = other.down;
  }
  fraction &operator=(const fraction &other) {
    if (this == &other) return *this;
    up = other.up;
    down = other.down;
    return *this;
  }
  fraction operator+(const fraction &r) const {
    fraction ans;
    ans.up = up * r.down + down * r.up;
    ans.down = down * r.down;
    if (ans.down == zero) {
      throw divided_by_zero();
    }
    ans.refraction();
    return ans;
  }
  fraction operator-(const fraction &r) const {
    fraction ans;
    ans.up = up * r.down - down * r.up;
    ans.down = down * r.down;
    if (ans.down == zero) {
      throw divided_by_zero();
    }
    ans.refraction();
    return ans;
  }
  fraction operator*(const fraction &r) const {
    fraction ans;
    ans.up = up * r.up;
    ans.down = down * r.down;
    if (ans.down == zero) {
      throw divided_by_zero();
    }
    ans.refraction();
    return ans;
  }
  fraction operator/(const fraction &r) const {
    fraction ans;
    ans.up = up * r.down;
    ans.down = down * r.up;
    if (ans.down == zero) {
      throw divided_by_zero();
    }
    ans.refraction();
    return ans;
  }
  fraction operator^(long long y) const {
    fraction ans(*this);
    if (ans.up == zero) {
      if (y < zero) {
        throw divided_by_zero();
      }
      else if (y == zero) {
        ans.up = one;
        ans.down = one;
        return ans;
      }
      else {
        return ans;
      }
    }
    if (y < 0LL) {
      _Tp tmp = ans.down;
      ans.down = ans.up;
      ans.up = tmp;
      y = -y;
    }
    fraction res(1, 1);
    while (y) {
      if (y & 1) {
        res.up *= ans.up;
        res.down *= ans.down;
        res.refraction();
      }
      void(ans.up *= ans.up), void(ans.down *= ans.down), y >>= 1;
    }
    return res;
  }

  fraction &operator+=(const fraction &r) {
    *this = *this + r;
    return *this;
  }
  fraction &operator-=(const fraction &r) {
    *this = *this - r;
    return *this;
  }
  fraction &operator*=(const fraction &r) {
    *this = *this * r;
    return *this;
  }
  fraction &operator/=(const fraction &r) {
    *this = *this / r;
    return *this;
  }
  fraction &operator^=(long long y) {
    *this = *this ^ y;
    return *this;
  }

  explicit operator double() const {
    return (double)up / down;
  }
  explicit operator bool() const {
    if (up == zero) return false;
    return true;
  }

  friend bool operator==(const fraction &a, const fraction &b) {
    return (a.down == b.down && a.up == b.up);
  }
  friend bool operator<(const fraction &a, const fraction &b) {
    return a.up * b.down - b.up * a.down < zero;
  }

  friend std::ostream &operator<<(std::ostream &os, const fraction &f) {
    os << f.up << "/" << f.down;
    return os;
  }
};