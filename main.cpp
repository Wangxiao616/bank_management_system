#include <iostream>
#include <vector>
#include <cstdlib> //system函数（仅限windows）
#include <algorithm> //find_if/find函数
#include <string>
#include <windows.h>//要使用windows调试台打开.exe格式的文件需要调整编码规则，将UTF——8调整为GBK编码，否则会出现乱码

using namespace std;


//账户父类
class Account {

protected:
    string account_id;
    int password;
    double balance;
    static constexpr int adm_password = 616151; //管理员密码，不能用const初始化，在 C++ 中，常量成员（const 修饰的成员变量）是不可修改的。而拷贝赋值运算符的核心逻辑是 “将一个对象的成员值复制到另一个对象”，这会涉及对成员变量的修改。因此，当类中存在常量成员时，编译器会自动删除默认的拷贝赋值运算符，这个删除会传递到子类
                                                //参见类内常量和常量成员变量的区别以及类内常量的定义和使用方法
public:
    //重载==运算符(用于比较两个账户是否相同的find函数会用到)
    bool operator==(const Account& other) const {
        return account_id == other.account_id;
    }
    bool check_adm_password(int p) {
        return p == adm_password;
    }

    Account(string i, int p, double b) : account_id(i), password(p), balance(b) {}//类的构造函数
    void set_account_id(string id) {
        account_id = id;
    }

    string get_account_id() { 
        return account_id;
    }

    void set_password(int p) { //设置密码函数
        while (true) {
            if (p > 99999 && p < 1000000) {
                password = p;
                break;
            }
            else {
                system("cls");
                std::cout << "密码需为6位数字" << endl;
                std::cin >> p;
            }
        }
    }

    int get_password() {
        return password;
    }

    void set_balance(double b) {
        balance = b;
    }

    double get_balance() {
        return balance;
    }
};


//储蓄账户子类
class SavingAccount : public Account {
public:
    SavingAccount(string i, int p, double b) :Account(i, p, b) {} //继承父类构造函数

};

//信用账户子类
class CreditAccount : public Account {
public:
    CreditAccount(string i, int p, double b) :Account(i, p, b) {}
    double get_credit_limit() {
        return 2000;
    }
};

//交易操作类
class Operation {

public:
    //存款操作
    void deposit(Account& account, double money) { //Account& account：引用传递，account 是这个引用的名字，它不是一个独立的 Account 对象，而是某个已存在的 Account 对象的别名。传递的是Account类的对象，代表要操作的账户，便于后面调用Account类中的成员函数(调用成员函数时需要用到对象)
        //函数的参数可以是一个类对象，也可以是类对象的引用，这样就可以在函数内部修改对象的值。
        account.set_balance(account.get_balance() + money);
        std::cout << "存款成功，按任意键返回上一级" << endl;
    }

    //取款操作
    void withdraw(Account& account, double money) {

        if (account.get_balance() >= money) { //判断余额是否足够
            account.set_balance(account.get_balance() - money);
        }
        else {
            std::cout << "余额不足" << endl;
        }
    }
    //转账操作
    void transfer(Account& from, Account& to, double money) {
        if (from.get_balance() >= money) { //判断余额是否足够
            from.set_balance(from.get_balance() - money);
            to.set_balance(to.get_balance() + money);
        }
        else {
            std::cout << "余额不足" << endl;
        }
    }
    //密码校验
    bool check_password(Account& account, int p) {
        return account.get_password() == p;
    }
    void password_checking(Account& account) {
        int p;
        std::cout << "请输入密码:" << endl;
        std::cin >> p;
        while (true) {
            if (check_password(account, p)) {
                std::cout << "密码正确" << endl;
                break;
            }
            else {
                std::cout << "密码错误,请重新输入" << endl;
                std::cin >> p;
            }
        }
    }
    void adm_password_checking() {//管理员密码校验
        int p;
        std::cout << "请输入管理员密码:" << endl;
        std::cin >> p;
        Account temp("", 0, 0);
        while (true) {
            if (temp.check_adm_password(p)) {
                std::cout << "密码正确" << endl;
                break;
            }
            else {
                std::cout << "密码错误,请重新输入" << endl;
                std::cin >> p;
            }
        }
    }

};

