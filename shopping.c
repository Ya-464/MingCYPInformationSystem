#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "user_info.h"

#define USER_INFO_FILE "data/user_info.dat"

void print_user_info(const user_info* ui);
int update_user(const user_info* original, const user_info* modified);
int find_user(const char* search, user_info* result);


void cika_in_out()
{
	char search[20];
	user_info orig_ui, mod_ui;

	system("clear");
	printf("***刷卡系统***\n\n\n\n");

	printf("\n请输入会员卡号或手机号：");
	scanf("%s", search);
	while(getchar() != '\n');
	
	if(!find_user(search, &orig_ui))
	{
		printf("\n未找到该会员\n");
		return;
	}

	// 检查该会员是否为次卡会员
	if(orig_ui.mt != cika)
	{
		printf("\n该会员不是次卡会员\n");
		print_user_info(&orig_ui);
		return;
	}

	// 检查该会员是否已注销
	if(orig_ui.delete_state != 0)
	{
		printf("\n该会员已注销！\n");
		return;
	}

	// 检查剩余次数
	if(orig_ui.remain_cnt <= 0)
	{
		printf("\n该次卡会员次数已用完！\n");
		print_user_info(&orig_ui);
		return;
	}

	// 检查是否过期
	time_t now = time(NULL);

	if(now > orig_ui.expire_time)
	{
		printf("\n该会员卡已过期！\n");
		print_user_info(&orig_ui);
		return;
	}

	// 显示当前信息
	printf("\n当前会员信息：");
	print_user_info(&orig_ui);

	// 选择操作
	printf("\n请选择操作：\n");
	printf("1.入场（减少一次次数）\n");
	printf("2.离场（仅查看信息）\n");
	printf("0.取消\n");
	printf("请选择：");

	int cho;
	scanf("%d", &cho);

	while(getchar() != '\n');

	switch(cho)
	{
		case 1:
			mod_ui = orig_ui;
			mod_ui.remain_cnt--;

			if(update_user(&orig_ui, &mod_ui))
			{
				printf("\n入场（刷卡）成功！剩余次数：%d\n", mod_ui.remain_cnt);

				printf("\n更新后的信息：");
				print_user_info(&mod_ui);
			}
			else
			{
				printf("\n更新失败！\n");
			}
			break;
		case 2:
			printf("\n离场操作完成！当前信息：");
			print_user_info(&orig_ui);
			break;
		case 0:
			printf("\n操作已取消！\n");
		default:
			printf("\n无效选择！\n");
	}
	
}
