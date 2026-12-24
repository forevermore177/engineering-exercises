#pragma once
#include <new>
#include <stdexcept>
#include <typeinfo>
#include <utility>
// 你不可以使用任何其他的头文件

namespace koishi {

/**
 * @brief一个可以存储任意类型的类 (确信)。
 * 其要么存储了某个类型的值，要么为空(不存储任何值)。
 */
class any {
private:
  // 你不可以额外添加任何成员变量。
  // base类的实现在any类的尾部。
  // 你需要通过观察base 和storage类的实现来完成any类的实现。

  struct base;
  base* ptr = nullptr;  // 指向基类的指针

public:
  // 默认构造函数，创建一个空的any对象。
  any() {};

  // 你同样可以使用nullptr来创建一个空的any对象。
  any(std::nullptr_t) : any() {
  }

  // 销毁当前对象。
  // 重申: delete nullptr是安全的。
  ~any() {
    delete ptr;
  }

  // 拷贝构造函数，创建一个和other一样的any对象。
  // 可能要用到clone() 函数
  any(const any& other) : ptr(other.ptr == nullptr ? nullptr : other.ptr->clone()) {
  }

  // 移动构造函数，创建一个和other一样的any对象。
  // 你只需要移走other的数据，使得other为空即可。
  // 你不应该用到clone() 函数
  any(any&& other) : ptr(other.ptr) {
    other.ptr = nullptr;
  }

  // 创建一个存储了某个类型的值的any对象。
  // 你不用管模板的第二个参数。那是用来约束T ，保证T 不是any类型的。
  template <typename T, typename = std::enable_if_t<!std::is_same_v<std::decay_t<T>, any>>>
  any(const T& val) {
    ptr = new storage<T>(val);
  }

  // 拷贝赋值运算符，要求类似拷贝构造函数。
  any& operator=(const any& other) {
    if (this == &other) return *this;
    delete ptr;
    if (other.ptr == nullptr)
      ptr = nullptr;
    else
      ptr = other.ptr->clone();
    return *this;
  }

  // 移动赋值运算符，要求类似移动构造函数。
  any& operator=(any&& other) {
    if (this == &other) return *this;
    delete ptr;
    ptr = other.ptr;
    other.ptr = nullptr;
    return *this;
  }

  // 强行把当前对象转换成T 类型。
  // 如果当前存储的不是T 类型的值，那么抛出异常std::bad_cast
  template <typename T>
  T& cast() {
    auto pptr = dynamic_cast<storage<T>*>(ptr);
    if (pptr) {
      return pptr->value;
    }
    else {
      throw std::bad_cast();  //()!
    }
  }

  // 差不多，但是是const版本的。
  template <typename T>
  const T& cast() const {
    auto pptr = dynamic_cast<const storage<T>*>(ptr);
    if (pptr) {
      return pptr->value;
    }
    else {
      throw std::bad_cast();  //()!
    }
  }

  // 尝试把当前对象转换成T 类型。
  // 如果当前存储的不是T 类型的值，那么返回nullptr
  template <typename T>
  T* try_cast() {
    auto pptr = dynamic_cast<storage<T>*>(ptr);
    if (pptr) {
      return &pptr->value;
    }
    else {
      return nullptr;
    }
  }

  // 差不多，但是是const版本的。
  template <typename T>
  const T* try_cast() const {
    auto pptr = dynamic_cast<const storage<T>*>(ptr);
    if (pptr) {
      return &pptr->value;
    }
    else {
      return nullptr;
    }
  }

  // 判断当前对象是否为空。
  bool is_empty() const {
    return (ptr == nullptr);
  }

private:
  // 以下是base类和storage类的实现。
  // 你可以思考一下为什么要这么设计。
  // 事实上any类的设计并不唯一，标准库也并不是这么写的
  // 标准库使用函数指针那种写法，我觉得还是这种写法比较好理解些。

  struct base {
    virtual ~base() = default;
    virtual base* clone() const = 0;
  };

  template <typename T>
  struct storage : base {
    T value;  // 真实的数据存储在这里哦

    // 完美转发，接受任意类型的参数
    // 现在storage 有T 所有的构造函数了
    template <typename Args>
    storage(Args&& args) : value(std::forward<Args>(args)) {
    }

    // 拷贝一份自己，返回基类的指针。
    base* clone() const override {
      return new storage(value);
    }
  };
};

} /* namespace koishi */
