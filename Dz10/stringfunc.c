#include <stdio.h>
#include "stringfunc.h"

#define maxsimv 2048

int my_strcmp(const char *s1, const char *s2)
{
    int i = 0;
    while (s1[i] != '\0' && s2[i] != '\0') {
        if ((unsigned char)s1[i] != (unsigned char)s2[i]) {
            return (int)((unsigned char)s1[i] - (unsigned char)s2[i]);
        }
        i++;
    }
    return (int)((unsigned char)s1[i] - (unsigned char)s2[i]);
}

void my_strcpy(char *dst, const char *src)
{
    int i = 0;
    while (src[i] != '\0') {
        dst[i] = src[i];
        i++;
    }
    dst[i] = '\0';
}

/* Проверка пробельного символа*/
static int is_space_char(unsigned char c)
{
    return (c == ' ' || c == '\t' || c == '\n' || c == '\r');
}

/* Проверка русской буквы */
static int is_ru_letter(unsigned char b1, unsigned char b2)
{
    if (b1 == 0xD0) {
        return ((b2 >= 0x90 && b2 <= 0xBF) || b2 == 0x81);
    }
    if (b1 == 0xD1) {
        return ((b2 >= 0x80 && b2 <= 0x8F) || b2 == 0x91);
    }
    return 0;
}

/* Меняет регистр */
static void swap_ru_case(unsigned char b1, unsigned char b2,
                         unsigned char *out1, unsigned char *out2)
{
    if (b1 == 0xD0 && b2 >= 0x90 && b2 <= 0xAF) {
        *out1 = (b2 < 0xA0) ? 0xD0 : 0xD1;
        *out2 = (unsigned char)((b2 < 0xA0) ? (b2 + 0x20) : (b2 - 0x20));
    } else if (b1 == 0xD0 && b2 >= 0xB0 && b2 <= 0xBF) {
        *out1 = 0xD0;
        *out2 = (unsigned char)(b2 - 0x20);
    } else if (b1 == 0xD1 && b2 >= 0x80 && b2 <= 0x8F) {
        *out1 = 0xD0;
        *out2 = (unsigned char)(b2 + 0x20);
    } else if (b1 == 0xD0 && b2 == 0x81) {
        *out1 = 0xD1;
        *out2 = 0x91;
    } else if (b1 == 0xD1 && b2 == 0x91) {
        *out1 = 0xD0;
        *out2 = 0x81;
    } else {
        *out1 = b1;
        *out2 = b2;
    }
}

static void finish_word(char *curr_word, int *curr_bytes, int *curr_chars,
                        char *max_word, int *max_chars)
{
    if (*curr_chars > 0) {
        curr_word[*curr_bytes] = '\0';
        if (*curr_chars > *max_chars) {
            *max_chars = *curr_chars;
            my_strcpy(max_word, curr_word);
        }
        *curr_bytes = 0;
        *curr_chars = 0;
    }
}

/* Задача 1 таблица частот символов (вывод по возрастанию индекса во внутренней таблице) */
int task1(void)
{
    unsigned long freq[256] = {0};
    int i, ch;

    while ((ch = getchar()) != EOF) {
        unsigned char b1 = (unsigned char)ch;
        if (b1 < 0x80) {
            freq[b1]++;
        } else if (b1 == 0xD0 || b1 == 0xD1) {
            int ch2 = getchar();
            if (ch2 == EOF) {
                break;
            }
            unsigned char b2 = (unsigned char)ch2;
            if (b2 >= 0x80 && b2 <= 0xBF) {
                int idx = (b1 == 0xD0) ? (128 + (b2 - 0x80)) : (192 + (b2 - 0x80));
                freq[idx]++;
            }
        }
    }

    if (ferror(stdin)) {
        return 1;
    }

    for (i = 0; i < 128; i++) {
        if (freq[i] > 0) {
            if (i == '\n') {
                printf("\\n\t%lu\n", freq[i]);
            } else if (i == '\t') {
                printf("\\t\t%lu\n", freq[i]);
            } else if (i == '\r') {
                printf("\\r\t%lu\n", freq[i]);
            } else {
                printf("%c\t%lu\n", (char)i, freq[i]);
            }
        }
    }

    for (i = 128; i < 256; i++) {
        if (freq[i] > 0) {
            unsigned char b1 = (i < 192) ? 0xD0 : 0xD1;
            unsigned char b2 = (i < 192) ? (unsigned char)(0x80 + (i - 128))
                                         : (unsigned char)(0x80 + (i - 192));
            printf("%c%c\t%lu\n", (char)b1, (char)b2, freq[i]);
        }
    }

    return 0;
}

/* Задача 2/7 вставить '!' в конец каждой непустой строки */
int task2(void)
{
    int ch;
    int stroka = 0;

    while ((ch = getchar()) != EOF) {
        unsigned char b = (unsigned char)ch;
        if (ch == '\n') {
            if (stroka!=0) {
                putchar('!');
            }
            putchar('\n');
            stroka = 0;
        } else {
            if (ch != '\r') {
                putchar(ch);
                if(!is_space_char(b)){
                    stroka=1;
                }
            } 
        }
    }

    if (ferror(stdin)) {
        return 1;
    }

    if (stroka!=0) {
        putchar('!');
    }

    return 0;
}

/* Задача 3/3 самое длинное базовое слово из русских букв (разделители — всё остальное, включая цифры) */
int task3(void)
{
    char curr_word[maxsimv];
    char max_word[maxsimv];
    int curr_bytes = 0, curr_chars = 0, max_chars = 0;
    int ch;

    max_word[0] = '\0';

    while ((ch = getchar()) != EOF) {
        unsigned char b1 = (unsigned char)ch;

        if (b1 == 0xD0 || b1 == 0xD1) {
            int ch2 = getchar();
            if (ch2 == EOF) {
                break;
            }
            unsigned char b2 = (unsigned char)ch2;
            if (is_ru_letter(b1, b2)) {
                if (curr_bytes + 2 < maxsimv) {
                    curr_word[curr_bytes++] = (char)b1;
                    curr_word[curr_bytes++] = (char)b2;
                }
                curr_chars++;
            } else {
                finish_word(curr_word, &curr_bytes, &curr_chars, max_word, &max_chars);
            }
        } else {
            finish_word(curr_word, &curr_bytes, &curr_chars, max_word, &max_chars);
        }
    }

    if (ferror(stdin)) {
        return 1;
    }

    finish_word(curr_word, &curr_bytes, &curr_chars, max_word, &max_chars);
    printf("%s\n", max_word);
    return 0;
}

/* Задача 4/5 сменить регистр русских букв; символы без пары и прочие байты выводятся без изменений */
int task4(void)
{
    int ch;

    while ((ch = getchar()) != EOF) {
        unsigned char b1 = (unsigned char)ch;

        if (b1 == 0xD0 || b1 == 0xD1) {
            int ch2 = getchar();
            if (ch2 == EOF) {
                putchar((int)b1);
                break;
            }
            unsigned char b2 = (unsigned char)ch2;
            if (is_ru_letter(b1, b2)) {
                unsigned char out1, out2;
                swap_ru_case(b1, b2, &out1, &out2);
                putchar((int)out1);
                putchar((int)out2);
            } else {
                putchar((int)b1);
                putchar((int)b2);
            }
        } else {
            putchar((int)b1);
        }
    }

    if (ferror(stdin)) {
        return 1;
    }

    return 0;
}