#include <stdio.h>
#include <stdlib.h>


#ifndef STRUCT_STRING_ARRAY
#define STRUCT_STRING_ARRAY

typedef struct s_string_array {
    // int size;
    char **array;
} string_array;
#endif


int len(char *str) {
    if (str == NULL) {
        printf("string is NULL\n");
        exit(1);
    }
    int index = 0;
    while (str[index] != '\0') {
        index++;
    }
    return index;
}

int intListLen(int *arr) {
    int index = 0;
    int count = 0;
    while (arr[index] != -1) {
        count++;
        index++;
    }
    return count;
}

int getElIndex(char *str, char ch) {
    int index = 0;
    while (str[index] != ch) {
        index++;
    }
    return index;
}

char *getByRange(char *str, int start, int end) {
    char *res = malloc(sizeof(char) * (end - start + 1));
    int index = 0;
    while (start < end) {
        res[index] = str[start];
        index++;
        start++;
    }
    res[index] = '\0';
    return res;
}

void strCpy(char *src, char *dst) {
    int index = 0;
    if (src == NULL || dst == NULL) {
        printf("source or destination is NULL\n");
        exit(1);
    }

    while (src[index] != 0) {
        dst[index] = src[index];
        index++;
    }
    dst[index] = 0;
}

int getChCount(char *str, char ch) {
    int index = 0;
    int count = 0;
    while (str[index] != 0) {
        if (str[index] == ch) {
            count++;
        }
        index++;
    }
    return count;
}

int strCmpr(char *str1, char *str2) {
    if (len(str1) != len(str2)) {
        return 0;
    }
    int index = 0;
    while (str1[index] != '\0') {
        if (str1[index] != str2[index]) {
            return 0;
        }
        index++;
    }
    return 1;
}

int getStrCount(char *mainStr, char *str) {
    int start = 0;
    int end = len(str);
    int count = 0;
    int index = 0;
    while (index < len(mainStr) ) {
        char *timeChar = getByRange(mainStr, start, end);
        if (strCmpr(timeChar, str) == 1) {
            count++;
        }
        start++;
        end++;
        index++;
        free(timeChar);
    }
    return count;
}

int getStrIndex(char *str1, char *str2) {
    int start = 0;
    int end = len(str2);
    int index = 0;
    while (index < len(str1) ) {
        char *timeChar = getByRange(str1, start, end);
        if (strCmpr(timeChar, str2) == 1) {
            free(timeChar);
            return start;
        }
        start++;
        end++;
        index++;
        free(timeChar);
    }
    return 0;
}

int *strIndexList(char *str1, char *str2) {
    int start = 0;
    int loopCount = len(str1) + 1;
    int end = len(str2);
    int index = 0;
    int *list = malloc(sizeof(int) * (getStrCount(str1, str2) + 1));
    while (0 < loopCount) {
        char *timeChar = getByRange(str1, start, end);
        if (strCmpr(timeChar, str2) == 1) {
            free(timeChar);
            timeChar = NULL;
            list[index] = start;
            index++;
        }
        start++;
        end++;
        loopCount--;
        if (timeChar != NULL) {
            free(timeChar);
        }
    }
    list[index] = -1;
    return list;
}


string_array *my_split(char *str, char *sep) {
      if (len(str) == 0) {
        string_array *array = malloc(sizeof(string_array));
        array->array = malloc(sizeof(char *));
        array->array[0] = NULL;
        return array;
    }
    if (getStrCount(str, sep) == 0) {
        string_array *array = malloc(sizeof(string_array));
        array->array = malloc(sizeof(char *) * 2);
        array->array[0] = malloc(sizeof(char) * (len(str) + 1));
        strCpy(str, array->array[0]);
        return array;
    }
    int *indexList = strIndexList(str, sep);
    int indexListSize = intListLen(indexList);
    const int sepLen = len(sep);
    char **list = malloc(sizeof(char *) * (indexListSize + 2));
    int start = 0;
    int end = indexList[0];
    int index = 0;
    while (index < indexListSize + 1) {
        char *word = malloc(sizeof(char) * (end - start + 1));
        if (word == NULL) {
            printf("memory allocation failed\n");
            exit(1);
        }
        char *timeChar = getByRange(str, start, end);
        strCpy(timeChar, word);
        list[index] = word;
        free(timeChar);
        start = indexList[index] + sepLen;
        if (index == indexListSize - 1 || index == indexListSize) {
            end = len(str);
        } else {
            end = indexList[index + 1];
        }
        index++; //1
    }
    list[index] = NULL;

    free(indexList);
    string_array *result = malloc(sizeof(string_array));
    result->array = list;
    // result->size = indexListSize + 2;
    return result;
}
int main() {
    char *str = "abc def gh-!";
    char *sep = "-";

    printf("len str: %d\n", len(str));
    printf("len sep: %d\n", len(sep));
    printf("getStrCount: %d\n", getStrCount(str, sep));

    int *indexes = strIndexList(str, sep);
    printf("indexes[0]: %d\n", indexes[0]);

    string_array *list = my_split(str, sep);
    for (int i = 0; list->array[i] != NULL; i++) {
        printf("\"%s\"\n", list->array[i]);
    }
    return 0;
}