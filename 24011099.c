#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main()
{
	char tahta[20][20];
	int i, j;
	int n = 0, m = 0;
	int satir1, satir2, sutun1, sutun2;
	int mod;
	int oyuncu_tercih;
	int yerSayaci = 0, patlatmaSayaci = 0;
	char degisecek1;
	;
	char degisecek2;
	char patlatma;
	int flag1 = 0, flag2 = 0;
	int sayacBaslangic1, sayacBaslangic2;

	char karakterler[5] = {'+', '/', '*', 'O', '%'};

	srand(time(NULL));

	while (n < 2 || m < 2 || n>20 || m>20)
	{
		printf("Tahtanin boyutunu giriniz: ");
		scanf("%d %d", &n, &m);
		if (n < 2 || m < 2 || n > 20 || m > 20)
		{
			printf("Gecersiz boyut. Tekrar giriniz.");
			printf("\n");
		}
	}

	printf("Oyun modu icin 1\nKontrol modu icin 2:\n");
	scanf("%d", &mod);

	for (i = 0; i < n; i++)
	{
		for (j = 0; j < m; j++)
		{
			tahta[i][j] = '_';
		}
	}

	if (mod == 1)
	{
		for (i = n - (n / 2); i < n; i++)
		{
			for (j = 0; j < m; j++)
			{

				tahta[i][j] = karakterler[rand() % 5];
			}
		}

		for (i = 0; i < n; i++)
		{
			printf("\n");
			for (j = 0; j < m; j++)
			{

				printf("%c\t", tahta[i][j]);
			}
		}
	}
	else
	{
		printf("Oyun tahtasini veriniz:");
		for (i = n / 2; i < n; i++)
		{
			printf("\n");
			for (j = 0; j < m; j++)
			{

				scanf(" %c", &tahta[i][j]);
			}
		}

		for (i = 0; i < n; i++)
		{
			printf("\n");
			for (j = 0; j < m; j++)
			{

				printf("%c\t", tahta[i][j]);
			}
		}
	}

	while (flag1 == 0)
	{

		printf("\nYer degistirme icin 1\nPatlatma icin 2 (Sol ustteki elementi veriniz.)\nOyunu bitirmek icin 3 giriniz\n");
		scanf("%d", &oyuncu_tercih);

		if (oyuncu_tercih == 1)
		{
			printf("Koordinatlar\n");
			scanf("%d %d", &satir1, &sutun1);
			scanf("%d %d", &satir2, &sutun2);
			degisecek1 = tahta[satir1 - 1][sutun1 - 1];
			degisecek2 = tahta[satir2 - 1][sutun2 - 1];
			tahta[satir1 - 1][sutun1 - 1] = degisecek2;
			tahta[satir2 - 1][sutun2 - 1] = degisecek1;
			yerSayaci = yerSayaci + 1;

			for (i = 0; i < n; i++)
			{
				printf("\n");
				for (j = 0; j < m; j++)
				{
					printf("%c\t", tahta[i][j]);
				}
			}

			printf("\n");

			for (j = 0; j < m; j++)
			{
				for (i = 1; i < n; i++)
				{
					tahta[i - 1][j] = tahta[i][j];
								}
				tahta[n - 1][j] = karakterler[rand() % 5];
			}

			for (i = 0; i < n; i++)
			{
				printf("\n");
				for (j = 0; j < m; j++)
				{
					printf("%c\t", tahta[i][j]);
				}
			}
		}

		if (oyuncu_tercih == 2)
		{
			flag2 = 0;
			int sayacDik;
			int sayacYan;
			while (flag2 == 0)
			{
				printf("Koordinatlar: ");
				scanf("%d %d", &satir1, &sutun1);
				sayacDik = 1;
				sayacYan = 1;
				patlatma = tahta[satir1 - 1][sutun1 - 1];
				sayacBaslangic1 = satir1 - 1;
				sayacBaslangic2 = sutun1 - 1;

				while (sayacBaslangic1 < n - 1 && tahta[sayacBaslangic1 + 1][sutun1 - 1] == patlatma)
				{
					sayacDik++;
					sayacBaslangic1++;
				}

				while (sayacBaslangic2 < m - 1 && tahta[satir1 - 1][sayacBaslangic2 + 1] == patlatma)
				{
					sayacYan++;
					sayacBaslangic2++;
				}

				if (sayacDik < 3 && sayacYan < 3)
				{
					printf("Patlatma icin gecerli koordinat giriniz\n");
				}

				else
				{
					flag2 = 1;
				}
			}

			if (sayacDik >= sayacYan)
			{

				for (i = 0; i < sayacDik; i++)
				{

					tahta[satir1 - 1 + i][sutun1 - 1] = '_';
				}
				for (i = satir1 - 1; i < n; i++)
				{
					if (tahta[i][sutun1 - 1] == '_')
					{

						tahta[i][sutun1 - 1] = tahta[i - sayacDik][sutun1 - 1];
						tahta[i - sayacDik][sutun1 - 1] = '_';
					}
				}

				patlatmaSayaci = patlatmaSayaci + sayacDik;
			}

			else
			{

				for (j = 0; j < sayacYan; j++)
				{

					tahta[satir1 - 1][sutun1 - 1 + j] = '_';
				}
				for (j = 0; j < m; j++)
				{
					for (i = n - 1; i > 0; i--)
					{
						if (tahta[i][j] == '_')
						{
							tahta[i][j] = tahta[i - 1][j];
							tahta[i - 1][j] = '_';
						}
					}
				}
				patlatmaSayaci = patlatmaSayaci + sayacYan;
			}

			for (i = 0; i < n; i++)
			{
				printf("\n");
				for (j = 0; j < m; j++)
				{
					printf("%c\t", tahta[i][j]);
				}
			}
		}

		printf("\n Toplam patlatilan element: %d", patlatmaSayaci);
		printf("\n Toplam yer degisikligi: %d", yerSayaci);

		for (j = 0; j < m; j++)
		{

			if (tahta[0][j] != '_')
			{
				flag1 = 1;
			}
		}

		if (oyuncu_tercih == 3)
		{
			flag1 = 1;
		}
	}

	printf("\nOyun sonlandi.");

	return 0;
}
