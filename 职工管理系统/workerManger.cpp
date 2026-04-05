#include"workerManager.h"
#include<iostream>
using namespace std;


WorkerManager::WorkerManager()
{
	//文件不存在
	ifstream ifs;
	ifs.open(FILENAME, ios::in);//读文件

	if (!ifs.is_open())
	{
		cout << "文件不存在" << endl;
		//初始化属性
		//初始化记录人数
		this->m_EmpNum = 0;
		//初始化数组指针
		this->m_EmpArray = NULL;
		//初始化文件是否为空
		this->m_fileisempty = true;
		ifs.close();
		return;

	}
	//文件存在数据为空
	char ch;
	ifs >> ch;
	if (ifs.eof())
	{
		cout << "文件为空！" << endl;
		//初始化记录人数
		this->m_EmpNum = 0;
		//初始化数组指针
		this->m_EmpArray = NULL;
		//初始化文件是否为空
		this->m_fileisempty = true;
		ifs.close();
		return;

	}
	//文件存在，并且记录数据
	int num = this->get_EmpNum();
	//cout << "职工人数为 " << num << endl;
	this->m_EmpNum = num;
	//先开辟空间，将文件中的数据，存到数组中
	this->m_EmpArray = new Worker * [this->m_EmpNum];
	this->init_Emp();
	
}
//展示菜单
void WorkerManager::Show_Menu()
{
	cout << "***************************************" << endl;
	cout << "******** 欢迎使用职工管理系统！********" << endl;
	cout << "*********    0.退出管理系统   *********" << endl;
	cout << "*********    1.增加职工信息   *********" << endl;
	cout << "*********    2.显示职工信息   *********" << endl;
	cout << "*********    3.删除离职职工   *********" << endl;
	cout << "*********    4.修改职工信息   *********" << endl;
	cout << "*********    5.查找职工信息   *********" << endl;
	cout << "*********    6.按照编号排序   *********" << endl;
	cout << "*********    7.清空所有文档   *********" << endl;
	cout << "***************************************" << endl;
	cout << endl;




}

//退出系统
void WorkerManager::ExitSystem()
{
	cout << "欢迎下次再使用" << endl;
	system("pause");
	exit(0);//退出程序
}

//添加i职工
void WorkerManager::Add_Emp()
{
	cout << "请输入一下添加人数: " << endl;

	int addNum = 0;//保存用户的数量
	cin >> addNum;
	int newSize = this->m_EmpNum + addNum;
	Worker** newSpace = new Worker * [newSize];
	if (addNum > 0)
	{

		//将原来空间下数据，拷贝到新空间下
		if (this->m_EmpArray != NULL)
		{
			for (int i = 0;i < this->m_EmpNum;i++)
			{
				newSpace[i] = this->m_EmpArray[i];
			}

		}
		for (int i = 0;i < addNum;i++)
		{
			int id;
			string name;
			int dselect;
			cout << "请输入第 " << i + 1 << " 个新职工编号： " << endl;
			cin >> id;
			cout << "请输入第 " << i + 1 << " 个新职工姓名： " << endl;
			cin >> name;
			cout << "请选择该职工岗位：" << endl;
			cout << "1.普通职工" << endl;
			cout << "2.职工经理" << endl;
			cout << "3.总裁" << endl;
			cin >> dselect;

			Worker* worker = NULL;
			switch (dselect)
			{
			case 1:
				worker = new Employee(id, name, 1);
				break;
			case 2:
				worker = new Manager(id, name, 1);
				break;
			case 3:
				worker = new boss(id, name, 1);
				break;
			default:
				break;

			}
			//将创建职工职责，保存到数组中
			newSpace[this->m_EmpNum + i] = worker;
		}


		//释放原有空间
		delete[]this->m_EmpArray;
		//更改新空间指向
		this->m_EmpArray = newSpace;

		this->m_EmpNum = newSize;
		//更新职工不为空标注
		this->m_fileisempty = false;
		cout << "成功添加" << addNum << "名新职工！" << endl;
		this->save();
	}
	else
	{
		cout << "输入数据有错" << endl;
	}
	system("pause");
	system("cls");
}

