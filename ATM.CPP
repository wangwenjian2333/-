#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<time.h>
#include<conio.h>
#include "shared_utils.h"

int Y;
int language()
{
	int m;
	scanf("%d",&m);
	getchar();
	return m ? 1 : 0;
}

struct Account
{
	char name[100];//姓名
	char username[100];//账户
	char password[100];//密码
	char idCard[100];//身份证
	char phone[100];//电话号码
	float money;

	struct Account *next;
};

typedef struct Account Account;

Account *head = NULL;
Account *tail = NULL;

void addNode(Account *node)
{
	LINKED_LIST_APPEND(head, tail, node);
}

struct TransactionRecord   //交易记录
{
	char username[100];
	time_t timestamp;//时间戳
	char type[20];//交易类型
	float amount;//数额
	float money;//当前余额

	struct TransactionRecord * next;
};
typedef struct TransactionRecord TR;

TR * trHead = NULL;
TR * trTail = NULL;

void addNodeTR(TR *oNode)
{
	LINKED_LIST_APPEND(trHead, trTail, oNode);
}

void recordTransaction(const char *username, const char *type, float amount, float balance)
{
	TR *newNode = (TR *)malloc(sizeof(TR));
	strcpy(newNode->username, username);
	strcpy(newNode->type, type);
	newNode->amount = amount;
	newNode->timestamp = time(NULL);
	newNode->money = balance;
	addNodeTR(newNode);
}

Account *findAccountByUsername(const char *username)
{
	Account *curP = head;
	while (curP != NULL)
	{
		if (strcmp(curP->username, username) == 0)
			return curP;
		curP = curP->next;
	}
	return NULL;
}

void getpasswd(Account* pa)
{
	char c;
	int i = 0;
	while ((c = getch()) != '\r')
	{
		if (c == '\b')
		{
			pa->password[--i] = NULL;
			printf("\b \b");
		}
		else
		{
			pa->password[i] = c;
			putchar('*');
			i++;
		}
	}
	pa->password[i]='\0';
	bilingual_msg(Y, "\n---输入成功，回车继续---", "\n---Enter successfully, press Enter to continue---");
}

int init()
{
	FILE* fp = fopen("C:\\Users\\Administrator\\Desktop\\atm.account\\atm.txt", "r");
	FILE* fp2=fopen("C:\\Users\\Administrator\\Desktop\\atm.account\\transation_record.txt", "r");
	if ((fp == NULL)&&(fp2==NULL))
	{
		return 0;
	}

	else {
				while (!feof(fp))//将文件里的数据写到结构体数组中
				{
					Account * newNodeP = (Account *)malloc(sizeof(Account));
					fscanf(fp, "%s %s %s %s %s %f\n", newNodeP->name, newNodeP->username, newNodeP->password, newNodeP->idCard, newNodeP->phone, &newNodeP->money);

					addNode(newNodeP);
				}
				while (!feof(fp2))
				{
					TR * newNodeTr=(TR *)malloc(sizeof(TR));
					fscanf(fp2, "%s %ld %s %f %f\n", newNodeTr->username, &newNodeTr->timestamp, newNodeTr->type, &newNodeTr->amount,&newNodeTr->money);

					addNodeTR(newNodeTr);
				}
				fclose(fp);
				fclose(fp2);
				return 1;
		}
}


void printLinkedList()//输出链表里的数据
{
	Account *curP = head;
	TR* curP1 = trHead;
	while (curP != NULL)
	{
		if (Y)
			printf("姓名:%-10s账号:%-10s密码:%-10s身份证:%-25s电话:%-12s余额:%f\n"
				, curP->name, curP->username, curP->password, curP->idCard, curP->phone, curP->money);
		else
			printf("name:%-10s ID:%-10s password:%-10s identity card:%-25s phone:%-12s balance:%f\n"
				, curP->name, curP->username, curP->password, curP->idCard, curP->phone, curP->money);

		curP = curP->next;
	}
	while (curP1 != NULL)
	{
		if (Y)
			printf("账号：%s\t时间：%ld\t交易类型：%s\t交易金额：%f\t剩余金额：%f\n", curP1->username, curP1->timestamp, curP1->type, curP1->amount,curP1->money);
		else
			printf("ID：%s\t time：%ld\t trade type：%s\t transaction amount：%f\t balance：%f\n", curP1->username, curP1->timestamp, curP1->type, curP1->amount,curP1->money);

		curP1 = curP1->next;
	}
}

