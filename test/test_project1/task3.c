// // program3.c - 去重重复的单词
// #include <kernel.h>
// #define MAX_LEN 50

// int str_cmp(const char *a, const char *b);
// int str_cmp(const char *a, const char *b) {
//     while (*a && (*a == *b)) {
//         a++;
//         b++;
//     }
//     return *(unsigned char *)a - *(unsigned char *)b;
// }
// void str_cpy(char *dest, const char *src) {
//     while ((*dest++ = *src++) != '\0');
// }
// int main() {
//     char prev[MAX_LEN] = "";
//     char current[MAX_LEN];
//     char ch;
//     int i = 0;

//     // 读取输入并去重
//     while ((ch = bios_getchar()) != '\0') {
//         if (ch == '\n') {
//             current[i] = '\0'; // 当前单词结束

//             if (str_cmp(current, prev) != 0) { // 当前单词与之前的不同
//                 bios_putstr(current); // 输出当前单词
//                 bios_putchar('\n');
//                 str_cpy(prev, current); // 更新 prev
//             }
//             i = 0;
//         } else {
//             current[i++] = ch;
//         }
//     }

//     return 0;
// }



// #include <kernel.h>
// #define MAX_LEN 50

// // int str_cmp(const char *a, const char *b);
// // void str_cpy(char *dest, const char *src);

// int main() {
//     char buffer[MAX_LEN * 100];
//     char prev[MAX_LEN] = "";
//     char current[MAX_LEN];
//     char *token;
//     int i = 0;

//     // 从共享内存读取排序后的单词
//     read_shared_str(buffer, sizeof(buffer));

//     // 输出读取的字符串
//     bios_putstr("Program 3 input:\n");
//     bios_putstr(buffer);


//     char result[MAX_LEN * 100] = "";
//     token = buffer;
//     while (*token != '\0') {
//         int j = 0;
//         while (*token != '\n' && *token != '\0') {
//             current[j++] = *token++;
//         }
//         current[j] = '\0';
//         if (str_cmp(current, prev) != 0) {
//             str_cpy(result + i, current);
//             i = i + str_cpy(result + i, "\n");
//             str_cpy(prev, current);
//         }
//         if (*token == '\n') token++;
//     }

//     // 将去重结果写回共享内存
//     write_shared_str(result);

//     // 输出去重结果
//     bios_putstr("Program 3 output:\n");
//     bios_putstr(result);

//     return 0;
// }


#include <kernel.h>
#define MAX_WORDS 100
#define MAX_LEN 50
#define SHARED_MEM_ADDR  0x58000000   // 固定的共享内存地址

// // 从固定内存地址读取字符串
void read_shared_str(char *buffer, int max_len) {
    char *src = (char *)SHARED_MEM_ADDR;
    int i = 0;
    while (*src != '\0' && i < max_len - 1) {
        buffer[i++] = *src++;
    }
    buffer[i] = '\0';
}

// // 将字符串写入固定内存地址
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


int main() {
    char buffer[MAX_WORDS * MAX_LEN];
    char words[MAX_WORDS][MAX_LEN];
    int count = 0;
    char unique_words[MAX_WORDS][MAX_LEN];  // 存储去重后的单词
    int unique_count = 0;  // 去重后的单词计数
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

    // TODO: 进行单词去重
    // 
    //
    //
    //
     for (int j = 0; j < count; j++) {
        int is_unique = 1;
        // 检查是否已经在 unique_words 数组中
        for (int k = 0; k < unique_count; k++) {
            if (str_cmp(words[j], unique_words[k]) == 0) {
                is_unique = 0;
                break;
            }
        }
        // 如果是唯一的，添加到 unique_words 中
        if (is_unique) {
            str_cpy(unique_words[unique_count++], words[j]);
        }
    }

    buffer[0] = '\0';
    i = 0;
    for (int j = 0; j < unique_count; j++) {
        i += str_cpy(buffer + i, unique_words[j]);
        i += str_cpy(buffer + i, "\n");
    }

    write_shared_str(buffer);

    // 输出去重后的结果
    bios_putstr("Program 3 output:\n");
    bios_putstr(buffer);

    return 0;

}

// char buffer[MAX_LEN * 100];
    // char prev[MAX_LEN] = "";
    // char current[MAX_LEN];
    // char *token;
    // int i = 0;

    // // 从共享内存读取排序后的单词
    // read_shared_str(buffer, sizeof(buffer));

    // // 输出读取的字符串
    // bios_putstr("Program 3 input:\n");
    // bios_putstr(buffer);

    // char result[MAX_LEN * 100] = "";
    // token = buffer;
    // while (*token != '\0') {
    //     int j = 0;
    //     while (*token != '\n' && *token != '\0') {
    //         current[j++] = *token++;
    //     }
    //     current[j] = '\0';
    //     if (str_cmp(current, prev) != 0) {
    //         str_cpy(result + i, current);
    //         i = i + str_cpy(result + i, "\n");
    //         str_cpy(prev, current);
    //     }
    //     if (*token == '\n') token++;
    // }

    // // 将去重结果写回共享内存
    // write_shared_str(result);

    // // 输出去重结果
    // bios_putstr("Program 3 output:\n");
    // bios_putstr(result);

    // return 0;