void WorkerManager::save()
{
	ofstream ofs;
	ofs.open(FILENAME, ios::out);//用输出的方式打开文件，即写文件

	//将每个人的数据写入文件中
	for (int i = 0;i < this->m_EmpNum;i++)
	{
		ofs << this->m_EmpArray[i]->m_Id << " "
			<< this->m_EmpArray[i]->m_Name << " "
			<< this->m_EmpArray[i]->m_DeptId << " " << endl;
	}
	//关闭文件
	ofs.close();
}
//统计文件中人数
int WorkerManager::get_EmpNum()
{
	ifstream ifs;
	ifs.open(FILENAME, ios::in);
	int id;
	string name;
	int dId;
	int num=0;
	while (ifs >> id && ifs >> name && ifs >> dId)
	{
		num++;
	}
	return num;
}
void WorkerManager::init_Emp()
{
	ifstream ifs;
	ifs.open(FILENAME, ios::in);

	int id;
	string name;
	int dId;
	int index = 0;
	while (ifs >> id && ifs >> name && ifs >> dId)
	{
		Worker* worker = NULL;
		if (dId == 1)
		{
			worker = new Employee(id, name, dId);
		}
		else if (dId == 2)
		{
			worker = new Manager(id, name, dId);

		}
		else
		{
			worker = new boss(id, name, dId);
		}
		this->m_EmpArray[index] = worker;
		index++;
	}
	ifs.close();
}

void WorkerManager::show_Emp()
{
	//判断文件是否为空
	if (this->m_fileisempty)
	{
		cout << "文件不存在或者记录为空！" << endl;

	}
	else
	{
		for (int i = 0;i < m_EmpNum;i++)
		{
			//利用多态调用程序接口
			this->m_EmpArray[i]->showInfo();
		}

	}
	//按任意键后清屏
	system("pause");
	system("cls");
}
void WorkerManager::del_emp()
{
	if (this->m_fileisempty)
	{
		cout << "文件不存在或者记录为空！" << endl;
	}
	else
	{
		//按照职工编号删除
		cout << "请输入想要删除的职工编号：" << endl;
		int id = 0;
		cin >> id;

		int index = this->isexist(id);

		if (index != -1)//说明职工存在，并且要删除掉index位置上的职工
		{
			for (int i = index;i < this->m_EmpNum - 1;i++)
			{
				//数据前移
				this->m_EmpArray[i] = this->m_EmpArray[i + 1];
			}
			this->m_EmpNum--;//更新数组中记录人员个数
			//数据同步更新到文件中
			this->save();
			cout << "删除成功！" << endl;
		}
		else
		{
			cout << "删除失败，未找到该职工" << endl;
		}
	}
	//按任意键清屏操作
	system("pause");
	system("cls");
}
int WorkerManager::isexist(int id)
{
	int index = -1;
	for (int i = 0;i < this->m_EmpNum;i++)
	{
		if (this->m_EmpArray[i]->m_Id == id)
		{
			index = i;
			break;
		}
	}
	return index;
}

void WorkerManager::mod_emp()
{
	if (this->m_fileisempty)
	{
		cout << "文件不存在或记录为空！" << endl;

	}
	else
	{
		cout << "请选择修改职工的编号：" << endl;
		int id;
		cin >> id;

		int ret = this->isexist(id);
		if (ret != -1)
		{
			//查找到编号的职工
			delete this->m_EmpArray[ret];
		
			int newId = 0;
			string newName = "";
			int dSelect = 0;
			cout << "查到：" << id << "号职工，请输入新职工号" << endl;
			cin >> newId;
			cout << "请输入新姓名：" << endl;
			cin >> newName;
			cout << "请输入岗位：" << endl;
			cout << "1.普通职工" << endl;
			cout << "2.经理" << endl;
			cout << "3.老板" << endl;
			cin >> dSelect;
			Worker* worker = NULL;
			switch (dSelect)
			{
			case 1:
				worker = new Employee(newId, newName, dSelect);
				break;
			case 2:
				worker = new Manager(newId, newName, dSelect);
				break;
			case 3:
				worker = new boss(newId, newName, dSelect);
				break;
			default:
				break;
			}
			//更新数据到数组中
			this->m_EmpArray[ret] = worker;
			if (this->m_EmpArray[ret] != NULL) 
			{
				cout << "修改成功！" << this->m_EmpArray[ret]->m_DeptId << endl;
				//保存到文件中
				this->save();
			}


		}
		else
		{
			cout << "修改失败，查无此人" << endl;
		}
		system("pause");
		system("cls");
	}
}

