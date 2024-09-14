// // program1.c - 输出多行字符串
// // program1.c - 输出多行字符串
// #include <kernel.h>

// int main() {
//     // 定义单词列表
//     char *words[] = {"apple", "banana", "orange", "apple", "grape", "banana"};
//     int num_words = sizeof(words) / sizeof(words[0]);

//     // 输出每个单词，并加上换行符
//     for (int i = 0; i < num_words; i++) {
//         bios_putstr(words[i]);
//         bios_putchar('\n'); // 输出换行符
//     }

//     return 0;
// }
#include <kernel.h>
// #include <string.h>
#define SHARED_MEM_ADDR  0x58000000   // 固定的共享内存地址

// 从固定内存地址读取字符串
void read_shared_str(char *buffer, int max_len) {
    char *src = (char *)SHARED_MEM_ADDR;
    int i = 0;
    while (*src != '\0' && i < max_len - 1) {
        buffer[i++] = *src++;
    }
    buffer[i] = '\0';
    // memcpy(buffer, (char *)SHARED_MEM_ADDR, max_len);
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
int str_cmp(const char *a, const char *b) {
    while (*a && (*a == *b)) {
        a++;
        b++;
    }
    return *(unsigned char *)a - *(unsigned char *)b;
}

// 简单的字符串复制函数
int str_cpy(char *dest, const char *src) {
    int count = 0;
    while ((*dest++ = *src++) != '\0') {
        count++;  // 统计复制的字符数
    }
    return count;  // 返回复制的字符数
}

int main() {
    // 定义要输出的单词列表
    char *words = "a\napple\nbanana\norange\napple\ngrape\nbanana\naa\nb\n";

    // 将字符串写入共享内存
    write_shared_str(words);

    // 输出结果到屏幕
    bios_putstr("Program 1 output:\n");
    bios_putstr(words);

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