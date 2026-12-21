1. xor的魅力：
`a^a=0,a^0=a`
2. 读写文件、指针理解；
```cpp
std::vector<char> cur(block_size_);
simple_read(i, g, cur.data());
```
3. 位置的越界：
```cpp
int check_id_is(int group) {
    group %= num_disks_;
    return (num_disks_ - 1 - group) % num_disks_;
}
```
4. `fail_id=-1;` 忘记设置