void WorkerManager::find_emp()
{
	if (this->m_fileisempty)
	{
		cout << "文件不存在或记录为空！" << endl;

	}
	else
	{
		cout << "请输入查找的方式：" << endl;
		cout << "1.按职工编号查找" << endl;
		cout << "2.按姓名查找" << endl;

		int select = 0;
		cin >> select;

		if (select == 1)
		{
			int id;
			cout << "请输入查找的职工编号：" << endl;
			cin >> id;
			int ret = isexist(id);
			if (ret != -1)
			{
				cout << "查找成功！该职工信息如下：" << endl;
				this->m_EmpArray[ret]->showInfo();
			}
			else
			{
				cout << "查找失败，查无此人" << endl;
			}
		}
		else if(select==2)

		{
			string name;
			cout << "请输入查找的姓名：" << endl;
			cin >> name;
			bool flag = false;
			for (int i = 0;i < m_EmpNum;i++)
			{
				if (m_EmpArray[i]->m_Name == name)
				{
					cout << "查找成功，职工编号为："
						<< m_EmpArray[i]->m_Id
						<< " 号的信息如下：" << endl;
					flag = true;
					this->m_EmpArray[i]->showInfo();
				}
			}
			if (flag == false)
			{
				cout << "查找失败，查无此人" << endl;
			}
		}
		else {
			cout << "输入选项有误" << endl;
		}
	}
	system("pause");
	system("cls");
}
void WorkerManager::sort_emp()
{
	if (this->m_fileisempty)
	{
		cout << "文件不存在或记录为空！" << endl;
		system("pause");
		system("cls");
	}
	else
	{
		cout << "请选择排序方式：" << endl;
		cout << "1.按职工号进行升序" << endl;
		cout << "2.按职工上进行降序" << endl;
		int select = 0;
		cin >> select;

		for (int i = 0;i < m_EmpNum;i++)
		{
			int minorMax = i;
			for (int j = i + 1;j < m_EmpNum;j++)
			{
				if (select == 1)
				{
					if (m_EmpArray[minorMax]->m_Id > m_EmpArray[j]->m_Id)
					{
						minorMax = j;
					}
				}
				else
				{
					if (m_EmpArray[minorMax]->m_Id < m_EmpArray[j]->m_Id)
					{
						minorMax = j;
					}
				}
			}
			if (i != minorMax)
			{
				Worker* temp = m_EmpArray[i];
				m_EmpArray[i] = m_EmpArray[minorMax];
				m_EmpArray[minorMax] = temp;
			}

		}
		cout << "排序成功，排序后结果为：" << endl;
		this->save();
		this->show_Emp();
	}
	system("pause");
	system("cls");
}
void WorkerManager::clean_file()
{
	cout << "确认清空？" << endl;
	cout << "1.确认" << endl;
	cout << "2.返回" << endl;

	int select = 0;
	cin >> select;
	if (select == 1)
	{
		//打开模式ios::trunc如果存在删除文件并重新创建
		ofstream ofs(FILENAME, ios::trunc);
		ofs.close();
		if (this->m_EmpArray != NULL)
		{
			for (int i = 0;i < this->m_EmpNum;i++)
			{
				if (this->m_EmpArray[i] != NULL)
				{
					delete this->m_EmpArray[i];
				}
			}
			this->m_EmpNum = 0;
			delete[]this->m_EmpArray;
			this->m_EmpArray = NULL;
			this->m_fileisempty = true;
		}
		cout << "清空成功！" << endl;
	}
	else
	{
		
	}
	system("pause");
	system("cls");
}
WorkerManager::~WorkerManager()
{
	if (this->m_EmpArray != NULL)
	{
		delete[]this->m_EmpArray;
		this->m_EmpArray = NULL;
	}

}