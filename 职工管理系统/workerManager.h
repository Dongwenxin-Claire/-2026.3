#pragma once//防止头文件重复包含
#include<iostream>//包含输入输出流头文件
#include<string>
using namespace std;//使用标准命名空间
#include"worker.h"
#include"employee.h"
#include"Manager.h"
#include"boss.h"
#include<fstream>
#define FILENAME "empFile.txt"
class WorkerManager
{
public:
	//构造函数
	WorkerManager();

	//展示菜单
	void Show_Menu();

	//退出系统
	void ExitSystem();

	//记录职工人数
	int m_EmpNum;

	//职工数组指针
	Worker** m_EmpArray;

	//添加职工
	void Add_Emp();

	void save();
	
	//判断文件是否为空标志
	bool m_fileisempty;

	int get_EmpNum();
	
	//初始化员工
	void init_Emp();
	

	//显示职工
	void show_Emp();

	//删除职工
	void del_emp();

	//按照职工编号判断职工是否存在，若存在返回职工所在数组位置，不存在返回-1
	int isexist(int id);

	//修改职工
	void mod_emp();

	//查找职工
	void find_emp();

	//排序职工
	void sort_emp();

	//清空文件
	void clean_file();

	//析构函数
	~WorkerManager();
};