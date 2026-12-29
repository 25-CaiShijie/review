// ============================================================
// 任务一：综合复杂类设计与实现（类成员类型纵览图全覆盖）
// 设计类：Person（抽象基类，含纯虚函数）+ Student（公有派生类）
// 开发环境：Visual Studio 2022 / MSVC，C++17
// ============================================================
#include <iostream>
#include <cstring>
#include <string>
#include <sstream>
using namespace std;

// 日期类：作为 Person 的"类的对象成员"示例
class Date {
private:
    int year, month, day;
public:
    Date(int y = 2000, int m = 1, int d = 1) : year(y), month(m), day(d) {}
    bool operator==(const Date& other) const {
        return year == other.year && month == other.month && day == other.day;
    }
    friend ostream& operator<<(ostream& os, const Date& d) {
        os << d.year << "-";
        if (d.month < 10) os << "0";
        os << d.month << "-";
        if (d.day < 10) os << "0";
        os << d.day;
        return os;
    }
};

// ---------------------- 综合复杂类 Person ----------------------
class Person {
public:
    // ① 构造函数（无参、有参、拷贝构造——深拷贝）与析构函数
    Person() : id(0), name(nullptr), score(0.0), PI(3.1415926), birth(2000, 1, 1) {
        setName("Unknown");
        ++count;
        cout << "[构造] 无参 Person(" << name << ")，count=" << count << endl;
    }
    Person(int i, const char* n, double s, const Date& d)
        : id(i), name(nullptr), score(s), PI(3.1415926), birth(d) {
        setName(n);
        ++count;
        cout << "[构造] 有参 Person(" << name << ")，count=" << count << endl;
    }
    Person(const Person& other)
        : id(other.id), name(nullptr), score(other.score),
          PI(other.PI), birth(other.birth) {
        setName(other.name);   // 重新申请堆空间，避免两个对象共享同一块内存
        ++count;
        cout << "[拷贝构造] 深拷贝 Person(" << name << ")，count=" << count << endl;
    }
    virtual ~Person() {
        cout << "[析构] Person(" << (name ? name : "") << ")，析构后 count="
             << (count - 1) << endl;
        delete[] name;
        name = nullptr;
        --count;
    }

    // ② 普通成员函数：读写私有数据，类内外均可调用（public）
    void setName(const char* n) {
        delete[] name;
        const char* src = (n && n[0] != '\0') ? n : "Unknown";
        size_t len = strlen(src);
        name = new char[len + 1];
        memcpy(name, src, len + 1);
    }
    void setScore(double s) { score = s; }
    void setBirth(const Date& d) { birth = d; }
    const char* getName() const { return name; }
    double getScore() const { return score; }
    const Date& getBirth() const { return birth; }

    // ③ 常成员函数：不修改对象状态，const 对象也能调用
    void print() const {
        cout << "  id=" << id << "，name=" << name << "，score=" << score
             << "，PI=" << PI << "，birth=" << birth << "，count=" << count << endl;
    }

    // ④ 静态成员函数：无 this 指针，只能访问静态数据成员
    static void getStaticMember() {
        cout << "[静态成员函数] 当前 Person 类对象总数 count = " << count << endl;
    }

    // ⑤ 友元函数（含友元运算符重载）：绕过封装直接访问私有成员
    friend void isSameBirthday(const Person& p1, const Person& p2);
    friend void operator+(const Person& p1, const Person& p2);
    friend ostream& operator<<(ostream& os, const Person& p);
    friend istream& operator>>(istream& is, Person& p);

    // ⑥ 运算符成员函数：++（前缀/后缀）、=
    Person& operator++() { score += 1.0; return *this; }  // 前缀 ++，返回引用支持链式表达式
    void operator++(int) { score += 1.0; }  // 后缀 ++：Person 为抽象类，不能按值返回临时对象，故仅保留自增副作用
    Person& operator=(const Person& other) {
        if (this != &other) {   // 防止自赋值导致误删 name
            id = other.id;
            setName(other.name);  // 深拷贝
            score = other.score;
            birth = other.birth;
            // const 成员 PI 不可赋值，所有对象保持同一常量值
        }
        return *this;
    }

    // ⑦ 内联函数：类内定义，编译器通常内联展开
    int getId() const { return id; }
    double getPI() const { return PI; }

