1. 又一次空指针解引用！注意以下位置
```cpp
  any(const any& other) : ptr(other.ptr == nullptr ? nullptr : other.ptr->clone()) {
  }
  any& operator=(const any& other) {
    if (this == &other) return *this;
    delete ptr;
    if (other.ptr == nullptr)
      ptr = nullptr;
    else
      ptr = other.ptr->clone();
    return *this;
  }
```
2. 移动赋值也需要删除
```cpp
  any& operator=(any&& other) {
    if (this == &other) return *this;
    delete ptr;
    ptr = other.ptr;
    other.ptr = nullptr;
    return *this;
  }
```