// ============================================================
// 任务三：抽象基类 MyShape、赋值兼容性、静态多态与动态多态
// 开发环境：Visual Studio 2022 / MSVC，C++17
// ============================================================
#include <iostream>
#include <cmath>
using namespace std;
const double PI = 3.14159265358979323846;

// ---------------- 抽象基类：全部接口为纯虚函数 ----------------
class MyShape {
public:
    virtual double area() const = 0;        // 图形面积
    virtual double perimeter() const = 0;   // 图形周长
    virtual void printInfo() const = 0;     // 图形信息输出
    virtual ~MyShape() { cout << "[析构] MyShape" << endl; }  // 虚析构，保证通过基类指针安全释放派生对象
};

// ---------------- 具体派生类 1：圆形 ----------------
class Circle : public MyShape {
public:
    explicit Circle(double radius = 1.0) : r(radius) {}
    ~Circle() override { cout << "[析构] Circle(r=" << r << ")" << endl; }
    double area() const override { return PI * r * r; }
    double perimeter() const override { return 2 * PI * r; }
    void printInfo() const override {
        cout << "圆形 Circle：半径=" << r << "，面积=" << area()
             << "，周长=" << perimeter() << endl;
    }
private:
    double r;
};

// ---------------- 具体派生类 2：矩形（演示静态多态） ----------------
class Rectangle : public MyShape {
public:
    Rectangle() : w(1.0), h(1.0) {}                           // 构造函数重载 ①：无参
    Rectangle(double width, double height) : w(width), h(height) {} // 构造函数重载 ②：有参
    Rectangle(const Rectangle& other) : w(other.w), h(other.h) {}   // 构造函数重载 ③：拷贝构造
    ~Rectangle() override { cout << "[析构] Rectangle(w=" << w << ",h=" << h << ")" << endl; }

    double area() const override { return w * h; }
    double area(double scale) const { return w * h * scale * scale; } // 成员函数重载（静态多态）
    double perimeter() const override { return 2 * (w + h); }
    void printInfo() const override {
        cout << "矩形 Rectangle：宽=" << w << "，高=" << h
             << "，面积=" << area() << "，周长=" << perimeter() << endl;
    }

    // 运算符重载：+（合并尺寸）、前缀++/后缀++、=、<<
    Rectangle operator+(const Rectangle& other) const {
        return Rectangle(w + other.w, h + other.h);
    }
    Rectangle& operator++() { w += 1.0; h += 1.0; return *this; }             // 前缀 ++
    Rectangle operator++(int) { Rectangle tmp(*this); ++(*this); return tmp; } // 后缀 ++
    Rectangle& operator=(const Rectangle& other) {
        if (this != &other) { w = other.w; h = other.h; }
        return *this;
    }
    friend ostream& operator<<(ostream& os, const Rectangle& rec) {
        os << "Rectangle{宽=" << rec.w << ", 高=" << rec.h
           << ", 面积=" << rec.area() << ", 周长=" << rec.perimeter() << "}";
        return os;
    }
private:
    double w, h;
};

// ---------------- 具体派生类 3：三角形（海伦公式） ----------------
class Triangle : public MyShape {
public:
    Triangle(double x = 3.0, double y = 4.0, double z = 5.0) : a(x), b(y), c(z) {}
    ~Triangle() override { cout << "[析构] Triangle" << endl; }
    double area() const override {
        double s = (a + b + c) / 2.0;
        double v = s * (s - a) * (s - b) * (s - c);
        return v > 0 ? sqrt(v) : 0.0;
    }
    double perimeter() const override { return a + b + c; }
    void printInfo() const override {
        cout << "三角形 Triangle：三边=" << a << "," << b << "," << c
             << "，面积=" << area() << "，周长=" << perimeter() << endl;
    }
private:
    double a, b, c;
};

// 通过基类引用访问派生类对象（动态多态的常见形式）
void showByBaseReference(MyShape& shape) {
    cout << "通过 MyShape& 调用：";
    shape.printInfo();
}

int main() {
    cout << "===== 任务三：抽象基类与两种多态 =====" << endl;

    Circle circle(3.0);
    Rectangle rect(4.0, 2.5);
    Triangle tri(3.0, 4.0, 5.0);

    cout << "\n【1】赋值兼容性验证（左基右派）" << endl;
    MyShape* ps = &circle;                  // 基类指针指向公有派生类对象
    MyShape& rs = rect;                     // 基类引用绑定公有派生类对象
    cout << "&circle=" << &circle << "，ps=" << ps << "（指向同一对象起始地址）" << endl;
    cout << "通过基类指针 ps->printInfo()："; ps->printInfo();
    cout << "通过基类引用 rs.printInfo()："; rs.printInfo();
    // MyShape s = circle;   // 错误 C2259：MyShape 是抽象类，不能创建基类对象
    cout << "说明：抽象类只能用基类指针/引用接收派生类对象，不能直接定义基类对象。" << endl;

    cout << "\n【2】动态多态：虚函数 + 基类指针 / 基类引用" << endl;
    MyShape* shapes[3] = { &circle, &rect, &tri };
    for (int i = 0; i < 3; ++i) {
        cout << "shapes[" << i << "] -> ";
        shapes[i]->printInfo();             // 运行期根据对象真实类型分派
    }
    showByBaseReference(tri);               // 基类引用同样触发动态绑定
    cout << "--- 通过基类指针 new/delete 验证虚析构 ---" << endl;
    MyShape* heapShape = new Circle(2.0);
    heapShape->printInfo();
    delete heapShape;                       // 先调用 Circle::~Circle，再调用 MyShape::~MyShape

    cout << "\n【3】静态多态：Rectangle 中的构造函数重载与运算符重载" << endl;
    Rectangle r1;                           // 无参构造
    Rectangle r2(3.0, 4.0);                 // 有参构造
    Rectangle r3(r2);                       // 拷贝构造
    cout << "构造函数重载：r1=" << r1 << endl;
    cout << "                r2=" << r2 << endl;
    cout << "                r3=" << r3 << endl;
    Rectangle r4 = r1 + r2;                 // operator+
    cout << "operator+   r1 + r2 = " << r4 << endl;
    ++r4;                                   // 前缀 ++
    cout << "前缀 ++r4   = " << r4 << endl;
    Rectangle r5 = r4++;                    // 后缀 ++（返回自增前的副本）
    cout << "后缀 r4++ 返回值 = " << r5 << "，自增后 r4 = " << r4 << endl;
    r5 = r2;                                // operator=
    cout << "operator=   r5 = r2 -> " << r5 << endl;
    cout << "成员函数重载：r2.area()=" << r2.area()
         << "，r2.area(2.0)=" << r2.area(2.0) << "（放大 2 倍后的面积）" << endl;

    cout << "\n【4】静态多态与动态多态的差异（运行期观察）" << endl;
    cout << "静态多态在编译期由实参类型/参数表决定；动态多态在运行期由虚函数表决定。" << endl;
    cout << "===== 任务三结束，按创建相反顺序析构 =====" << endl;
    return 0;
}
