// // program2.c - 排序输入的单词
// #include <kernel.h>
// #define MAX_WORDS 100
// #define MAX_LEN 50

// // 简单的字符串比较函数
// int str_cmp(const char *a, const char *b) {
//     while (*a && (*a == *b)) {
//         a++;
//         b++;
//     }
//     return *(unsigned char *)a - *(unsigned char *)b;
// }

// // 简单的字符串复制函数
// void str_cpy(char *dest, const char *src) {
//     while ((*dest++ = *src++) != '\0');
// }

// int main() {
//     char words[MAX_WORDS][MAX_LEN];
//     int count = 0;
//     char ch;
//     int i = 0;

//     // 读取输入单词，以换行符结束每个单词
//     while ((ch = bios_getchar()) != '\0') {
//         if (ch == '\n') {
//             words[count][i] = '\0'; // 结束当前单词
//             count++;
//             i = 0;
//         } else {
//             words[count][i++] = ch;
//         }
//     }

//     // 插入排序
//     for (int j = 1; j < count; j++) {
//         for (int k = j; k > 0 && str_cmp(words[k], words[k - 1]) < 0; k--) {
//             // 交换单词
//             char temp[MAX_LEN];
//             str_cpy(temp, words[k]);
//             str_cpy(words[k], words[k - 1]);
//             str_cpy(words[k - 1], temp);
//         }
//     }

//     // 输出排序后的单词
//     for (int j = 0; j < count; j++) {
//         bios_putstr(words[j]);
//         bios_putchar('\n');
//     }

//     return 0;
// }
#include <kernel.h>
// #include <string.h>
#define MAX_WORDS 100
#define MAX_LEN 50
#define SHARED_MEM_ADDR  0x58000000   // 固定的共享内存地址
void write_shared_str(const char *str);
void read_shared_str(char *buffer, int max_len);
// 简单的字符串比较函数
int str_cmp(const char *a, const char *b) {
    while (*a && (*a == *b)) {
        a++;
        b++;
    }
    return *(unsigned char *)a - *(unsigned char *)b;
}

// 修改后的字符串复制函数，返回复制的字符数
int str_cpy(char *dest, const char *src) {
    int count = 0;
    while ((*dest++ = *src++) != '\0') {
        count++;  // 统计复制的字符数
    }
    return count;  // 返回复制的字符数
}


int main() {
    char buffer[MAX_WORDS * MAX_LEN];
    char words[MAX_WORDS][MAX_LEN];
    int count = 0;
    int i = 0;
    char *token;

    // 从共享内存读取输入字符串
    read_shared_str(buffer, sizeof(buffer));

    // 输出读取的字符串
    bios_putstr("Program 2 input:\n");
    bios_putstr(buffer);

    // 解析单词
    token = buffer;
    while (*token != '\0') {
        int j = 0;
        while (*token != '\n' && *token != '\0') {
            words[count][j++] = *token++;
        }
        words[count++][j] = '\0';
        if (*token == '\n') token++;
    }

    // 排序
    for (int j = 1; j < count; j++) {
        for (int k = j; k > 0 && str_cmp(words[k], words[k - 1]) < 0; k--) {
            char temp[MAX_LEN];
            str_cpy(temp, words[k]);
            str_cpy(words[k], words[k - 1]);
            str_cpy(words[k - 1], temp);
        }
    }

    // 构建排序后的字符串
    buffer[0] = '\0';
    for (int j = 0; j < count; j++) {
        i += str_cpy(buffer + i, words[j]);
        i += str_cpy(buffer + i, "\n");
    }

    // 将排序结果写入共享内存
    write_shared_str(buffer);

    // 输出排序结果
    bios_putstr("Program 2 output:\n");
    bios_putstr(buffer);

    return 0;
}





// 从固定内存地址读取字符串
void read_shared_str(char *buffer, int max_len) {
    char *src = (char *)SHARED_MEM_ADDR;
    int i = 0;
    while (*src != '\0' && i < max_len - 1) {
        buffer[i++] = *src++;
    }
    buffer[i] = '\0';
}

// 将字符串写入固定内存地址
void write_shared_str(const char *str) {
    char *dest = (char *)SHARED_MEM_ADDR;
    while (*str != '\0') {
        *dest++ = *str++;
    }
    *dest = '\0';  // 添加字符串结束符
}
// 简单的字符串比较函数
// int str_cmp(const char *a, const char *b) {
//     while (*a && (*a == *b)) {
//         a++;
//         b++;
//     }
//     return *(unsigned char *)a - *(unsigned char *)b;
// }

// // 简单的字符串复制函数
// void str_cpy(char *dest, const char *src) {
//     while ((*dest++ = *src++) != '\0');
// }