#include<iostream>
using namespace std;
#include"workerManager.h"
#include<string>
#include"Manager.h"
#include"worker.h"
#include"boss.h"
#include"employee.h"
int main()
{ 
	////测试代码：
	//Worker* worker = NULL;
	//worker = new Employee(1, "张三",1);
	//worker->showInfo();
	//delete worker;

	//worker = new Manager(2,"李四",2);
	//worker->showInfo();
	//delete worker;

	//worker = new boss(3, "东风", 3);
	//worker->showInfo();
	//delete worker;

	//实例化管理者对象
	WorkerManager wm;

	int choice = 0;//用来存储用户的选项

	while (true)
	{
		//调用展示菜单的成员函数
		wm.Show_Menu();

		cout << "请输入您的选择：" << endl;
		cin >> choice;//接受用户的选项

		switch (choice)
		{
		case 0:
			wm.ExitSystem();
				break;
		case 1:
			wm.Add_Emp();
				break;
		case 2:
			wm.show_Emp();
				break;
		case 3:
		/*{
			int ret = wm.isexist(5);
			if (ret != -1)
			{
				cout << "职工存在" << endl;

			}
			else
			{
				cout << "职工不存在" << endl;
			}


		}*/
			wm.del_emp();
				break;
		case 4:
			wm.mod_emp();
				break;
		case 5:
			wm.find_emp();
				break;
		case 6:
			wm.sort_emp();
				break;
		case 7:
			wm.clean_file();
				break;
			

		default:
			system("cls");
			break;
		}
	}

	



system("pause");

return 0;
}