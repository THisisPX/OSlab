#include <common.h>
#include <asm.h>
#include <os/kernel.h>
#include <os/task.h>
#include <os/string.h>
#include <os/loader.h>
#include <type.h>

#define TASK_ENTRY_START 0x52000000
#define img_bootblock_info_entry 0x502001c0
#define TASK_OFFSET_BETWEEN 0x10000
#define DRAFT_ADDR 0x53000000     /// ???
#define TASK_BLOCK_SIZE_FIRM 15
#define VERSION_BUF 50
#define KERNEL_ADDR 0x50201000
#define SECTOR_SIZE 512
#define TASK_STRUCT_NBYTES 44
#define NBYTES2SEC(nbytes) (((nbytes) / SECTOR_SIZE) + ((nbytes) % SECTOR_SIZE != 0))
#define BATCH_TASK_NUM 4

uint16_t task_num;
int version = 2; // version must between 0 and 9
char buf[VERSION_BUF];

// Task info array
task_info_t tasks[TASK_MAXNUM];
uint32_t kernel_block_num;
short tasknum;
uint32_t end_of_task_context_free_addr;
uint32_t end_of_block;
uint32_t offset_in_last_block;
uint32_t sum_of_block_num;   // new define 
uint32_t nbytes_kernel;
uint32_t end_of_img_addr;

void batch_processing();
static void enter_app(uint32_t task_entrypoint)
{
    // asm volatile(
    //     "jalr   %0\n\t"
    //     :
    //     :"r"(task_entrypoint)
    //     :"ra"
    // );
    int (*app)() = (int (*)(void))task_entrypoint;
    app();

}
static int bss_check(void)
{
    for (int i = 0; i < VERSION_BUF; ++i)
    {
        if (buf[i] != 0)
        {
            return 0;
        }
    }
    return 1;
}

static void init_jmptab(void)
{
    volatile long (*(*jmptab))() = (volatile long (*(*))())KERNEL_JMPTAB_BASE;

    jmptab[CONSOLE_PUTSTR]  = (long (*)())port_write;
    jmptab[CONSOLE_PUTCHAR] = (long (*)())port_write_ch;
    jmptab[CONSOLE_GETCHAR] = (long (*)())port_read_ch;
    jmptab[SD_READ]         = (long (*)())sd_read;
    


}

static void init_task_info(void)
{
    // TODO: [p1-task4] Init 'tasks' array via reading app-info sector
    //NOTE: You need to get some related arguments from bootblock first
    kernel_block_num = *(uint32_t *)(img_bootblock_info_entry+ 0);

    tasknum = *(short *)(img_bootblock_info_entry + 4);

    end_of_task_context_free_addr =*(uint32_t *)(img_bootblock_info_entry + 6);

    end_of_block = *(uint32_t *)(img_bootblock_info_entry + 10);

    offset_in_last_block = *(uint32_t *)(img_bootblock_info_entry + 14);

    sum_of_block_num = *(uint32_t *)(img_bootblock_info_entry + 18);

    nbytes_kernel = *(uint32_t *)(img_bootblock_info_entry + 22);

    end_of_img_addr = *(uint32_t *)(img_bootblock_info_entry + 26);


    bios_sd_read(DRAFT_ADDR,  sum_of_block_num - NBYTES2SEC(end_of_task_context_free_addr) + 1, NBYTES2SEC(end_of_task_context_free_addr) - 1); // -1 because of id start at 0
    memcpy(tasks, DRAFT_ADDR + offset_in_last_block + 1, TASK_STRUCT_NBYTES * (tasknum + 1));
    // from 0 ???

    // bios_sd_read(DRAFT_ADDR,kernel_block_num,1); // block id 1
    // memcpy(KERNEL_ADDR,DRAFT_ADDR, nbytes_kernel);
    // int nfile = tasknum + 2; 

    // for (int i = 1 ; i < nfile; i++){
    //     if (i == 1){                 
    //         strcpy(tasks[i].task_name,*files);
    //     }

    //     // fwrite(&taskinfo[i].task_name, 32 * sizeof(char), 1, img);
    //     // fwrite(&taskinfo[i].task_entrypoint, sizeof(uint32_t), 1, img);
    //     // fwrite(&taskinfo[i].task_block_phyaddr_start, sizeof(uint32_t), 1, img);
    //     // fwrite(&taskinfo[i].task_block_phyaddr_end, sizeof(uint32_t), 1, img);

        
    // }
    



}

/************************************************************/
/* Do not touch this comment. Reserved for future projects. */
/************************************************************/

