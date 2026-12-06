#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <locale.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>


int Toupper(const char* str, char* up);
int exclamation_mark(char* str, int size);
int change_two_char(char* str);
int CountTwoLetterWords(const char* str);


int main() {
    setlocale(LC_ALL, "Russian");


    puts("задание 1");
	char name[50];
	char greeting[100];
    puts("Пожалуйста, введите ваше имя: ");
    scanf("%49s", name);
    strcpy(greeting, "Привет, ");
    strcat(greeting, name);
    puts(greeting);

	puts("задание 1.2");
    char up[50];
	Toupper(name, up);
    strcpy(greeting, "Привет, ");
    strcat(greeting, up);
    puts(greeting);

	puts("задание 1 3");
    strcpy(greeting, "Привет, ");
    strcat(greeting, name);
    exclamation_mark(greeting, 40);
	puts(greeting);

	puts("задание 2");
	puts("в имени две первые буквы менялись местами:");
    change_two_char(name);
    strcpy(greeting, "Привет, ");
    strcat(greeting, name);
	puts(greeting);

    puts("задание 3");
    char line[100];
    puts("Введите строку: ");
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);  
    fgets(line, sizeof(line), stdin);
	int count = CountTwoLetterWords(line);
	printf("Количество слов из двух букв: %d\n", count);
    return 0;
}

int Toupper(const char* str, char* up) {
    int i = 0;
    while (str[i] != '\0') {
        up[i] = toupper(str[i]);
        i++;
    }
    up[i] = '\0';
    return 0;
}
 
int exclamation_mark(char* str, int size) {
    int len = strlen(str);
    while (len < size - 1) {
        str[len++] = '!';
    }
    str[len] = '\0';
    return 0;
}

int change_two_char(char* str) {
    int len = strlen(str);
    if (len > 1) {
        char temp = str[0];
        str[0] = str[1];
        str[1] = temp;
    }
    return 0;
}

int CountTwoLetterWords(const char* str) {
    int count = 0;
    int i = 0;
    while (str[i] != '\0') {
        while (str[i] != '\0' && (str[i] == ' ' || str[i] == '\n' || str[i] == '\t'))
            i++;
        if (str[i] == '\0') break;

        int start = i;
        while (str[i] != '\0' && str[i] != ' ' && str[i] != '\n' && str[i] != '\t')
            i++;

        if (i - start == 2)
            count++;
    }
    return count;
}