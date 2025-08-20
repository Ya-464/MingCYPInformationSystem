#ifndef MGR_H
#define MGR_H


typedef struct
{
	char mgr_name[31];	// 管理员姓名
	char mgr_id[11];	// 管理员 ID
	char mgr_key[7];	// 管理员密码
} manager_info;

void mgr_login();
#endif
