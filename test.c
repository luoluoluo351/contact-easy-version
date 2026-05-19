#define _CRT_SECURE_NO_WARNINGS
#include "contact.h"
void menu()
{
	printf("1.add\n");
	printf("2.del\n");
	printf("3.search\n");
	printf("4.modify\n");
	printf("5.show\n");
	printf("6.sort\n");
	printf("0.exit\n");
}
int main()
{
	void (*pfarr[7])(Contact * pc) = { 0,AddContact,DelContact,SearchContact,ModifyContact,ContactShow,SortContact };
	Contact con;
	InitialCon(&con);
	int input = 0;
	do
	{
		printf("ÇëÑ¡Ôñ\n");
		menu();
		scanf("%d", &input);
		if (0 == input)
		{
			DestroyCon(&con);
			printf("ÍË³öÍ¨Ñ¶Â¼\n");
		}
		else if(input>0 && input<=6)
		{
			pfarr[input](&con);
		}
		else
		{
			printf("ÊäÈë´íÎó\n");
		}
		/*switch (input)
		{
		case 1:
			AddContact(&con);
			break;
		case 2:
			DelContact(&con);
			break;
		case 3:
			SearchContact(&con);
			break;
		case 4:
			ModifyContact(&con);
			break;
		case 5:
			ContactShow(&con);
			break;
		case 6:
			SortContact(&con);
			break;
		case 0:
			printf("ÍË³öÍ¨Ñ¶Â¼\n");
			break;
		default:
			printf("ÊäÈë´íÎó\n");
		}*/

	} while(input);
	return 0;
}