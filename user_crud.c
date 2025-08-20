#include <stdio.h>
#include <time.h>
#include <string.h>
#include <stdlib.h>
#include "user_info.h"
#include "common.h"

#define USER_INFO_FILE "data/user_info.dat"
#define USER_ID_BASE 100001

void print_user_info(const user_info* ui);
int find_user(const char* search, user_info* result);
int update_user(const user_info* original, const user_info* modified);
user_type get_user_type_input();
void get_mod(user_info* ui);



// 获取新 ID
static unsigned int get_new_uid(void)
{
	user_info ui;
	unsigned int uid;
	FILE* fp = fopen(USER_INFO_FILE,"rb");

	if(fp == NULL)
	{
		return USER_ID_BASE;
	}

	fseek(fp, -sizeof(ui), SEEK_END);

	if(fread(&ui, sizeof(ui), 1, fp) == 1)
	{
		uid = ui.uid + 1;
	}
	else
	{
		uid = USER_ID_BASE;
	}

	fclose(fp);

	return uid;
}


// 增加用户信息
void user_add()
{
	user_info ui;

	char phone[12] = {0};
	char card_num[11] = {0};
	
	system("clear");

	printf("\n***会员注册页面***\n");

	printf("请按照提示输入您的信息：\n");
	printf("\n卡号：");
	scanf("%10s", card_num);
	FILE* fp_check1 = fopen(USER_INFO_FILE, "rb");	
	if(fp_check1 == NULL)
	{
		strcpy(ui.card_num, card_num);
	}
	else
	{
		while(1)
		{
			if(strlen(card_num) != 10)
			{
				printf("\n卡号输入错误，请重新输入！");
				printf("\n卡号:");
				scanf("%10s", card_num);
				continue;
			}
			int exists = 0; // 标记是否找到重复手机号
			rewind(fp_check1); // 重置文件指针到开头

			user_info tmp;
			while(fread(&tmp, sizeof(tmp), 1, fp_check1) == 1)
			{
				if(strcmp(tmp.card_num, card_num) == 0)
				{
					exists = 1;
					break;
				}
			}

			if(exists)
			{
				printf("\n卡号已存在，请重新输入！\n");
				printf("卡号：");
				scanf("%10s", card_num);
			} else
			{
				strcpy(ui.card_num, card_num);
				break; // 验证通过，退出循环
			}

		}
		fclose(fp_check1);
	}
	printf("\n姓名：");
	scanf("%s", ui.name);
	printf("\n手机号：");
	scanf("%11s", phone);
	FILE* fp_check = fopen(USER_INFO_FILE, "rb");
	if(fp_check == NULL)
	{
		strcpy(ui.phone, phone);
	}
	else
	{
		while(1)
		{
			if(strlen(phone) != 11)
			{
				printf("\n手机号输入错误，请重新输入！");
				printf("\n手机号:");
				scanf("%11s", phone);
				continue;
			}
			int exists = 0; // 标记是否找到重复手机号
			rewind(fp_check); // 重置文件指针到开头
	
			user_info tmp;
			while(fread(&tmp, sizeof(tmp), 1, fp_check) == 1)
			{
				if(strcmp(tmp.phone, phone) == 0)
				{
					exists = 1;
					break;
				}
			}

			if(exists)
			{
				printf("\n手机号已存在，请重新输入！\n");
				printf("手机号：");
				scanf("%11s", phone);
			} else
			{
				strcpy(ui.phone, phone);
				break; // 验证通过，退出循环
			}

		}
		fclose(fp_check);
	}
	printf("\n性别（1-女，2-男）：");
	scanf("%d", (int*)&ui.s);
	printf("\n会员类别（1-次卡，2-月卡，3-年卡）：");
	scanf("%d", (int*)&ui.mt);
	if(ui.mt == cika)
	{
		printf("\n剩余次数为：");
		scanf("%d", &ui.remain_cnt);
	}

	ui.reg_time = time(NULL);

	if(ui.mt == yueka)
	{
		ui.expire_time = ui.reg_time + 30 * 24 * 60 * 60;
	}

	else
	{
		ui.expire_time = ui.reg_time + 365 * 24 * 60 * 60;
	}

	ui.uid = get_new_uid();

	ui.delete_state = 0;

	FILE* fp = fopen(USER_INFO_FILE, "ab");	
	if(fp == NULL)
	{
		perror("\n注册失败！\n");
		return;
	}

	if(fwrite(&ui, sizeof(ui), 1, fp) != 1)
	{
		perror("\n写入文件失败！\n");
	}
	else
	{
		printf("会员注册成功！\n");
	}

	fclose(fp);

}


