#include <stdio.h>
#include <string.h>
struct Sutdent
	{
		char sutdent_ID[17];
		int seat1;
		int seat2;
	}student[1000];
int main()
{
	int Iint[1000];
	int i,j,n,a;
	printf("¿¼ÉúÊı£º");
	scanf("%d",&a);
	for (i = 0; i < a; i++)
	{
		scanf("%s %d %d",&student[i].sutdent_ID,&student[i].seat1,&student[i].seat2);
	}
	scanf("%d", &n);
	for (j = 0; j < n; j++)
	{
		scanf("%d",&Iint[j]);
	}
	for (j = 0; j < n; j++)
	{
		int M = -1;
		for (i = 0; i < a; i++)
		{
			if (Iint[j] == student[i].seat1)
			{
				M = i; break;
			}
		}
		if (M == -1)
		{
			printf("Error: seat %d not found!\n", Iint[j]);
		}
		else
		{
			printf("%s %d\n",student[M].sutdent_ID,student[M].seat2);
		}
	}
	return 0;
}
