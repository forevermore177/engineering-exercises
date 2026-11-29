#include <iostream>
#include <cstdlib>
//#include <cstdio>
#include <ostream>
using namespace std;
const int month_days[] = { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };


class Date
{
private:
    int _year;
    int _month;
    int _day;
public:
    //判断是否为闰年
    bool isry(int y){
        if (y%4==0){
            if (y%100==0){
                if (y%400==0) return true;
                return false;
            }
            else{
                return true;
            }
        }
        return false;
    }
    bool isvalid(int y,int m,int d){
        if (y<1900 || y >2030 || m<1 || m>12 || d<1) return false;
        if (d<=month_days[m]) return true;
        if (isry(y) && m==2 && d==29) return true;
        return false;
    }
    //构造函数
    Date(){
        _year=1900;
        _month=1;
        _day=1;
    }
    Date(int yy,int mm,int dd){
        if (isvalid(yy, mm, dd)){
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
    int dtoi(){
        int ans=0;
        for (int i=1900;i<_year;i++){
            if (isry(i))
                ans+=366;
            else ans+=365;
        }
        for (int i=1;i<_month;i++){
            if (i==2 && isry(_year)){
                ans+=29;
            }
            else{
                ans+=month_days[i];
            }
        }
        ans+=_day-1;
        return ans;
    }
    Date itod(int days){
        int cury=1900;
        while(true){
            int curlens=isry(cury) ?366:365;
            if (days>=curlens) {
                days-=curlens;
                cury++;
            }
            else break;
        }
        int curm=1;
        while(true){
            int curlens=(curm==2 && isry(cury)) ?29:month_days[curm];
            if (days>=curlens) {
                days-=curlens;
                curm++;
            }
            else break;
        }
        int curd=days+1;
        return {cury,curm,curd};
    }
    //一个日期加上一个天数
    Date operator +(int days){
        return itod(days+dtoi());
    }
    //一个日期减去一个天数
    Date operator - (int days){
        return itod(dtoi()-days);
    }
    //前置++
    Date& operator ++(){
        Date tmp = itod(dtoi()+1);
        *this=tmp;
        return *this;
    }
    //后置++
    Date operator ++(int x){
        Date pre = *this;
        Date tmp = itod(dtoi()+1);
        *this=tmp;
        return pre;
    }
    //前置--
    Date& operator --(){
        Date tmp = itod(dtoi()-1);
        *this=tmp;
        return *this;
    }
    //后置--
    Date operator --(int x){
        Date pre = *this;
        Date tmp = itod(dtoi()-1);
        *this=tmp;
        return pre;
    }
    //<重载
    friend bool operator < (Date d1,Date d2){
        if (d1._year!=d2._year) return (d1._year<d2._year);
        if (d1._month!=d2._month) return (d1._month<d2._month);
        return d1._day<d2._day;
    }
    //重载输出运算符
    friend ostream& operator << (ostream& os, const Date& d) {
        os<<d._year<<"-"<<d._month<<"-"<<d._day;
        return os;
    }
    friend int operator - (Date& d1, Date& d2){
        int days1=d1.dtoi();
        int days2=d2.dtoi();
        if (days1-days2<0) return days2-days1;
        return days1-days2;
    }
};

void Test()
{
    int op;
    cin >> op;
    int yy, mm, dd;
    if (op == 1 || op == 0)
    {
        Date d0;
        Date d1(2000, 2, 29);
        Date d2(1900, 2, 29);
        cout << d0 << endl;
        cout << d1 << endl;
        cout << d2 << endl;
        //d0.out(); d1.out(); d2.out();
    }
    if (op == 2 || op == 0)
    {
        cin >> yy >> mm >> dd;
        Date d0(yy, mm, dd);
        for (int i=0;i<5;++i) cout << ++d0 << endl; //(++d0).out();
        for (int i=0;i<5;++i) cout << d0++ << endl; //(d0++).out();
        for (int i=0;i<5;++i) cout << d0-- << endl; //(d0--).out();
        for (int i=0;i<2;++i) cout << --d0 << endl; //(--d0).out();
        cout << d0 << endl;
        //d0.out();
    }
    if (op == 3 || op == 0)
    {
        cin >> yy >> mm >> dd;
        Date d0(yy, mm, dd);
        cout << d0 + 100 << endl;
        // (d0+100).out();
        cout << d0 - 1000 << endl;
        // (d0-1000).out();
    }
    if (op == 4 || op == 0)
    {
        cin >> yy >> mm >> dd;
        Date d0(yy, mm, dd);
        Date d1(2020, 12, 21);
        cout << (d0 < d1) << endl;
    }
    if (op == 5 || op == 0)
    {
        cin >> yy >> mm >> dd;
        Date d0(yy, mm, dd);
        Date d1(1912, 6, 23);
        cout << d0 - d1 << endl;
    }
}
int main()
{
    Test();
    return 0;
}