void user_show(void)
{
        user_info ui;
        char card_num[12];
	int a;
        printf("\n会员请刷卡：\n");
        scanf("%s", card_num);
	getchar();

	system("clear");

        FILE* fp = fopen(USER_INFO_FILE, "r+");
	if(fp == NULL)
	{
		printf("\n会员未注册！注册请按 1，退出请按 2\n");
		switch(a)
		{
			case 1:
				user_add();
				break;
			case 2:
				break;
		}
	}

	while(fread(&ui, sizeof(ui), 1, fp) == 1)
	{
		if(strcmp(ui.card_num, card_num) == 0)
			break;
	}

	if(feof(fp))
	{
		printf("\n会员未注册！注册请按 1，退出当前页请按 2\n");
		scanf("%d", &a);
                switch(a)
                {
                        case 1:
                                user_add();
                                break;
                        case 2:
                                break;
                }

	}
	else
	{
		if(ui.delete_state == 1)
		{
			printf("该会员已注销！请联系管理员处理！\n");
		}
		else
		{
			system("clear");
			printf("\n***会员信息页***\n\n");

			printf("会员您好，您的信息如下：\n");
			
			print_user_info(&ui);	
		}
	}

	fclose(fp);

	press_any_key();
}



// 删除用户信息
void user_del()
{
	char num[50];
        user_info ui;


	system("clear");
	printf("***删除会员界面***\n\n\n");

        printf("请输入要注销的会员的卡号/会员ID/手机号：");
        scanf("%s", num);
        getchar();

        FILE* fp = fopen(USER_INFO_FILE, "r+");

        while(fread(&ui, sizeof(ui), 1, fp) == 1)
        {
                if(strcmp(num, ui.card_num) == 0 || strcmp(num, ui.phone) == 0 || atol(num) == ui.uid)
                {
                        break;
                }
        }

        if(feof(fp))
        {
                printf("\n不存在此会员，注销失败！\n");
        }
        else
        {
                char select;

                printf("\n要注销的会员信息如下：\n");
                print_user_info(&ui);

                printf("\n是否确定要注销此会员(Y/N):");

                select = getchar();

                if(select == 'Y' || select == 'y')
                {
                        ui.delete_state = 1;

                        fseek(fp, -sizeof(ui), SEEK_CUR);

                        fwrite(&ui, sizeof(ui), 1, fp);

                        printf("\n会员已注销！\n");
                }
        }

        fclose(fp);
	
}


// 修改用户信息
void user_change()
{
	char num[50];
        user_info orig, mod;

        system("clear");
        printf("***修改会员信息界面***\n\n\n");

        printf("请输入要修改的会员的卡号/会员ID/手机号：");
        scanf("%s", num);

	int c;
        while((c = getchar()) != '\n' && c != EOF);
	if(!find_user(num, &orig))
	{
		printf("未找到该会员！\n");

		printf("按任意键继续...");
		getchar();
		return;
	}
	printf("\n找到会员：");
	print_user_info(&orig);
	
	mod = orig;
	get_mod(&mod);

	while((c = getchar()) != '\n' && c != EOF);

	printf("\n确认修改以下信息吗？");
	printf("\n原信息：");
	print_user_info(&orig);
	printf("\n新信息：");
	print_user_info(&mod);

	printf("\n\n确认修改？(y/n)：");

	fflush(stdout);		// 确保立即输出

	char con;
        scanf(" %c", &con);	// 空格，跳过空白字符
	while((c = getchar()) != '\n' && c != EOF);	// 清空缓冲区

	if(con == 'y' || con == 'Y')
	{
		if(update_user(&orig, &mod))
		{
			printf("会员信息修改成功！\n");
		}
		else
		{
			printf("更新失败！\n");
		}
	}
	else
	{
		printf("已取消修改\n");
	}
	
	printf("按任意键继续...");
	getchar();
}


// 管理员权限
// 查询用户信息
void user_search()
{
	user_info ui;
	int n;
	char search[20];
	int found = 0;
	
	FILE* fp = fopen(USER_INFO_FILE, "rb");

	if(fp == NULL)
	{
		printf("无法打开用户信息文件！\n");
		return;
	}
	
	system("clear");

	printf("***查询页面***\n\n\n");
	printf("请选择查询方式：\n1.ID号\n2.手机号\n3.卡号\n");
	scanf("%d", &n);

	while(getchar() != '\n');

	switch(n)
	{
		case 1:
			printf("\n请输入ID号：");
			scanf("%s", search);
			while(getchar() != '\n');
			long search_id = atol(search);

			rewind(fp);

			while(fread(&ui, sizeof(ui), 1, fp) == 1)
			{
				if(ui.uid == search_id)
				{
					print_user_info(&ui);
					found = 1;
					break;
				}
			}
			break;
		case 2:
			printf("\n请输入手机号：");
			scanf("%s", search);
			while(getchar() != '\n');

			rewind(fp);
			while(fread(&ui, sizeof(ui), 1, fp) == 1)
			{
				if(strcmp(ui.phone, search) == 0)
				{
					print_user_info(&ui);
					found = 1;
					break;
				}
			}
			break;	
		case 3:
			printf("\n请输入卡号：");
			scanf("%s", search);
			while(getchar() != '\n');

			rewind(fp);
			while(fread(&ui, sizeof(ui), 1, fp) == 1)
			{
				if(strcmp(ui.card_num, search) == 0)
				{
					print_user_info(&ui);
					found = 1;
					break;
				}
			}
			break;
		default:
			printf("无效选择！\n");
	}
	if(!found)
	{
		printf("\n未找到匹配的会员信息！\n");

		printf("\n是否重新查询？（1-是，其他-返回）：");
		int cho;
		scanf("%d", &cho);

		if(cho == 1)
		{
			fclose(fp);
			user_search();
			return;
		}
	}
	fclose(fp);
}



