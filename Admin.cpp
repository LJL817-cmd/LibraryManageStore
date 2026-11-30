#include "Admin.h"

Admin::Admin() : User()// 无参构造函数，初始化列表调用父类User的无参构造
{

}

Admin::Admin(string account, string password, string name)// 带参构造函数，初始化列表调用父类User的带参构造，把账号、密码、姓名传给父类
    : User(account, password, name)
{

}

bool Admin::isAdmin() const// 重写父类的纯虚函数isAdmin，管理员返回true
{
    return true;
}