void saving_account_Creation(vector<Account>& all_accounts,
    vector<SavingAccount>& saving_accounts,
    vector<CreditAccount>& credit_accounts) //要通过引用传递所有账户的vector，而不是声明局部向量，否则新创建的账户对象仅存在于局部变量中，导致主函数无法感知变量的存在
    {
    
Mark8:
    std::cout << "请输入账户ID(6位数字)" << endl;
    string id;
    std::cin >> id;
    auto it = find_if(all_accounts.begin(), all_accounts.end(), [&](Account &a)
                      { return a.get_account_id() == id; });
    while (true)
    {

        if (it != all_accounts.end())
        {
            std::cout << "账户ID已存在,请重新输入" << endl;
            system("pause");
            system("cls");
            goto Mark8;
        }
        else
        {
            break;
        }
    }
    std::cout << "请输入初始密码(6位数字)" << endl;
    Account temp("", 0, 0);
    int p;
    std::cin >> p;
    temp.set_password(p);
    p = temp.get_password();
    saving_accounts.emplace_back(id, p, 0);
    all_accounts.emplace_back(id, p, 0);
    std::cout << "储蓄账户创建成功" << endl;
    std::cout << "按任意键返回菜单" << endl;
}

void credit_account_Creation (vector<Account>& all_accounts,
    vector<SavingAccount>& saving_accounts,
    vector<CreditAccount>& credit_accounts){

    
Mark9:
    std::cout << "请输入账户ID(6位数字)" << endl;
    string id;
    std::cin >> id;
    auto it = find_if(all_accounts.begin(), all_accounts.end(), [&](Account &a)
                      { return a.get_account_id() == id; });
    while (true)
    {

        if (it != all_accounts.end())
        {
            std::cout << "账户ID已存在,请重新输入" << endl;
            system("pause");
            system("cls");
            goto Mark9;
        }
        else
        {
            break;
        }
    }
    std::cout << "请输入初始密码(6位数字)" << endl;
    Account temp("", 0, 0);
    int p;
    std::cin >> p;
    temp.set_password(p);
    p = temp.get_password();
    credit_accounts.emplace_back(id, p, 2000);
    all_accounts.emplace_back(id, p, 2000);
    std::cout << "信用账户创建成功,初始额度为2000" << endl;
    std::cout << "按任意键返回菜单" << endl;
}


void main_menu() { //主菜单函数
    std::cout << "菜单：" << endl;
    std::cout << "账户管理(请按1)" << endl;
    std::cout << "交易操作(请按2)" << endl;
    std::cout << "退出(请按3)" << endl;
    
     
}

void menu2() { //账户管理主菜单函数
    std::cout << "账户创建(请按1)" << endl;
    std::cout << "账户查询(请按2)" << endl;
    std::cout << "账户删除(请按3)" << endl;
    std::cout << "账户统计(请按4)" << endl;
    std::cout << "返回上一级(请按5)" << endl;
    std::cout << "退出(请按6)" << endl;
}

void menu3() { //账户创建菜单函数
    std::cout << "创建储蓄账户(请按1)" << endl;
    std::cout << "创建信用账户(请按2)" << endl;
    std::cout << "返回上一级(请按3)" << endl;
    std::cout << "退出(请按4)" << endl;
}

void menu4() { //账户查询菜单函数
    std::cout << "查询储蓄账户(请按1)" << endl;
    std::cout << "查询信用账户(请按2)" << endl;
    std::cout << "返回上一级(请按3)" << endl;
    std::cout << "返回菜单(请按4)" << endl;
    std::cout << "退出(请按5)" << endl;
}

void menu5() { //删除菜单函数
    std::cout << "删除储蓄账户(请按1)" << endl;
    std::cout << "删除信用账户(请按2)" << endl;
    std::cout << "返回上一级(请按3)" << endl;
    std::cout << "退出(请按4)" << endl;
}

void menu6() { //交易菜单函数
    std::cout << "存款(请按1)" << endl;
    std::cout << "取款(请按2)" << endl;
    std::cout << "转账(请按3)" << endl;
    std::cout << "余额查询(请按4)" << endl;
    std::cout << "返回上一级(请按5)" << endl;
    std::cout << "退出(请按6)" << endl;
}