// 输入会员信息
void print_user_info(const user_info* ui)
{
	printf("\nID：%u\n", ui->uid);
	printf("卡号：%s\n", ui->card_num);
	printf("姓名：%s\n", ui->name);
	printf("手机号：%s\n", ui->phone);
	printf("性别：%s\n", ui->s == female ? "女" : "男");
	printf("会员类型：");

	if(ui->mt == cika)
	{
		printf("次卡\n剩余次数：%d\n", ui->remain_cnt);
	}
	else if(ui->mt == yueka)
	{
		printf("月卡\n");
	}
	else if(ui->mt == nianka)
	{
		printf("年卡\n");
	}

	struct tm* dt;
	dt = localtime(&ui->reg_time);
	printf("\n注册时间：%d年%d月%d日 %02d:%02d\n", dt->tm_year + 1900, dt->tm_mon + 1, dt->tm_mday, dt->tm_hour, dt->tm_min);

	dt = localtime(&ui->expire_time);
	printf("\n到期时间：%d年%d月%d日 %02d:%02d\n\n\n", dt->tm_year + 1900, dt->tm_mon + 1, dt->tm_mday, dt->tm_hour, dt->tm_min);
	
}


// 查找会员信息
int find_user(const char* search, user_info* result)
{
	FILE* fp = fopen(USER_INFO_FILE, "rb");
	if(fp == NULL) return 0;
	user_info current;
	int found = 0;
	while(fread(&current, sizeof(user_info), 1, fp) == 1)
	{
		if(strcmp(current.card_num, search) == 0 || strcmp(current.phone, search) == 0)
		{
			*result = current;
			found = 1;
			break;
		}
	}
	fclose(fp);
	return found;
}


// 更新会员信息
int update_user(const user_info* original, const user_info* modified)
{
	FILE* fp_orig = fopen(USER_INFO_FILE, "rb");
	FILE* fp_temp = fopen("temp.dat", "wb");
	if(fp_orig == NULL || fp_temp == NULL)
	{
		if(fp_orig) fclose(fp_orig);
		if(fp_temp) fclose(fp_temp);
		return 0;
	}
	
	user_info ui;
	int success = 0;

	while(fread(&ui, sizeof(user_info), 1, fp_orig) == 1)
	{
		if(strcmp(ui.card_num, original->card_num) == 0)
		{
			fwrite(modified, sizeof(user_info), 1, fp_temp);
			success = 1;
		}
		else
		{
			fwrite(&ui, sizeof(user_info), 1, fp_temp);
		}
	}

	fclose(fp_orig);
	fclose(fp_temp);

	if(success)
	{
		remove(USER_INFO_FILE);
		rename("temp.dat", USER_INFO_FILE);
	}
	else
	{
		remove("temp.dat");
	}
	return success;
}


// 获取会员类型输入
user_type get_user_type_input()
{
	int type;
	while(1)
	{
		printf("\n会员类型（1-次卡，2-月卡，3-年卡）：");
		scanf("%d", &type);
		while(getchar() != '\n');

		if(type >= 1 && type <= 3)
		{
			return (user_type)type;
		}
		printf("无效的会员类型！请重新输入！\n");
	}
}


// 获取修改输入
void get_mod(user_info* ui)
{
	int cho;
	char input[50];

	printf("请选择要修改的信息：\n\n");

	printf("修改手机号请输入 1\n修改会员类型请输入 2\n");

	while(1)
	{
		printf("请输入：");
		scanf("%d", &cho);

		while(getchar() != '\n');
		switch(cho)
		{
			case 1:
				printf("当前手机号：%s\n\n新手机号：", ui->phone);
				scanf("%s", input);

				strcpy(ui->phone, input);
				break;
			case 2:
				{
					printf("当前会员类型：");
					switch(ui->mt)
					{
						case 1:
							printf("次卡\n");
							break;
						case 2:
							printf("月卡\n");
							break;
						case 3:
							printf("年卡\n");
							break;
					}
					user_type new_type = get_user_type_input();
					if(new_type != ui->mt)
					{
						ui->mt = new_type;
						time_t now = time(NULL);
						ui->reg_time = now;

						if(ui->mt == 1)
						{
							printf("请输入剩余次数：");
							scanf("%d", &ui->remain_cnt);

							while(getchar() != '\n');
							ui->expire_time = now + 365 * 24 * 60 * 60;
						}
						else if(ui->mt == 2)
						{
							ui->expire_time = now + 30 * 24 * 60 * 60;
							ui->remain_cnt = 0;
						}
						else
						{
							ui->expire_time = now + 365 * 24 * 60 * 60;
							ui->remain_cnt = 0;
						}
					}
					break;
				}
			default:
				printf("无效选择！\n");
		}
		printf("\n当前修改后的信息：");
		print_user_info(ui);
		getchar();
		break;
	}

}
