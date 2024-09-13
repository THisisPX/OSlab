#include <os/task.h>
#include <os/string.h>
#include <os/kernel.h>
#include <type.h>
#include <task_addr.h>
#define TASK_ENTRY_START 0x52000000

#define TASK_OFFSET_BETWEEN 0x10000

#define TASK_BLOCK_SIZE_FIRM 15
#define DRAFT_ADDR 0x53000000
#define SECTOR_SIZE 512
#define NBYTES2SEC(nbytes) (((nbytes) / SECTOR_SIZE) + ((nbytes) % SECTOR_SIZE != 0))
uint64_t load_task_img(char *taskname,task_info_t *tasks, int tasknum) // new argv
{
    /**
     * TODO:
     * 1. [p1-task3] load task from image via task id, and return its entrypoint
     * 2. [p1-task4] load task via task name, thus the arg should be 'char *taskname'
     */
    // extern task_info_t tasks[TASK_MAXNUM];
    int taskid = 1;
    // strcmp(buf,tasks[task_id].task_name)
    while (1)
    {
        if (strcmp_my(tasks[taskid].task_name,taskname) == 0){
            int start_block_addr = tasks[taskid].task_block_phyaddr_start;
            int end_block_addr = tasks[taskid].task_block_phyaddr_end;
            int offset_in_start_block = start_block_addr - SECTOR_SIZE * (NBYTES2SEC(start_block_addr) - 1);
            int task_size_bytes = end_block_addr - start_block_addr +1 ; // 植树问题所以＋1
            int block_num = NBYTES2SEC(end_block_addr)- NBYTES2SEC(start_block_addr) + 1;
            int block_id = NBYTES2SEC(start_block_addr) -1;
            bios_sd_read(DRAFT_ADDR,block_num , block_id);
            memcpy(tasks[taskid].task_entrypoint , DRAFT_ADDR + offset_in_start_block, task_size_bytes);
            return taskid;

        }
        else if (taskid >= tasknum){
            bios_putstr("invalid task name\n");
            return 0;
        }
        else {
            taskid++;
        }
    }

    // if (taskid < TASK_MAXNUM ){   // ??
  
        
    //     // unsigned int task_entry =  0x52000000;

    //     // unsigned int task_offset_between = 0x10000;

    //     unsigned int task_entry_target = TASK_ENTRY_START + taskid* TASK_OFFSET_BETWEEN;
    //     unsigned int block_id =  1 + TASK_BLOCK_SIZE_FIRM + TASK_BLOCK_SIZE_FIRM * taskid;
        
    //     bios_sd_read(task_entry_target, TASK_BLOCK_SIZE_FIRM , block_id);
    //     return task_entry_target;
        
    // }
    // else {
    //     return  0;
    // }

}


int strcmp_my(const char *str1, const char *str2)
{
    while (*str1 && *str2) {
        if (*str1 != *str2) {
            return (*str1) - (*str2);
        }
        ++str1;
        ++str2;
    }
    return (*str1) - (*str2);
}