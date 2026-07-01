#define _CRT_SECURE_NO_WARNINGS
#define MAX_DOGS 100
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <time.h>
#include <windows.h>
#include <string.h>
typedef struct
{
	char name[20];
	char breed[20];
	int age;
	float height;
} newArray, Dog;

int main()
{
	int test1, test2, test3, test4, test5, test6;
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);
	Dog dog[MAX_DOGS];
	printf("Введите количество собачек, не более %d \n", MAX_DOGS);
	int dogs_count;
	test6 = scanf("%d", &dogs_count);
	while (dogs_count == 1)
	{
		printf("У вас одна собачка, сравнивать не с чего =(. Введите больше\n");
		test6 = scanf("%d", &dogs_count);
	}
	while (test6 != 1 || dogs_count > MAX_DOGS || dogs_count <= 0) {
		while (getchar() != '\n');
		printf("Введите количество собачек, не более %d \n", MAX_DOGS);
		test6 = scanf("%d", &dogs_count);
	}
	for (int i = 0; i < dogs_count; i++)
	{
		printf("собака номер %d \n", (i + 1));
		printf("Имя: \n");
		test1 = scanf("%s", dog[i].name);
		int len_test1 = strlen(dog[i].name);
		while (test1 != 1 || len_test1 >= 20) 
		{
			while (getchar() != '\n');

			if (test1 != 1) {
				printf("Введите имя заново:\n");
			}
			else if (len_test1 >= 20) {
				printf("Имя слишком длинное (максимум 20 символов). Введите укороченную форму:\n");
			}
			test1 = scanf("%s", dog[i].name);
			len_test1 = strlen(dog[i].name);
		}
		printf("Порода: \n");
		test2 = scanf("%s", dog[i].breed);
		int len_test2 = strlen(dog[i].breed);
		while (test2 != 1 || len_test2 >= 20)
		{
			while (getchar() != '\n');

			
			if (test2 != 1) {
				printf("Введите породу заново:\n");
			}
			else if (len_test2 >= 20) {
				printf("Порода слишком длинная (максимум 20 символов). Введите укороченную форму:\n");
			}

			test2 = scanf("%s", dog[i].breed);
			len_test2 = strlen(dog[i].breed);
		}
		printf("Возраст: \n");
		test3 = scanf("%d", &dog[i].age);
		while (test3 != 1 || dog[i].age <= 0) {
			while (getchar() != '\n');
			printf("Введите возраст заново:\n");
			test3 = scanf("%d", &dog[i].age);
		}
		printf("Рост в холке: \n");
		test4 = scanf("%f", &dog[i].height);
		while (test4 != 1 || dog[i].height <= 0) {
			while (getchar() != '\n');
			printf("Введите рост в холке заново:\n");
			test4 = scanf("%f", &dog[i].height);
		}
	}
	char breed_check[20];
	//начало проверки на породу чек
	printf("Введите породу, по которой хотите сравнить собак \n");
	test5 = scanf("%s", breed_check);
	int len_test3 = strlen(breed_check);
	while (test5 != 1 || len_test3 >= 20)
	{
		while (getchar() != '\n');

		if (test5 != 1) {
			printf("Введите имя заново:\n");
		}
		else if (len_test3 >= 20) {
			printf("Имя слишком длинное (максимум 20 символов). Введите укороченную форму:\n");
		}

		test5 = scanf("%s", breed_check);
		len_test3 = strlen(breed_check);  
	}
	//конец првоерки на породу чек
	int dog_id = 0;
	int breed_found = 0;
	float min_height;
	for (int i = 0; i < dogs_count; i++)
	{
		if (strcmp(breed_check, dog[i].breed) == 0) {
			min_height = dog[0].height;
			break;
		}
	}
	for (int i = 0; i < dogs_count; i++)
	{
		if(strcmp(breed_check, dog[i].breed) == 0) //проверка на то, что строки равны: если выбъет меньше нуля, то буква по алфавиту стоит раньше, а если больше нуля, то позже.
		{
			if (min_height > dog[i].height)
			{
				min_height = dog[i].height;
				dog_id = i;
				breed_found = 1;
			}
		}
	}
	
	struct tm* m_time;
	time_t currentTime = time(NULL);
	m_time = localtime(&currentTime);
	int currentYear = 1900 + m_time->tm_year;
	int dogs_after_2018_count = 0;
	for (int i = 0; i < dogs_count; i++)
	{
		if (currentYear - dog[i].age > 2018)
		{
			dogs_after_2018_count++;
		}
	}

	int dogs_new_array_count = 0;
	newArray* dog_new = malloc(dogs_after_2018_count * sizeof(newArray));
	for (int i = 0; i < dogs_count; i++)
	{
		if (currentYear - dog[i].age > 2018)
		{
			strcpy(dog_new[dogs_new_array_count].name, dog[i].name); // strcpy копирует имя питомца из обычных собачек в новые
			strcpy(dog_new[dogs_new_array_count].breed, dog[i].breed);
			dog_new[dogs_new_array_count].age = dog[i].age;
			dog_new[dogs_new_array_count].height = dog[i].height;
			dogs_new_array_count++;
		}
	}
	int swapped = 0;
	newArray temp;
	for (int i = 0; i < dogs_new_array_count - 1; i++)
	{
		for (int j = 0; j < dogs_new_array_count - i - 1; j++)
		{
			if (dog_new[j].age < dog_new[j + 1].age)
			{
				temp = dog_new[j];
				dog_new[j] = dog_new[j + 1];
				dog_new[j + 1] = temp;
			}

		}
	}
	
	if (breed_found == 1) {
		printf("Имя самой маленькой собачки породы %s:%s %4.1f\n", breed_check, dog[dog_id].name, dog[dog_id].height);
	}
	else
	{
		printf("Такой породы нет в списке собак");
	}
		printf("\n");
	if (dogs_new_array_count == 0)
	{
		printf("Нет собак родившихся после 2018 года");
	}
	else
	{
		printf("Таблица собак, родившихся после 2018 года:\n");
		printf("***************************************************************************************\n");
		printf("|  №   |  Имя                 |  Порода              |  Возраст        |  Высота      |\n");
		printf("***************************************************************************************\n");
		for (int i = 0; i < dogs_new_array_count; i++)
		{
			printf("| %2d   |  %-20s|  %-20s|   %4d          |   %4.1f       |\n", i + 1, dog_new[i].name, dog_new[i].breed, dog_new[i].age, dog_new[i].height);
		}
		printf("***************************************************************************************\n");
	}
	//вывод таблицы собачек (отсортированных)
	return 0;

}
