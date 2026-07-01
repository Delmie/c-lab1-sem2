#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <time.h>
#include <windows.h>
#include <string.h>

typedef struct
{
	char name[20];
	float area;
	float population;
	char capital[20];
} country;
void get_valid_input(char* format, void* variable)
{
	int test;

	if (strcmp(format, "%d") == 0)
	{
		test = scanf("%d", (int*)variable);
		while (test != 1 || *(int*)variable <= 0)
		{
			while (getchar() != '\n');
			printf("Ошибка! Введите положительное число: ");
			test = scanf("%d", (int*)variable);
		}
	}
	else if (strcmp(format, "%f") == 0)
	{
		test = scanf("%f", (float*)variable);
		while (test != 1 || *(float*)variable <= 0)
		{
			while (getchar() != '\n');
			printf("Ошибка! Введите положительное число: ");
			test = scanf("%f", (float*)variable);
		}
	}
	else if (strcmp(format, "%s") == 0) {
		test = scanf("%s", (char*)variable);
		int len = strlen((char*)variable); 
		while (test != 1 || len >= 20) {
			while (getchar() != '\n');
			if (test != 1) {
				printf("Ошибка ввода! Введите заново: ");
			}
			else if (len >= 20) {
				printf("Строка слишком длинная (максимум 19 символов). ");
			}
			test = scanf("%s", (char*)variable);
			len = strlen((char*)variable);
		}
	}
}
int main()
{
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	int test_countries, countries_quantity;
	printf("Введите количество стран (максимум 20)\n");
	test_countries = scanf("%d", &countries_quantity);
	country* country_array = NULL;
	while (test_countries != 1 || countries_quantity <= 0 || countries_quantity > 20)
	{
		while (getchar() != '\n');
		printf("Введите количество стран (максимум 20) (циферка больше нуля)\n");
		test_countries = scanf("%d", &countries_quantity);
	}
	country_array = (country*)malloc(countries_quantity * sizeof(country));
	for (int i = 0; i < countries_quantity; i++)
	{
		printf("Страна номер %d\n", i+1);
		printf("Введите название страны:\n");
		get_valid_input("%s", country_array[i].name);
		printf("Введите площадь (млн.кв.км) страны:\n");
		get_valid_input("%f", &country_array[i].area);
		printf("Введите количество населения (млн.чел) страны:\n");
		get_valid_input("%f", &country_array[i].population);
		printf("Введите столицу страны:\n");
		get_valid_input("%s", country_array[i].capital);

	}
	float min_population = country_array[0].population;
	char min_population_country[20];
	strcpy(min_population_country, country_array[0].name);
	for (int i = 0; i < countries_quantity; i++)
	{
		if (min_population > country_array[i].population)
		{
			min_population = country_array[i].population;
			//strcpy(min_population_country, country[i].name);
		}
	}
	float area_sum = 0;
	for (int i = 0; i < countries_quantity; i++)
	{
		area_sum += country_array[i].area;
	}
	float average_area = area_sum / countries_quantity;
	int countries_quantity_area = 0;
	for (int i = 0; i < countries_quantity; i++)
	{
		if (country_array[i].area > average_area)
		{
			countries_quantity_area++;
		}
	}

	country* new_country = (country*)malloc(countries_quantity_area * sizeof(country));
	int countries_new_array_count = 0;
	for (int i = 0; i < countries_quantity; i++)
	{
		if (country_array[i].area > average_area) {
			strcpy(new_country[countries_new_array_count].name, country_array[i].name);
			new_country[countries_new_array_count].area = country_array[i].area;
			new_country[countries_new_array_count].population = country_array[i].population;
			strcpy(new_country[countries_new_array_count].capital, country_array[i].capital);
			countries_new_array_count++;
		}
	}
	printf("Страна с минимальным населением: %s, %4.1f млн.кв.км\n", min_population_country, min_population);
	printf("Таблица стран, площадь которых превышает среднюю:\n");
	printf("***************************************************************************************\n");
	printf("|  №   |  Страна              |  Площадь             |  Население      |  Столица     |\n");
	printf("***************************************************************************************\n");
	for (int i = 0; i < countries_new_array_count; i++)
	{
		printf("| %2d   |  %-20s|  %4.1f                |  %4.1f           |   %s          |\n", i + 1, new_country[i].name, new_country[i].area, new_country[i].population, new_country[i].capital);
	}
	printf("***************************************************************************************\n");
	free(country_array);
	if (new_country != NULL) {
		free(new_country);
	}
	time_t t = time(NULL);
	struct tm* m_time = localtime(&t);
	printf("Текущая дата и время: %s", asctime(m_time));
	return 0;

}