int main(void)
{
    // Check whether .bss section is set to zero
    int check = bss_check();

    // Init jump table provided by kernel and bios(ΦωΦ)
    init_jmptab();

    // Init task information (〃'▽'〃)
    init_task_info();

    // Output 'Hello OS!', bss check result and OS version
    char output_str[] = "bss check: _ version: _\n\r";
    char output_val[2] = {0};
    int i, output_val_pos = 0;

    output_val[0] = check ? 't' : 'f';
    output_val[1] = version + '0';  
    for (i = 0; i < sizeof(output_str); ++i)
    {
        buf[i] = output_str[i];
        if (buf[i] == '_')
        {
            buf[i] = output_val[output_val_pos++];
        }
    }

    bios_putstr("Hello OS!\n\r");
    bios_putstr(buf);
    

    // TODO: Load tasks by either task id [p1-task3] or task name [p1-task4],
    //   and then execute them.
    volatile long (*(*jmptab))() = (volatile long (*(*))())KERNEL_JMPTAB_BASE;
    long (*console_getchar)() = (long (*)(void))jmptab[CONSOLE_GETCHAR];
    long (*console_putchar)(const char) = (long (*)(const char))jmptab[CONSOLE_PUTCHAR];
    // int ch=-1;
    // while(ch == -1)
    //     ch= console_getchar();
    // console_putchar(ch);

    long c;
    int input_valid;
    int buf_number = 0;
    int task_id = 0;
    int load_addr_start = 1;
    char input_name[32];
    // while(1){
        // int i =0;
        // while ((c = bios_getchar()) == -1);
        // while(c != '\n')
        // {
        // input_name[i++] = c;
        // bios_putchar(c);
        // }

        // load_addr_start =  load_task_img(task_id);
        // if (load_addr_start == 0)
        // {
        //     bios_putstr("load failed");
        // }
        // break;
    while(1){
        task_id = 0;
        c= -1;
        if((c = bios_getchar()) != -1)
        {
            bios_putchar(c);

            if(c == '\t')
            {
                input_name[buf_number] = '\0';
                if (strcmp(input_name,"batch")==0){
                    batch_processing();
                    for (int num = 0; num < buf_number + 1; num++)
                        input_name[num] = '\0';
                    buf_number =0;
                    continue;

                }
                else{
                    long taskid_ret =  load_task_img(input_name,tasks,tasknum);
                    if (taskid_ret==0){
                        for (int num = 0; num <buf_number + 1; num++)
                        input_name[num] = '\0';
                        buf_number =0;
                        continue;
                    }
                    enter_app(tasks[taskid_ret].task_entrypoint);
                    for (int num = 0; num <buf_number + 1; num++)
                        input_name[num] = '\0';
                    buf_number =0;
                    continue;
                }
                // for(task_id = 0;task_id < task_num;task_id++)
                // {
                //     input_valid = strcmp(input_name,tasks[task_id].task_name);
                //     if(input_valid == 0)  //success match
                //         break;
                // }

                // if(input_valid == 0) 
                // {
                //     load_task_img(task_id,);
                //     enter_app(tasks[task_id].task_entrypoint);
                //     bios_putstr("$ ");
                // }
                // else
                //     bios_putstr("invalid name!\n$ ");
                // buf_number = 0;
            }
            else
                input_name[buf_number++] = c;
        }
        
    }

    // }
    // enter_app(load_addr_start);



    // Infinite while loop, where CPU stays in a low-power state (QAQQQQQQQQQQQ)
    while (1)
    {
        asm volatile("wfi");
    }

    return 0;
}


void batch_processing(){
    int task_batch_id[BATCH_TASK_NUM];
    for (int i =0; i< tasknum + 1 ;i++)
    {
        if (strcmp(tasks[i].task_name,"task1") == 0){
            task_batch_id[0] = i;
            load_task_img(tasks[i].task_name,tasks,tasknum);

        }
        else if (strcmp(tasks[i].task_name,"task2") == 0){
            task_batch_id[1] = i;
            load_task_img(tasks[i].task_name,tasks,tasknum);
        }
        else if (strcmp(tasks[i].task_name,"task3") == 0){
            task_batch_id[2] = i;
            load_task_img(tasks[i].task_name,tasks,tasknum);
        }
        else if (strcmp(tasks[i].task_name,"task4") == 0){
            task_batch_id[3] = i;
            load_task_img(tasks[i].task_name,tasks,tasknum);
        }
    }

    for (int i = 0; i < BATCH_TASK_NUM; i++){
        enter_app(tasks[task_batch_id[i]].task_entrypoint);
    }

}