    // ⑧ 纯虚函数：使 Person 成为抽象基类，强制派生类实现
    virtual void showRole() const = 0;

private:
    int id;            // 基本类型变量
    char* name;        // 基本类型变量（字符指针，须自行管理堆内存）
    double score;      // 基本类型变量
    const double PI;   // 常成员变量，只能通过构造函数初始化列表初始化
    static int count;  // 静态成员变量，所有对象共享一份，类外初始化
    Date birth;        // 类的对象成员（组合关系）
};

// 静态数据成员必须在类外定义并初始化
int Person::count = 0;

// ---------------------- 友元函数实现 ----------------------
void isSameBirthday(const Person& p1, const Person& p2) {
    cout << "[友元函数] " << p1.name << " 与 " << p2.name << " 的生日"
         << (p1.birth == p2.birth ? "相同！" : "不同。") << endl;
}

void operator+(const Person& p1, const Person& p2) {
    cout << "[友元 operator+] " << p1.name << " + " << p2.name
         << " 的成绩之和 = " << (p1.score + p2.score) << endl;
}

ostream& operator<<(ostream& os, const Person& p) {
    os << "Person{id=" << p.id << ", name=" << p.name
       << ", score=" << p.score << ", birth=" << p.birth << "}";
    return os;
}

istream& operator>>(istream& is, Person& p) {
    char buf[64];
    int id, y, m, d;
    double score;
    cout << "[流提取 >>] 输入格式：id 姓名 成绩 年 月 日 -> ";
    is >> id >> buf >> score >> y >> m >> d;
    p.id = id;
    p.setName(buf);
    p.score = score;
    p.birth = Date(y, m, d);
    return is;
}

// ---------------------- 派生类：实现纯虚函数 ----------------------
class Student : public Person {
public:
    Student() : Person(), major("未指定") {}
    Student(int i, const char* n, double s, const Date& d, const string& m)
        : Person(i, n, s, d), major(m) {}
    Student(const Student& other) : Person(other), major(other.major) {
        cout << "[派生类拷贝构造] Student(" << getName() << ")" << endl;
    }
    ~Student() override {
        cout << "[析构] Student(" << getName() << ")，专业=" << major << endl;
    }
    Student& operator=(const Student& other) {
        if (this != &other) {
            Person::operator=(other);
            major = other.major;
        }
        return *this;
    }
    void showRole() const override {
        cout << "  [纯虚函数实现] 角色：本科生，专业：" << major << endl;
    }
    const string& getMajor() const { return major; }
private:
    string major;
};

int main() {
    cout << "===== 任务一：综合复杂类 Person / Student =====" << endl;

    Student s1(202401, "ZhangSan", 88.5, Date(2004, 5, 20), "计算机科学与技术");
    cout << "--- s1 调用常成员函数 print() 与 showRole() ---" << endl;
    s1.print();
    s1.showRole();
    cout << "--- 内联函数 getId() / getPI() ---" << endl;
    cout << "  getId()=" << s1.getId() << "，getPI()=" << s1.getPI() << endl;

    cout << "--- 深拷贝验证：由 s1 拷贝构造 s2，再修改 s2 的姓名 ---" << endl;
    Student s2(s1);
    s2.setName("LiSi");
    cout << "  s1: " << s1 << "   name地址=" << (const void*)s1.getName() << endl;
    cout << "  s2: " << s2 << "   name地址=" << (const void*)s2.getName() << endl;

    cout << "--- 流提取 operator>>（用字符串流模拟键盘输入） ---" << endl;
    Student s3;
    istringstream iss("202403 WangWu 92.5 2005 3 8");
    iss >> s3;
    s3.print();

    cout << "--- 友元函数与友元运算符 ---" << endl;
    isSameBirthday(s1, s2);
    isSameBirthday(s1, s3);
    s1 + s3;

    cout << "--- 运算符 ++ 与 = ---" << endl;
    ++s1;
    cout << "  前缀 ++s1 后 score=" << s1.getScore() << endl;
    s1++;
    cout << "  后缀 s1++ 后 score=" << s1.getScore() << endl;
    Student s4;
    s4 = s2;
    cout << "  赋值后 s4: " << s4 << endl;

    cout << "--- 静态成员与基类指针调用纯虚函数的实现 ---" << endl;
    Person::getStaticMember();
    Person* pp = &s1;
    pp->showRole();

    cout << "--- 离开作用域，观察析构次序与静态计数变化 ---" << endl;
    return 0;
}