void exitFunction()//将链表里的数据写到atm.txt文件中
{
	FILE* fp = fopen("C:\\Users\\Administrator\\Desktop\\atm.account\\atm.txt", "w");
	Account * curP = head;
	while (curP != NULL)
	{
		fprintf(fp, "%s\t%s\t%s\t%s\t%s\t%f\n", curP->name, curP->username, curP->password, curP->idCard, curP->phone, curP->money);
		curP = curP->next;
	}
	fclose(fp);
}

void saveTransactionRecord()//交易记录存储到文件transation_record.txt中
{
	FILE* fP = fopen("C:\\Users\\Administrator\\Desktop\\atm.account\\transation_record.txt", "w");
	TR* curP = trHead;
	while (curP != NULL)
	{
		fprintf(fP, "%s\t%ld\t%s\t%f\t%f\n", curP->username, curP->timestamp, curP->type, curP->amount,curP->money);
		curP = curP->next;
	}
	fclose(fP);
}



void signUp()//开户
{
	Account * newNodeP = (Account *)malloc(sizeof(Account));

	bilingual_msg(Y, "请输入姓名:\n", "Please enter your name:\n");
	scanf("%s", newNodeP->name);

	bilingual_msg(Y, "请输入帐号:\n", "Please enter the account number:\n");
	scanf("%s", newNodeP->username);

	bilingual_msg(Y, "请输入密码:\n", "enter your PIN:\n");
	scanf("%s", newNodeP->password);

	bilingual_msg(Y, "请输入身份证号码:\n", "please enter your ID number:\n");
	scanf("%s", newNodeP->idCard);

	bilingual_msg(Y, "请输入电话号码:\n", "Please enter your phone number:\n");
	scanf("%s", newNodeP->phone);
	getchar();

	newNodeP->money = 0.0f;
	addNode(newNodeP);

	bilingual_msg(Y, "创建成功！\n", "for user admin！\n");

	system("pause");
}
Account * curAccount = NULL;//指向当前登录账户的指针
int findAccount(Account a)//判断登陆账户是否存在
{
	Account *found = findAccountByUsername(a.username);
	if (found != NULL && strcmp(found->password, a.password) == 0)
	{
		curAccount = found;
		return 1;
	}
	return 0;
}

void updatePassword()//密码修改函数
{
	bilingual_msg(Y, "请输入旧密码:\n", "Please importation of old passwords:\n");
	char oldPassword[100] = { '\0' };
	scanf("%s", oldPassword);
	if (strcmp(oldPassword, curAccount->password) == 0)
	{
		bilingual_msg(Y, "请输入新密码：\n", "please enter new password：\n");
		scanf("%s", curAccount->password);
		bilingual_msg(Y, "修改成功！\n", "modify successfully！\n");
	}
	else
	{
		bilingual_msg(Y, "旧密码输入错误，拒绝修改！\n", "The old password is incorrect and cannot be changed！\n");
	}
}

void homePage()
{
	system("cls");
	updatePassword();
}



void saveMoney()//存款函数
{
	float money;
	bilingual_msg(Y, "请输入存钱金额：", "Please enter the deposit amount：");
	scanf("%f", &money);
	getchar();
	curAccount->money += money;
	bilingual_msg(Y, "存款成功！\n", "Deposit successfully！\n");

	exitFunction();//保存数据（Account）
	recordTransaction(curAccount->username, "存款/收入", money, curAccount->money);
	saveTransactionRecord();//保存数据（TR）
}

void drawMoney()//取款函数
{
	bilingual_msg(Y, "请输入取款金额:", "Please enter the withdrawal amount:");

	float money;
	scanf("%f", &money);
	getchar();

	if (money>curAccount->money)
	{
		bilingual_msg(Y, "---金额不足！---", "---insufficient fund！---");
	}
	else
	{
		curAccount->money = curAccount->money - money;
		bilingual_msg(Y, "---取款成功！---\n", "---Withdrawals success！---\n");

		exitFunction();   //保存数据（Account）
		recordTransaction(curAccount->username, "取款/支出", money, curAccount->money);
		saveTransactionRecord();//保存数据（TR）
	}
}

Account * findOtherAccount(char otherUsername[])
{
	return findAccountByUsername(otherUsername);
}


