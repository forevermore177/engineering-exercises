# 治本方案：日期问题全部变成"序数天数"的加减法

日期加减最干净的做法是：

> **日期 ⇄ 从公元 1 年 1 月 1 日起的天数（ordinal）**，之后所有 `+ / - / ++ / -- / 日期差` 都只在这个整数上做，最后再转回日期。

这样你根本不用关心闰年、月末、跨年——那些细节都封装在两个转换函数里，各写一次、只对一次。

本题中，可以选用1900-1-1为基准年份！

# 临死都很难被发现的bug
```cpp
    bool isry() const{
        ...
    }
    bool isvalid(int y,int m,int d){
        if (y<1900 || y >2030 || m<1 || m>12 || d<1) return false;
        if (d<=month_days[m]) return true;
        if (isry() && m==2 && d==29) return true;
        return false;
    }
    //构造函数
    Date(){
        ...
    }
    Date(int yy,int mm,int dd){
        if (isvalid(yy, mm, dd)){ // 用到isry，然而还没被初始化！
            _year=yy;
            _month=mm;
            _day=dd;
        }
        else{
            _year=1900;
            _month=1;
            _day=1;
        }
    }
```

在isvalid函数中调用了isry函数，然而又恰好是在构造函数，导致状态完全未知（垃圾值！），只不过本地环境较好；另外，原先的写法的用处也很少，多处不能被简化