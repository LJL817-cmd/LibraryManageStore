#pragma once
#include "User.h"

class Admin : public User//公有继承User类，Admin类是User类的子类
{
public:
    Admin();//无参构造函数
    Admin(string account, string password, string name);//带账号，密码，姓名的有参构造，用来初始化管理员对象

    //管理员权限标记
    bool isAdmin() const;//常量成员函数，返回 true，用来标记这个用户是管理员，const代表调用这个函数不会修改对象数据
};