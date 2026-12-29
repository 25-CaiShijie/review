// ============================================================
// 任务二：基类 base 与三种继承方式（public / protected / private）
// 验证：成员接收、访问性差异、构造析构次序、同名覆盖、赋值兼容性
// 开发环境：Visual Studio 2022 / MSVC，C++17
// ============================================================
#include <iostream>
using namespace std;

class base {
public:
    int a;                     // 公有数据成员
    base(int x = 1, int y = 2, int z = 3) : a(x), b(y), c(z) {
        ++count;
        cout << "[构造] base   a=" << a << " b=" << b << " c=" << c
             << " count=" << count << " this=" << this << endl;
    }
    base(const base& other) : a(other.a), b(other.b), c(other.c) {
        ++count;
        cout << "[拷贝构造] base a=" << a << " b=" << b << " c=" << c
             << " count=" << count << " this=" << this << endl;
    }
    ~base() {
        cout << "[析构] base   a=" << a << " 析构后count=" << (count - 1)
             << " this=" << this << endl;
        --count;
    }
    void print() const {
        cout << "base::print() a=" << a << " b=" << b << " c=" << c
             << " count=" << count
             << "（基类成员函数内可访问私有成员 c / count）" << endl;
    }
    static int Manage() { return count; }
protected:
    int b;                     // 保护数据成员
private:
    int c;                     // 私有数据成员
    static int count;          // 私有静态数据成员，统计对象创建个数
};
int base::count = 0;

// ① 公有继承：public -> public，protected -> protected，private 不可直接访问
class derived1 : public base {
public:
    derived1(int x, int y, int z, int w)
        : base(x, y, z), d(w) {
        cout << "[构造] derived1(public继承) d=" << d << " this=" << this << endl;
    }
    ~derived1() { cout << "[析构] derived1(public继承) d=" << d << endl; }
    void showInClass() const {
        cout << "derived1 类内访问：a=" << a << " b=" << b << " d=" << d
             << "；调用继承来的 print()：" << endl;
        print();
        // cout << c;  // 错误 C2248：基类私有成员在派生类内也不可直接访问
    }
private:
    int d;
};

// ② 保护继承：public -> protected，protected -> protected，private 不可直接访问
class derived2 : protected base {
public:
    derived2(int x, int y, int z, int w)
        : base(x, y, z), d(w) {
        cout << "[构造] derived2(protected继承) d=" << d << " this=" << this << endl;
    }
    ~derived2() { cout << "[析构] derived2(protected继承) d=" << d << endl; }
    void showInClass() const {
        cout << "derived2 类内访问：a=" << a << " b=" << b << " d=" << d
             << "；调用继承来的 print()：" << endl;
        print();   // 类内可调用（已降为 protected）
    }
private:
    int d;
};

// ③ 私有继承：public -> private，protected -> private，private 不可直接访问
class derived3 : private base {
public:
    derived3(int x, int y, int z, int w)
        : base(x, y, z), d(w) {
        cout << "[构造] derived3(private继承) d=" << d << " this=" << this << endl;
    }
    ~derived3() { cout << "[析构] derived3(private继承) d=" << d << endl; }
    void showInClass() const {
        cout << "derived3 类内访问：a=" << a << " b=" << b << " d=" << d
             << "；调用继承来的 print()：" << endl;
        print();   // 类内可调用（已降为 private）
    }
private:
    int d;
};

// ④ 同名覆盖（隐藏）：派生类定义与基类同名的变量 a 和函数 print()
class hideDerived : public base {
public:
    hideDerived(int x, int y, int z, int aInDerived)
        : base(x, y, z), a(aInDerived) {
        cout << "[构造] hideDerived 基类a=" << base::a
             << " 派生类a=" << a << endl;
    }
    ~hideDerived() { cout << "[析构] hideDerived" << endl; }
    void print() const {
        cout << "hideDerived::print()（隐藏基类同名函数）派生类 a=" << a
             << "，基类 base::a=" << base::a << endl;
    }
    int a;   // 与 base::a 同名，隐藏基类成员
};

