#pragma once
#include<iostream>
using namespace std;
#include"worker.h"
#include<string>

//经理类
class Manager :public Worker
{
public:

	//构造函数
	Manager(int Id, string name, int dId);

	//显示个人信息
	virtual void showInfo();

	//获取岗位名称
	virtual string getDeptName();
	
};