int main()
{SetConsoleOutputCP(936);  // 设置控制台输出为GBK编码（936是GBK的代码页） 
SetConsoleCP(936);        // 设置控制台输入为GBK编码

// 定义全部账户对象的vector
vector<Account> all_accounts;
// 定义存储储蓄账户对象的vector
vector<SavingAccount> saving_accounts;
// 定义存储信用账户对象的vector
vector<CreditAccount> credit_accounts;
std::cout << "欢迎来到银行管理系统" << endl;
system("pause");
system("cls");

Mark1:
main_menu(); // 主菜单
int a;
std::cin >> a;
system("cls");

if (a == 1)
{ // 账户管理

Mark3:
menu2(); // 账户管理菜单
int b;
std::cin >> b;
system("cls");

    if (b == 1)
    {            
        menu3(); // 账户创建菜单
        int d;
        std::cin >> d;
        system("cls");

        if (d == 1)
        { // 创建储蓄账户

            saving_account_Creation(all_accounts, saving_accounts, credit_accounts); // 调用储蓄账户创建函数
            system("pause");
            system("cls");
            goto Mark1;
        }

        else if (d == 2)
        { // 创建信用账户

            credit_account_Creation(all_accounts, saving_accounts, credit_accounts); // 调用信用账户创建函数
            system("pause");
            system("cls");
            goto Mark1;
        }

        else if (d == 3)
        { // 返回上一级
            goto Mark3;
        }

        else if (d == 4)
        { // 退出
            goto Mark2;
        }
    }

    else if (b == 2)
    { // 账户查询

    Mark5:
        menu4();//账户查询菜单
        int e;
        std::cin >> e;
        system("cls");

        if (e == 1)
        { // 查询储蓄账户
            std::cout << "请输入储蓄账户ID" << endl;
            string id;
            std::cin >> id;
            auto it = find_if(saving_accounts.begin(), saving_accounts.end(), [&](SavingAccount &s)
                                { return s.get_account_id() == id; }); //[&]：Lambda 的捕获列表，表示以 “引用方式” 捕获外部作用域的变量id,s是引用变量，指向当前容器中正在被遍历每个单个元素。it是保存find_if函数返回值的迭代器，指向找到的元素的位置。
            // 如果遍历完整个范围都没有满足条件的元素，就返回 saving_accounts.end()。
            
            if (it != saving_accounts.end())
            { // 意思是只要迭代器 it 没有到达容器 saving_accounts 的末尾(即找到了元素)，就执行下面语句，（end() 方法返回的是指向容器末尾之后位置的迭代器，在循环中代表遍历结束的标志）
                Operation tem;
                tem.password_checking(*it);// 调用密码校验函数,放在if语句内，因为当未找到账户时，it为end()迭代器，直接调用*it会导致未定义行为。
                system("cls");
                std::cout << "已查询到储蓄账户ID:" << it->get_account_id() << endl; // 如果一个指针（或者行为类似指针的迭代器）指向一个对象，想要调用该对象的成员函数或者访问成员变量，就可以使用箭头操作符 ->。它的作用等价于先对指针（迭代器）进行解引用（*it），然后再调用成员（(*it).get_account_id()），不过 -> 写法更简洁。
                std::cout << "账户余额:" << it->get_balance() << endl;              // 迭代器和指针有区别，但是vector容器中的迭代器的本质是指针，所以可以直接使用指针的语法来访问元素。
                // it 表示迭代器本身，*it 表示迭代器指向的元素，-> 运算符表示解引用操作。
                std::cout << "返回菜单(请按1)" << endl;
                std::cout << "退出(请按2)" << endl;
                int f;
                std::cin >> f;
                system("cls");

                if (f == 1)
                { // 返回菜单
                    goto Mark1;
                }
                else if (f == 2)
                { // 退出
                    goto Mark2;
                }
            }
            else
            {

                std::cout << "储蓄账户不存在，按任意键返回上一级" << endl;
                system("pause");
                system("cls");
                goto Mark5;
            }

            
        }

        else if (e == 2)
        { // 查询信用账户

            std::cout << "请输入信用账户ID" << endl;
            string id;
            std::cin >> id;
            auto it = find_if(credit_accounts.begin(), credit_accounts.end(), [&](CreditAccount &c)
                                { return c.get_account_id() == id; });
            

            if (it != credit_accounts.end())
            {
                Operation temp;
                temp.password_checking(*it);// 调用密码校验函数
                system("cls");
                std::cout << "已查询到信用账户ID:" << it->get_account_id() << endl;
                std::cout << "信用额度:" << it->get_credit_limit() << endl;
                std::cout << "账户余额:" << it->get_balance() << endl;
                system("pause");
                system("cls");
                std::cout << "返回菜单(请按1)" << endl;
                std::cout << "退出(请按2)" << endl;
                int f;
                std::cin >> f;
                system("cls");

                if (f == 1)
                { // 返回菜单
                    goto Mark1;
                }
                else if (f == 2)
                { // 退出
                    goto Mark2;
                }
            }

            else
            {

                std::cout << "信用账户不存在，按任意键返回上一级" << endl;
                system("pause");
                system("cls");
                goto Mark5;
            }
        }

        else if (e == 3)
        {
            goto Mark3; // 返回上一级
        }

        else if (e == 4)
        {
            goto Mark1; // 返回菜单
        }

        else if (e == 5)
        {
            goto Mark2; // 退出
        }
    }

    else if (b == 3)
    { // 账户删除

    Mark6:
        menu5(); // 账户删除菜单
        int c;
        std::cin >> c;
        system("cls");

        if (c == 1)
        { // 删除储蓄账户
            
            std::cout << "请输入储蓄账户ID" << endl;
            string id;
            std::cin >> id;
            auto it = find_if(saving_accounts.begin(), saving_accounts.end(), [&](SavingAccount &s)
                                { return s.get_account_id() == id; });
            
            if (it != saving_accounts.end())
            {
                Operation tem;
                tem.password_checking(*it);// 调用密码校验函数
                system("cls");
                all_accounts.erase(find(all_accounts.begin(), all_accounts.end(), *it)); // 删除总容器中的元素，不能用子容器中的迭代器[all_accounts.erase(it)],应该再用一个find函数在总容器中查找需要删除的元素的位置，然后再用erase函数删除元素值，而find接受的参数是子容器的迭代器的解引用（*it）,即要查找的元素值。
                // Account类没有定义 ==  操作符，而find函数是根据元素值使用 == 运算符进行查找，所以需要在Account类中手动重载 == 运算符
                saving_accounts.erase(it);
                std::cout << "储蓄账户删除成功" << endl;
                system("cls");
                goto Mark1;
            }

            else
            {

                std::cout << "储蓄账户不存在，按任意键返回上一级" << endl;
                system("pause");
                system("cls");
                goto Mark6;
            }
        }

        else if (c == 2)
        { // 删除信用账户

            std::cout << "请输入信用账户ID" << endl;
            string id;
            std::cin >> id;
            auto it = find_if(credit_accounts.begin(), credit_accounts.end(), [&](CreditAccount &c)
                                { return c.get_account_id() == id; });
            
            if (it != credit_accounts.end())
            {
                Operation tem;
                tem.password_checking(*it);// 调用密码校验函数
                system("cls");
                all_accounts.erase(find(all_accounts.begin(), all_accounts.end(), *it));
                credit_accounts.erase(it);
                std::cout << "信用账户删除成功" << endl;
                system("cls");
                goto Mark1;
            }

            else
            {

                std::cout << "信用账户不存在，按任意键返回上一级" << endl;
                system("pause");
                system("cls");
                goto Mark6;
            }
        }

        else if (c == 3)
        { // 返回上一级
            goto Mark3;
        }

        else if (c == 4)
        { // 退出
            goto Mark2;
        }
    }

    else if (b == 4)
    { // 账户统计
        Operation temp;
        temp.adm_password_checking(); // 调用管理员密码校验函数
        system("cls");
        std::cout << "总账户数:" << all_accounts.size() << endl;
        std::cout << "总账户列表：" << endl;
        for (auto it = all_accounts.begin(); it != all_accounts.end(); it++)
        {
            std::cout << it->get_account_id() << "余额：" << it->get_balance() << endl;
        }
        std::cout << "储蓄账户数:" << saving_accounts.size() << endl;
        std::cout << "储蓄账户列表：" << endl;
        for (auto it = saving_accounts.begin(); it != saving_accounts.end(); it++)
        {
            std::cout << it->get_account_id() << "余额：" << it->get_balance() << endl;
        }
        std::cout << "信用账户数:" << credit_accounts.size() << endl;
        std::cout << "信用账户列表：" << endl;
        for (auto it = credit_accounts.begin(); it != credit_accounts.end(); it++)
        {
            std::cout << it->get_account_id() << "余额：" << it->get_balance() << endl;
        }
        system("pause");
        system("cls");
        cout << "返回菜单(请按1)" << endl;
        cout << "返回上一级(请按2)" << endl;
        cout << "退出(请按3)" << endl;
        int f;
        cin >> f;
        system("cls");

        if (f == 1)
        { // 返回菜单
            goto Mark1;
        }
        else if (f == 2)
        { // 返回上一级
            goto Mark3;
        }
        else if (f == 3)
        { // 退出
            goto Mark2;
        }
    }

    else if (b == 5)
    { // 返回上一级
        goto Mark1;
    }

    else if (b == 6)
    { // 退出
        goto Mark2;
    }
}

else if (a == 2)
{ // 交易操作
Mark7:
    menu6(); // 交易菜单
    int c;
    std::cin >> c;
    system("cls");

    if (c == 1)
    { // 存款

        std::cout << "请输入账户ID" << endl;
        string id;
        std::cin >> id;
        auto it = find_if(all_accounts.begin(), all_accounts.end(), [&](Account &a)
                            { return a.get_account_id() == id; });
        
        if (it != all_accounts.end())
        {
            Operation temp;
            temp.password_checking(*it);// 调用密码校验函数
            system("cls");
            std::cout << "请输入存款金额" << endl;
            double money;
            std::cin >> money;
            Operation op; // 先创建Operation对象，便于调用deposit函数
            op.deposit(*it, money);
            system("pause");
            system("cls");
            goto Mark7;
        }

        else
        {

            std::cout << "账户不存在，按任意键返回上一级" << endl;
            system("pause");
            system("cls");
            goto Mark7;
        }
    }
    else if (c == 2)
    { // 取款

        std::cout << "请输入账户ID" << endl;
        string id;
        std::cin >> id;
        auto it = find_if(all_accounts.begin(), all_accounts.end(), [&](Account &a)
                            { return a.get_account_id() == id; });
        
        if (it != all_accounts.end())
        {
            Operation temp;
            temp.password_checking(*it);// 调用密码校验函数
            system("cls");
            std::cout << "请输入取款金额" << endl;
            double money;
            std::cin >> money;
            Operation op;
            op.withdraw(*it, money);
            system("pause");
            system("cls");
            goto Mark7;
        }

        else
        {

            std::cout << "账户不存在，按任意键返回上一级" << endl;
            system("pause");
            system("cls");
            goto Mark7;
        }
    }
    else if (c == 3)
    { // 转账
        std::cout << "请输入转出账户ID" << endl;
        string from_id;
        std::cin >> from_id;
        auto from_it = find_if(all_accounts.begin(), all_accounts.end(), [&](Account &a)
                                { return a.get_account_id() == from_id; });
        
        if (from_it != all_accounts.end())
        {
            Operation temp;
            temp.password_checking(*from_it);// 调用密码校验函数
            system("cls");
            std::cout << "请输入转入账户ID" << endl;
            string to_id;
            std::cin >> to_id;
            auto to_it = find_if(all_accounts.begin(), all_accounts.end(), [&](Account &a)
                                    { return a.get_account_id() == to_id; });

            if (to_it != all_accounts.end())
            {

                std::cout << "请输入转账金额" << endl;
                double money;
                std::cin >> money;
                Operation op;
                op.transfer(*from_it, *to_it, money);
                system("pause");
                system("cls");
                goto Mark7;
            }

            else
            { 
                std::cout << "转入账户不存在，按任意键返回上一级" << endl;
                system("pause");
                system("cls");
                goto Mark7;
            }
        }

        else
        {
            std::cout << "转出账户不存在，按任意键返回上一级" << endl;
            system("pause");
            system("cls");
            goto Mark7;
        }
    }

    else if (c == 4)
    { // 余额查询

        std::cout << "请输入账户ID" << endl;
        string id;
        std::cin >> id;
        auto it = find_if(all_accounts.begin(), all_accounts.end(), [&](Account &a)
                            { return a.get_account_id() == id; });
        
        if (it != all_accounts.end())
        {
            Operation temp;
            temp.password_checking(*it);// 调用密码校验函数
            system("cls");
            std::cout << "账户余额:" << it->get_balance() << endl;
            std::cout << "返回菜单(请按1)" << endl;
            std::cout << "退出(请按2)" << endl;
            int f;
            std::cin >> f;
            system("cls");

            if (f == 1)
            { // 返回菜单
                goto Mark1;
            }
            else if (f == 2)
            { // 退出
                goto Mark2;
            }
        }

        else
        {

            std::cout << "账户不存在，按任意键返回上一级" << endl;
            system("pause");
            system("cls");
            goto Mark7;
        }
    }

    else if (c == 5)
    { // 返回上一级
        goto Mark1;
    }

    else if (c == 6)
    { // 退出
        goto Mark2;
    }
}

else if (a == 3)
{
    goto Mark2;
}





Mark2:
return 0;

}
//优化日志10.28:
//1.将能封装的功能模块都封装成函数，除了使用goto语句的地方，因为goto语句的锚点只能在函数内使用
//2.完善了密码校验功能，给账户统计模块增加了管理员密码校验功能
//3.强制指定控制台使用 GBK 编码，防止中文乱码(未实现)