int main() {
    cout << "===== 任务二：继承方式与成员访问验证 =====" << endl;

    cout << "\n【1】验证：派生类全盘接收基类所有成员（含 private）" << endl;
    base b0(10, 20, 30);
    derived1 d1(100, 200, 300, 400);
    cout << "sizeof(base)=" << sizeof(base)
         << "，sizeof(derived1)=" << sizeof(derived1) << endl;
    cout << "d1 对象地址=" << &d1 << "，其中基类子对象地址="
         << static_cast<base*>(&d1) << "（首地址相同，基类子对象完整嵌入）" << endl;
    cout << "d1 通过继承的 public 成员函数调用 print()：" << endl;
    d1.print();   // 能输出 c=300，证明私有成员 c 确实被继承并存在于 d1 中
    cout << "base::Manage() = " << base::Manage() << endl;
    // 反例（编译会报 C2248，故注释）：
    // cout << d1.c;      // 派生类内、类外均不能直接访问基类 private 成员 c
    // cout << d1.count;  // 同上，且 count 为静态私有成员

    cout << "\n【2】分析：三种继承方式对外部访问性的影响" << endl;
    d1.showInClass();
    cout << "类外访问 public 继承的 d1.a = " << d1.a << "（允许）" << endl;
    derived2 d2(11, 22, 33, 44);
    d2.showInClass();
    derived3 d3(55, 66, 77, 88);
    d3.showInClass();
    // 反例（编译不通过，故注释）：
    // cout << d2.a;  d2.print();  // 保护继承后 a、print() 为 protected，类外不可访问
    // cout << d3.a;  d3.print();  // 私有继承后 a、print() 为 private，类外不可访问
    cout << "说明：protected/private 继承的成员只能通过派生类自己的成员函数间接访问。" << endl;

    cout << "\n【3】验证：构造与析构函数的调用次序" << endl;
    cout << "--- 进入局部作用域，创建 derived1 对象 ---" << endl;
    {
        derived1 orderObj(7, 8, 9, 10);
        cout << "--- 局部作用域结束，开始析构 ---" << endl;
    }

    cout << "\n【4】验证：同名覆盖（变量同名 + 函数同名）" << endl;
    hideDerived h(1, 2, 3, 999);
    cout << "通过派生类对象 h：h.a=" << h.a << "（访问派生类自己的 a）" << endl;
    cout << "通过域限定符：h.base::a=" << h.base::a << "（访问基类被隐藏的 a）" << endl;
    h.print();
    h.base::print();
    base* ph = &h;
    cout << "通过基类指针 ph->a=" << ph->a << "（静态绑定，指向基类子对象）" << endl;
    ph->print();   // print() 非虚函数，通过基类指针调用的是 base::print()

    cout << "\n【5】验证：赋值兼容性（左基右派）" << endl;
    base bCopy = d1;      // 对象赋值/拷贝：发生"对象切片"，仅复制基类子对象
    base* pb = &d1;       // 基类指针指向公有派生类对象
    base& rb = d1;        // 基类引用绑定公有派生类对象
    cout << "base bCopy = d1：" << endl; bCopy.print();
    cout << "base* pb = &d1，pb->print()：" << endl; pb->print();
    cout << "base& rb = d1，rb.print()：" << endl; rb.print();
    // 反例（保护/私有继承不满足类外赋值兼容，故注释）：
    // base* p2 = &d2;   // 错误：protected 继承在类外不可转换为 base*
    // base* p3 = &d3;   // 错误：private 继承在类外不可转换为 base*

    cout << "\n【6】对象计数：" << base::Manage() << endl;
    cout << "===== 任务二结束，按创建相反顺序析构 =====" << endl;
    return 0;
}
