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
} Dog;

// универсальная функция для проверки ввода
int get_valid_input(char* format, void* variable) { // format принимает тип переменной, variable принимает писанину пользователя
    int test;


    if (strcmp(format, "%d") == 0) {
        test = scanf("%d", (int*)variable); // преобразует указатель из воида в указатель инт
        while (test != 1 || *(int*)variable <= 0) { // *(int*) меняет указатель на число
            while (getchar() != '\n');
            printf("Ошибка! Введите положительное целое число: ");
            test = scanf("%d", (int*)variable);
        }
    }
    else if (strcmp(format, "%f") == 0) {
        test = scanf("%f", (float*)variable); // преобразует указатель из воида в указатель флоат
        while (test != 1 || *(float*)variable <= 0) { //*(float*) меняет указатель на число
            while (getchar() != '\n');
            printf("Ошибка! Введите положительное число: ");
            test = scanf("%f", (float*)variable);
        }
    }
    else if (strcmp(format, "%s") == 0) {
        test = scanf("%s", (char*)variable); // преобразует указатель из воида в указатель чар
        int len = strlen((char*)variable); //*(char*) меняет указатель на число
        while (test != 1 || len >= 20) {
            while (getchar() != '\n');
            if (test != 1) {
                printf("Ошибка ввода! ");
            }
            else if (len >= 20) {
                printf("Строка слишком длинная (максимум 19 символов). ");
            }
            test = scanf("%s", (char*)variable);
            len = strlen((char*)variable);
        }
    }

    return 1;
}

// функция для проверки количества собак
int get_dogs_count() {
    int dogs_count;
    int test;

    printf("Введите количество собачек, не более %d \n", MAX_DOGS);
    test = scanf("%d", &dogs_count);

    // проверка на 1 собаку
    while (dogs_count == 1) {
        while (getchar() != '\n');
        printf("У вас одна собачка, сравнивать не с чего =(. Введите больше: ");
        test = scanf("%d", &dogs_count);
    }

    while (test != 1 || dogs_count > MAX_DOGS || dogs_count <= 0) {
        while (getchar() != '\n');
        printf("Введите количество собачек, не более %d \n", MAX_DOGS);
        test = scanf("%d", &dogs_count);

        while (dogs_count == 1) {
            while (getchar() != '\n');
            printf("У вас одна собачка, сравнивать не с чего =(. Введите больше: ");
            test = scanf("%d", &dogs_count);
        }
    }

    return dogs_count;
}

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    Dog dog[MAX_DOGS];
    int dogs_count = get_dogs_count();

    for (int i = 0; i < dogs_count; i++)
    {
        printf("\n=== собака номер %d ===\n", (i + 1));

        printf("Имя: \n");
        get_valid_input("%s", dog[i].name);

        printf("Порода: \n");
        get_valid_input("%s", dog[i].breed);

        printf("Возраст: \n");
        get_valid_input("%d", &dog[i].age);

        printf("Рост в холке: \n");
        get_valid_input("%f", &dog[i].height);
    }

    char breed_check[20];
    printf("Введите породу, по которой хотите сравнить собак: \n");
    get_valid_input("%s", breed_check);

    
    int dog_id = 0;
    int breed_found = 0;
    float min_height;

    // ищем первую попавшуюся собаку породы, по которой хотим отсеить и брейкаем
    for (int i = 0; i < dogs_count; i++)
    {
        if (strcmp(breed_check, dog[i].breed) == 0) {
            min_height = dog[i].height;
            dog_id = i;
            breed_found = 1;
            break;
        }
    }

    for (int i = 0; i < dogs_count; i++)
    {
        if (strcmp(breed_check, dog[i].breed) == 0)
        {
            if (dog[i].height < min_height)
            {
                min_height = dog[i].height;
                dog_id = i;
            }
        }
    }

    time_t currentTime = time(NULL);
    struct tm* m_time = localtime(&currentTime);
    int currentYear = 1900 + m_time->tm_year;
    int dogs_after_2018_count = 0;

    for (int i = 0; i < dogs_count; i++)
    {
        if (currentYear - dog[i].age > 2018)
        {
            dogs_after_2018_count++;
        }
    }

    Dog* dog_new = NULL;
    int dogs_new_array_count = 0;

    if (dogs_after_2018_count > 0) {
        dog_new = malloc(dogs_after_2018_count * sizeof(Dog));

        for (int i = 0; i < dogs_count; i++)
        {
            if (currentYear - dog[i].age > 2018)
            {
                strcpy(dog_new[dogs_new_array_count].name, dog[i].name);
                strcpy(dog_new[dogs_new_array_count].breed, dog[i].breed);
                dog_new[dogs_new_array_count].age = dog[i].age;
                dog_new[dogs_new_array_count].height = dog[i].height;
                dogs_new_array_count++;
            }
        }

        Dog temp;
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
    }


    if (breed_found == 1) {
        printf("\nИмя самой маленькой собачки породы %s: %s, рост: %.1f\n",
            breed_check, dog[dog_id].name, dog[dog_id].height);
    }
    else
    {
        printf("\nТакой породы нет в списке собак\n");
    }

    printf("\n");

    if (dogs_new_array_count == 0)
    {
        printf("Нет собак, родившихся после 2018 года\n");
    }
    else
    {
        printf("Таблица собак, родившихся после 2018 года:\n");
        printf("***************************************************************************************\n");
        printf("|  №   |  Имя                 |  Порода              |  Возраст        |  Высота      |\n");
        printf("***************************************************************************************\n");
        for (int i = 0; i < dogs_new_array_count; i++)
        {
            printf("| %2d   |  %-20s|  %-20s|   %4d          |   %4.1f       |\n",
                i + 1, dog_new[i].name, dog_new[i].breed, dog_new[i].age, dog_new[i].height);
        }
        printf("***************************************************************************************\n");
    }
    if (dog_new != NULL) {
        free(dog_new);
    }

    return 0;
}