void transfer()
{
	bilingual_msg(Y, "请输入对方账户：", "Please enter your account：");
	char otherUsername[100];
	scanf("%s", otherUsername);
	Account * otherAccont = findOtherAccount(otherUsername);
	if (otherAccont == NULL)
	{
		bilingual_msg(Y, "账户不存在！\n", "Account does not exist！\n");
	}
	else
	{
		while(1)
		{
			bilingual_msg(Y, "请输入转账金额：", "Please enter the transfer amount：");

			int money;
			scanf("%d", &money);
			getchar();

			if(money>curAccount->money)
			{
				bilingual_msg(Y, "当前账户余额不足！\n", "The current account balance is insufficient！\n");
			}
			else
			{

				//当前账户余额变化：减少
				curAccount->money = curAccount->money - money;
				//对方账户余额变化：增加
				otherAccont->money = otherAccont->money + money;

				bilingual_msg(Y, "转账成功！\n", "Transfer success！\n");

				exitFunction();//保存数据（Account）
				recordTransaction(curAccount->username, "转账/转入", money, curAccount->money);
				recordTransaction(otherAccont->username, "转账/转出", money, otherAccont->money);
				saveTransactionRecord();//保存数据（TR）
				break;
			}
		}

	}


}



void signIn() //登录函数
{
	for (int i = 0; i<3;i++)
	{

		Account a;
		bilingual_msg(Y, "---欢迎登录---\n", "---Welcome to Log on---\n");
		bilingual_msg(Y, "请输入账号：", "Please enter mail account username：");
		scanf("%s", a.username);
		getchar();

		bilingual_msg(Y, "请输入密码：", "enter your PIN：");

		getpasswd(&a);
		getchar();
		while (1)
		{
			if (findAccount(a))
			{
				if (Y)
				{
				printf("-----欢迎登录！-----\n");
				printf("---【1】修改密码---\n");
				printf("---【2】需要取款---\n");
				printf("---【3】需要存款---\n");
				printf("---【4】需要转账---\n");
				printf("---【5】退出登录---\n");
				}
				else
				{
				printf("---login successfully！---\n");
				printf("---【1】change password---\n");
				printf("---【2】Need to withdraw money---\n");
				printf("---【3】liquid funds---\n");
				printf("---【4】Need to transfer---\n");
				printf("---【5】Logout---\n");
				}

				int iIint;
				scanf("%d", &iIint);
				getchar();
				if (iIint == 1)
				{
					homePage();  //修改密码
				}
				else if (iIint == 2)
				{
					drawMoney(); //取款
				}
				else if (iIint == 3)
				{
					saveMoney(); //存款
				}
				else if (iIint == 4)
				{
					transfer();//转账
				}
				else if (iIint == 5)
				{
					system("cls"); return;
				}
			}
			else
			{
				bilingual_msg(Y, "---登录失败!---\n", "---Logon failed!---\n");
				break;
			}
		}

	}

}

int main()
{
	system("color 5");
	printf("------------------------------------------\n");
	printf("------------------欢迎使用----------------\n");
	printf("------------------------------------------\n");
	printf("/////////////【0】英文(English)///////////\n");
	printf("------------------------------------------\n");
	printf("/////////////【1】中文(Chinese)///////////\n");
	printf("------------------------------------------\n");
	Y=language();
	system("cls");
	int q = init();
	if (q == 0)
	{
		if (Y) system("color 12");
		bilingual_msg(Y, "----------加载失败！----------\n", "---Load Fail！---\n");
	}
	else
	{
		if (Y) system("color 14");
		bilingual_msg(Y, "----------加载成功！----------\n", "---onload Function！---\n");
	}

	char c;
	while (1)
	{
		if (Y)
		{
			printf("\n");
			printf("------<请选择办理业务>------\n");
			printf("\n");
			printf("---------【1】开户---------\n");
			printf("---------【2】登录---------\n");
			printf("---------【3】退出---------\n");
		}
		else
		{
			printf("\n");
			printf("-----<Please choose to do business>-----\n");
			printf("\n");
			printf("------【1】open an account-----\n");
			printf("------【2】Login---------------\n");
			printf("------【3】exit----------------\n");
		}
		scanf("%c", &c);
		getchar();

		switch (c)
		{
			case '1':signUp(); break;
			case '2':signIn(); break;
			case '3':
			{
				printLinkedList();
				saveTransactionRecord();
				exitFunction();
				system("pause");
				exit(NULL);
			}
		}
	}

	return 0;
}
