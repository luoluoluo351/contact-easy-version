#define _CRT_SECURE_NO_WARNINGS

#include "contact.h"

//静态版本
//void InitialCon(Contact* pc)
//{
//	memset(pc->data, 0, sizeof(pc->data));//string.h
//	pc->count = 0;
//}

//动态版本
int InitialCon(Contact* pc)
{
	pc->data=(PeoInfo*)calloc(INIT_CP,sizeof(PeoInfo));//每次申请后需要指针记录 
	if (pc->data == NULL)
	{
		printf("%s", strerror(errno));
		return 1;
	}
	pc->count = 0;
	pc->capacity = INIT_CP;
	return 0;
}

//静态版本
//void AddContact(Contact* pc)
//{
//	assert(pc);
//	if (pc->count == MAX)
//	{
//		printf("通讯录已满，无法添加");
//		return;
//	}
//	printf("请输入姓名\n");	
//	scanf("%s", pc->data[pc->count].name);
//	printf("请输入性别\n");
//	scanf("%s", pc->data[pc->count].gender);
//	printf("请输入电话\n");
//	scanf("%s", pc->data[pc->count].tele);
//	printf("请输入年龄\n");
//	scanf("%d", &(pc->data[pc->count].age));//&位置
//	printf("请输入地址\n");
//	scanf("%s", pc->data[pc->count].addr);
//	printf("添加成功\n");
//	pc->count++;
//}

//动态版本

static void AddCapacity(Contact* pc)
{
	assert(pc);
	if (pc->count == pc->capacity)
	{
		PeoInfo* ptr = (PeoInfo*)realloc(pc->data, (pc->capacity + INC_CP) * sizeof(PeoInfo));//注意增容数量
		if (ptr == NULL)
		{
			printf("%s", strerror(errno));
			return;
		}
		pc->capacity += INC_CP;
		pc->data = ptr;//避免野指针（连续追加空间不足的情况）
		printf("增容成功，当前容量%d\n", pc->capacity);
		return;
	}
}
void AddContact(Contact* pc)
{
	AddCapacity(pc);
	printf("请输入姓名\n");
	scanf("%s", pc->data[pc->count].name);
	printf("请输入性别\n");
	scanf("%s", pc->data[pc->count].gender);
	printf("请输入电话\n");
	scanf("%s", pc->data[pc->count].tele);
	printf("请输入年龄\n");
	scanf("%d", &(pc->data[pc->count].age));//&位置
	printf("请输入地址\n");
	scanf("%s", pc->data[pc->count].addr);
	printf("添加成功\n");
	pc->count++;
}

void ContactShow(const Contact* pc)
{
	assert(pc);
	int i = 0;
	for (i = 0; i < pc->count; i++)
	{
		printf("%20s\t %5s\t %12s\t %5s\t %30s\n", "姓名", "性别","电话", "年龄", "地址");
		printf("%20s\t %5s\t %12s\t %5d\t %30s\n", pc->data[i].name, pc->data[i].gender,pc->data[i].tele, pc->data[i].age, pc->data[i].addr);
	}
}

static FindByName(Contact* pc, char name[])//static能使全局变量和函数只能在源文件中使用，无法extern函数
{
	int i = 0;
	for (i = 0; i < pc->count; i++)
	{
		if (0 == strcmp(pc->data[i].name, name))
		{
			return i;
		}

	}
	return -1;
}

void DelContact(Contact* pc)
{
	assert(pc);
	char name[20] = { 0 };
	printf("请输入删除联系人姓名\n");
	scanf("%s", name);
	int pos=FindByName(pc, name);
	if (-1 == pos)
	{
		printf("联系人未找到\n");
	}
	else
	{
		int i = 0;
		for (i = pos; i < pc->count - 1; i++)
		{
			pc->data[i] = pc->data[i + 1];
		}
		pc->count--;//删除最后一个无需覆盖，因为访问不到了。下次增加直接覆盖
		printf("删除成功\n");
	}
	
}

void SearchContact(Contact* pc)
{
	assert(pc);
	char name[20] = { 0 };
	printf("请输入查找联系人姓名\n");
	scanf("%s", name);
	int pos = FindByName(pc, name);
	if (-1 == pos)
	{
		printf("联系人未找到\n");
	}
	else
	{
		printf("%20s\t %5s\t %12s\t %5s\t %30s\n", "姓名", "性别", "电话", "年龄", "地址");
		printf("%20s\t %5s\t %12s\t %5d\t %30s\n", pc->data[pos].name, pc->data[pos].gender, pc->data[pos].tele, pc->data[pos].age, pc->data[pos].addr);
	}
}

void ModifyContact(Contact* pc)
{
	assert(pc);
	char name[20] = { 0 };
	printf("请输入修改联系人姓名\n");
	scanf("%s", name);
	int pos = FindByName(pc, name);
	if (-1 == pos)
	{
		printf("联系人未找到\n");
	}
	else
	{
		printf("请输入姓名\n");
		scanf("%s", pc->data[pos].name);
		printf("请输入性别\n");
		scanf("%s", pc->data[pos].gender);
		printf("请输入电话\n");
		scanf("%s", pc->data[pos].tele);
		printf("请输入年龄\n");
		scanf("%d", &(pc->data[pos].age));//&位置
		printf("请输入地址\n");
		scanf("%s", pc->data[pos].addr);
		printf("修改成功\n");
	}

}

void cmp_peo_by_name(const void* e1,const void* e2)
{
	return strcmp(((PeoInfo*)e1)->name, ((PeoInfo*)e2)->name);//类型转换和括号，强制转换结构体类型访问name，。en要括号
}

void SortContact(Contact* pc)
{
	assert(pc);
	qsort(pc->data, pc->count, sizeof(PeoInfo), cmp_peo_by_name);
	printf("排序成功\n");
}

void DestroyCon(Contact* pc)
{
	assert(pc);
	free(pc->data);
	pc->data = NULL;
}



