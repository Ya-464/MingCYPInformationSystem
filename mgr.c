#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "mgr.h"
#include "user_info.h"

void mgr_login()
{
	manager_info mi;

	strcpy(mi.mgr_name, "管理员");
	strcpy(mi.mgr_id, "0000999999");
	strcpy(mi.mgr_key, "123456");

	char mgr_id[11];
	char mgr_key[7];
	printf("***管理员登陆界面***\n\n\n");
	printf("\n欢迎管理员登陆!\n\n");

	while(1)
	{
		printf("请输入您的ID号：");

		scanf("%s", mgr_id);
		if(strcmp(mgr_id, mi.mgr_id) != 0)
		{
			printf("输入错误！请重新输入！\n\n");
		}
		else
		{
			break;
		}
	}
	while(1)
	{
		printf("\n请输入您的密码：");
		scanf("%s", mgr_key);
		if(strcmp(mgr_key, mi.mgr_key) != 0)
		{
			printf("输入错误！请重新输入！\n\n");
		}
		else
		{
			break;
		}
	}
	printf("\n\n登陆成功！\n\n\n");
	system("clear");
	printf("***管理员界面***\n\n\n");
	printf("1.查询会员信息\n\n2.删除会员信息\n\n3.修改会员信息\n\n");
	int a;
	scanf("%d", &a);
	if(a == 1) user_search();
	else if(a == 2) user_del();
	else if(a == 3) user_change();

}
