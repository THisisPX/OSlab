// program4.c - 添加行号和作者信息
// #include "kernel.h"
// #define MAX_LEN 50

// void itoa(int num, char *str) {
//     int i = 0;
//     if (num == 0) {
//         str[i++] = '0';
//         str[i] = '\0';
//         return;
//     }
//     while (num > 0) {
//         str[i++] = (num % 10) + '0';
//         num /= 10;
//     }
//     str[i] = '\0';

//     // 反转字符串
//     int start = 0;
//     int end = i - 1;
//     while (start < end) {
//         char temp = str[start];
//         str[start] = str[end];
//         str[end] = temp;
//         start++;
//         end--;
//     }
// }

// int main() {
//     char buffer[MAX_LEN];
//     int line_number = 1;
//     char line_str[10];
//     char ch;
//     int i = 0;

//     // 读取每行单词，添加行号
//     while ((ch = bios_getchar()) != '\0') {
//         if (ch == '\n') {
//             buffer[i] = '\0'; // 结束当前单词

//             // 输出行号
//             itoa(line_number++, line_str);
//             bios_putstr(line_str);
//             bios_putchar(':');
//             bios_putchar(' ');

//             // 输出当前单词
//             bios_putstr(buffer);
//             bios_putchar('\n');

//             i = 0;
//         } else {
//             buffer[i++] = ch;
//         }
//     }

//     // 输出作者信息
//     bios_putstr("Author: PX\n");

//     return 0;
// }

// program4.c - 从共享内存读取单词并添加行号和作者信息
#include <kernel.h>
#define MAX_LEN 50
#define SHARED_MEM_ADDR  0x58000000   // 固定的共享内存地址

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
int str_cmp(const char *a, const char *b) {
    while (*a && (*a == *b)) {
        a++;
        b++;
    }
    return *(unsigned char *)a - *(unsigned char *)b;
}

int str_cpy(char *dest, const char *src) {
    int count = 0;
    while ((*dest++ = *src++) != '\0') {
        count++;  // 统计复制的字符数
    }
    return count;  // 返回复制的字符数
}


void itoa(int num, char *str) {
    int i = 0;
    if (num == 0) {
        str[i++] = '0';
        str[i] = '\0';
        return;
    }
    while (num > 0) {
        str[i++] = (num % 10) + '0';
        num /= 10;
    }
    str[i] = '\0';

    // 反转字符串
    int start = 0;
    int end = i - 1;
    while (start < end) {
        char temp = str[start];
        str[start] = str[end];
        str[end] = temp;
        start++;
        end--;
    }
}


int main() {
    char buffer[MAX_LEN * 100];
    char result[MAX_LEN * 100];
    int line_number = 1;
    int i = 0;

    // 从共享内存读取去重后的单词
    read_shared_str(buffer, sizeof(buffer));

    // 输出读取的字符串
    bios_putstr("Program 4 input:\n");
    bios_putstr(buffer);

    char *token = buffer;
    char line_num='1';
    while (*token != '\0') {
        char line_str[10];
        int j = 0;
        result[i++] = line_num;
        line_num++;
        result[i++] = ':'; 
        while (*token != '\n' && *token != '\0') {
               
            result[i++] = *token++;
        }
        result[i++] = '\n';
        if (*token == '\n') token++;
    } // 没有\0

    // 添加作者信息
    str_cpy(result + i, "Author: PX\n");

    // 将最终结果写回共享内存
    write_shared_str(result);

    // 输出最终结果
    bios_putstr("Program 4 output:\n");
    bios_putstr(result);

    return 0;
}



// #define SHARED_MEM_ADDR  0x58000000   // 固定的共享内存地址

// // 从固定内存地址读取字符串
// void read_shared_str(char *buffer, int max_len) {
//     char *src = (char *)SHARED_MEM_ADDR;
//     int i = 0;
//     while (*src != '\0' && i < max_len - 1) {
//         buffer[i++] = *src++;
//     }
//     buffer[i] = '\0';
// }

// // 将字符串写入固定内存地址
// void write_shared_str(const char *str) {
//     char *dest = (char *)SHARED_MEM_ADDR;
//     while (*str != '\0') {
//         *dest++ = *str++;
//     }
//     *dest = '\0';  // 添加字符串结束符
// }
