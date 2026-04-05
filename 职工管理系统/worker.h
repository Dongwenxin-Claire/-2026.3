#pragma once
#include<iostream>
using namespace std;
#include<string>

//职工抽象类
class Worker
{
public:

	//新增构造函数，初始化成员变量

	Worker():m_Id(0),m_Name(""),m_DeptId(0)
	{
	}
	//显示个人信息
	virtual void showInfo() = 0;

	//获取岗位名称
	virtual string getDeptName() = 0;
	//职工编号
	int m_Id;

	//职工姓名
	string m_Name;
	//部门编号
	int m_DeptId;




};
