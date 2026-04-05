#include"Manager.h"
#include<iostream>
using namespace std;
#include<string>

//构造函数
Manager::Manager(int Id, string name, int dId)
{
	this->m_Id = Id;
	this->m_Name = name;
	this->m_DeptId = dId;
}

//显示个人信息
void Manager::showInfo()
{
	cout << "职工编号：" << this->m_Id
		<< "\t职工姓名：" << this->m_Name
		<< "\t岗位:" << this->getDeptName();
	cout << "\t岗位职责：完成老板交给的任务,并下发给员工" << endl;
}

//获取岗位名称
string Manager::getDeptName()
{
	return string("经理");
}