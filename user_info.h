#ifndef USER_INFO_H
#define USER_INFO_H

#include <time.h>

typedef enum
{
        female = 1,
        male = 2,
        unkonw = 3
} sex;


typedef enum
{
        cika = 1,               // 次卡
        yueka = 2,              // 月卡
        nianka = 3              // 年卡

} user_type;


// 声明会员信息类型
typedef struct
{
        unsigned int uid;       // 会员 ID
        char card_num[11];      // 卡号
        char name[31];          // 姓名
        char phone[12];         // 手机号
        sex s;                  // 性别
	user_type mt;         // 会员类型
        time_t reg_time;        // 注册时间
        int remain_cnt;         // 次卡剩余次数
        time_t expire_time;     // 到期时间
        int delete_state;       // 删除状态，0 表示未删除，1 表示已删除

} user_info;


// 增加用户信息
void user_add(void);


// 删除用户信息
void user_del(void);

// 修改用户信息
void user_change(void);

// 查询用户信息
void user_search(void);


// 显示用户信息
void user_show(void);


// 入场离场
void cika_in_out();

#endif
