#include <stdio.h>
#include <stdlib.h>
#include "user_info.h"
#include "mgr.h"


int main()
{
	int n;
	//printf("\n会员登陆请按 1，会员注册请按 2，管理员登陆请按 3\n\n");
	//scanf("%d", &n);
	while(1)
	{
		system("clear");

		printf("***主页面***\n\n");
		printf("\n1.会员登陆\n\n2.会员注册\n\n3.管理员登陆\n\n4.退出当前页\n\n");
		printf("请输入：");
		scanf("%d", &n);
		switch(n)
		{
			case 1:
				printf("***欢迎登陆***\n\n\n");
				printf("1.登陆会员账号\n\n2.刷卡入场与离场\n\n");
				printf("请输入：");
				int a;
				scanf("%d", &a);
				switch(a)
				{
					case 1:
						user_show();
						break;
					case 2:
						cika_in_out();
						break;
				}
				break;
			case 2:
				user_add();
				break;
			case 3:
				system("clear");
				mgr_login();
				break;
			case 4:
				break;
		}

		printf("\n退出系统请按 1，继续请按 2\n");
		int c;
		scanf("%d", &c);
		if(c == 1)
			break;
		else if(c == 2)
			continue;	
		
	}

	printf("\n感谢您的使用！\n");
	//user_add();
	//user_show();
	return 0;
}
