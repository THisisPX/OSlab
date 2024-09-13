#include <assert.h>
#include <elf.h>
#include <errno.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define IMAGE_FILE "./image"
#define ARGS "[--extended] [--vm] <bootblock> <executable-file> ..."

#define SECTOR_SIZE 512
#define BOOT_LOADER_SIG_OFFSET 0x1fe
#define OS_SIZE_LOC (BOOT_LOADER_SIG_OFFSET - 2)
#define BOOT_LOADER_SIG_1 0x55
#define BOOT_LOADER_SIG_2 0xaa

#define TASK_ENTRY_START 0x52000000

#define TASK_OFFSET_BETWEEN 0x10000

#define TASK_BLOCK_SIZE_FIRM 15

#define NBYTES2SEC(nbytes) (((nbytes) / SECTOR_SIZE) + ((nbytes) % SECTOR_SIZE != 0))

/* TODO: [p1-task4] design your own task_info_t */
typedef struct {
    char        task_name[32];
    uint32_t    task_block_phyaddr_start;
    uint32_t    task_block_phyaddr_end;
    uint32_t    task_entrypoint;

} task_info_t;

#define TASK_MAXNUM 16
static task_info_t taskinfo[TASK_MAXNUM];

/* structure to store command line options */
static struct {
    int vm;
    int extended;
} options;

/* prototypes of local functions */
static void create_image(int nfiles, char *files[]);
static void error(char *fmt, ...);
static void read_ehdr(Elf64_Ehdr *ehdr, FILE *fp);
static void read_phdr(Elf64_Phdr *phdr, FILE *fp, int ph, Elf64_Ehdr ehdr);
static uint64_t get_entrypoint(Elf64_Ehdr ehdr);
static uint32_t get_filesz(Elf64_Phdr phdr);
static uint32_t get_memsz(Elf64_Phdr phdr);
static void write_segment(Elf64_Phdr phdr, FILE *fp, FILE *img, int *phyaddr);
static void write_padding(FILE *img, int *phyaddr, int new_phyaddr);
static void write_img_info(int nbytes_kernel, task_info_t *taskinfo,
                           short tasknum, FILE *img);

int main(int argc, char **argv)
{
    char *progname = argv[0];

    /* process command line options */
    options.vm = 0;
    options.extended = 0;
    while ((argc > 1) && (argv[1][0] == '-') && (argv[1][1] == '-')) {
        char *option = &argv[1][2];

        if (strcmp(option, "vm") == 0) {
            options.vm = 1;
        } else if (strcmp(option, "extended") == 0) {
            options.extended = 1;
        } else {
            error("%s: invalid option\nusage: %s %s\n", progname,
                  progname, ARGS);
        }
        argc--;
        argv++;
    }
    if (options.vm == 1) {
        error("%s: option --vm not implemented\n", progname);
    }
    if (argc < 3) {
        /* at least 3 args (createimage bootblock main) */
        error("usage: %s %s\n", progname, ARGS);
    }
    create_image(argc - 1, argv + 1);
    return 0;
}

/* TODO: [p1-task4] assign your task_info_t somewhere in 'create_image' */
static void create_image(int nfiles, char *files[])
{
    int tasknum = nfiles - 2;
    int nbytes_kernel = 0;
    int phyaddr = 0;
    FILE *fp = NULL, *img = NULL;
    Elf64_Ehdr ehdr;
    Elf64_Phdr phdr;

    /* open the image file */
    img = fopen(IMAGE_FILE, "w");
    assert(img != NULL);

    /* for each input file */
    for (int fidx = 0; fidx < nfiles; ++fidx) {

        int taskidx = fidx - 2;
        int start_file =  phyaddr;
        /* open input file */
        fp = fopen(*files, "r");
        assert(fp != NULL);

        /* read ELF header */
        read_ehdr(&ehdr, fp);
        printf("0x%04lx: %s\n", ehdr.e_entry, *files);
        
        /* for each program header */
        for (int ph = 0; ph < ehdr.e_phnum; ph++) {

            /* read program header */
            read_phdr(&phdr, fp, ph, ehdr);

            if (phdr.p_type != PT_LOAD) continue;

            /* write segment to the image */
            write_segment(phdr, fp, img, &phyaddr);

            /* update nbytes_kernel */
            if (strcmp(*files, "main") == 0) {
                nbytes_kernel += get_filesz(phdr);
            }
        }
        
        int  end_file = phyaddr;
        
        // taskinfo[fidx].task_nbytes = end_file-start_file;
       
        /* write padding bytes */
        /**
         * TODO:
         * 1. [p1-task3] do padding so that the kernel and every app program
         *  occupies the same number of sectors
         *
         * 2. [p1-task4] only padding bootblock is allowed!
         */
        

        if (strcmp(*files, "bootblock") == 0) {
            write_padding(img, &phyaddr, SECTOR_SIZE);
        }
        strcpy(taskinfo[fidx].task_name,*files);
        printf("the file task name is  %s\n", *files);
        taskinfo[fidx].task_block_phyaddr_start = start_file;
        taskinfo[fidx].task_block_phyaddr_end = end_file;
        taskinfo[fidx].task_entrypoint =  TASK_ENTRY_START + TASK_OFFSET_BETWEEN * fidx;
        printf("the file start at %#x, end at %#x\n",start_file,end_file);
        printf("this file will be  %#x\n",taskinfo[fidx].task_entrypoint);
        

        //     write_padding(img, &phyaddr,  SECTOR_SIZE + 15 * fidx * SECTOR_SIZE);

        // }
        fclose(fp);
        files++;
    }
    write_img_info(nbytes_kernel, taskinfo, tasknum, img);

    fclose(img);
}

static void read_ehdr(Elf64_Ehdr * ehdr, FILE * fp)
{
    int ret;

    ret = fread(ehdr, sizeof(*ehdr), 1, fp);
    assert(ret == 1);
    assert(ehdr->e_ident[EI_MAG1] == 'E');
    assert(ehdr->e_ident[EI_MAG2] == 'L');
    assert(ehdr->e_ident[EI_MAG3] == 'F');
}

static void read_phdr(Elf64_Phdr * phdr, FILE * fp, int ph,
                      Elf64_Ehdr ehdr)
{
    int ret;

    fseek(fp, ehdr.e_phoff + ph * ehdr.e_phentsize, SEEK_SET);
    ret = fread(phdr, sizeof(*phdr), 1, fp);
    assert(ret == 1);
    if (options.extended == 1) {
        printf("\tsegment %d\n", ph);
        printf("\t\toffset 0x%04lx", phdr->p_offset);
        printf("\t\tvaddr 0x%04lx\n", phdr->p_vaddr);
        printf("\t\tfilesz 0x%04lx", phdr->p_filesz);
        printf("\t\tmemsz 0x%04lx\n", phdr->p_memsz);
    }
}

static uint64_t get_entrypoint(Elf64_Ehdr ehdr)
{
    return ehdr.e_entry;
}

static uint32_t get_filesz(Elf64_Phdr phdr)
{
    return phdr.p_filesz;
}

static uint32_t get_memsz(Elf64_Phdr phdr)
{
    return phdr.p_memsz;
}

static void write_segment(Elf64_Phdr phdr, FILE *fp, FILE *img, int *phyaddr)
{
    if (phdr.p_memsz != 0 && phdr.p_type == PT_LOAD) {
        /* write the segment itself */
        /* NOTE: expansion of .bss should be done by kernel or runtime env! */
        if (options.extended == 1) {
            printf("\t\twriting 0x%04lx bytes\n", phdr.p_filesz);
        }
        fseek(fp, phdr.p_offset, SEEK_SET);
        while (phdr.p_filesz-- > 0) {
            fputc(fgetc(fp), img);
            (*phyaddr)++;
        }
    }
}

static void write_padding(FILE *img, int *phyaddr, int new_phyaddr)
{
    if (options.extended == 1 && *phyaddr < new_phyaddr) {
        printf("\t\twrite 0x%04x bytes for padding\n", new_phyaddr - *phyaddr);
    }

    while (*phyaddr < new_phyaddr) {
        fputc(0, img);
        (*phyaddr)++;
    }
}

static void write_img_info(int nbytes_kernel, task_info_t *taskinfo,
                           short tasknum, FILE * img)
{
    // TODO: [p1-task3] & [p1-task4] write image info to some certain places
    // NOTE: os size, infomation about app-info sector(s) ...
    // fseek(img, OS_SIZE_LOC,SEEK_SET);
                                        //   place img into the second sector
    fseek(img, SECTOR_SIZE,SEEK_SET);
    fseek(img,-64, SEEK_CUR); 
    int kernel_block_num;
    kernel_block_num     =  NBYTES2SEC(nbytes_kernel);
    int nfile = tasknum + 2;   //  sum of file
    int end_of_task_context =   taskinfo[nfile - 1].task_block_phyaddr_end; // last task end addr  
    int end_of_task_context_free_addr = end_of_task_context + 1; // last task addr that is free
    int end_of_block = NBYTES2SEC(end_of_task_context);    // last task block  
    int offset_in_last_block = end_of_task_context - (end_of_block - 1) * SECTOR_SIZE; //

    int sum_of_block_num = NBYTES2SEC(end_of_task_context + 44 * (tasknum + 1)) ; // +1 means kernel
    int end_of_img_addr = end_of_task_context + 44 * (tasknum + 1) ;  // careful about the data 

    fwrite(&kernel_block_num, sizeof(int), 1, img);   // write nbytes_kernel at img
    fwrite(&tasknum, sizeof(short), 1, img);
    fwrite(&end_of_task_context_free_addr, sizeof(uint32_t), 1, img);
    fwrite(&end_of_block, sizeof(uint32_t), 1, img);
    fwrite(&offset_in_last_block, sizeof(uint32_t), 1, img);
    fwrite(&sum_of_block_num, sizeof(uint32_t), 1, img);
    fwrite(&nbytes_kernel, sizeof(uint32_t), 1, img);
    fwrite(&end_of_img_addr, sizeof(uint32_t), 1, img);

    printf("kernel_block_num: %d\n", kernel_block_num);  
    printf("tasknum: %hd\n", tasknum);  // 注意：使用%hd来打印short类型  
    printf("end_of_task_context_free_addr: %u\n", end_of_task_context_free_addr);  
    printf("end_of_block: %u\n", end_of_block);  
    printf("offset_in_last_block: %u\n", offset_in_last_block);  
    printf("sum_of_block_num: %u\n", sum_of_block_num);  
    printf("nbytes_kernel: %u\n", nbytes_kernel);  
    printf("end_of_img_addr: %u\n", end_of_img_addr); 

    fseek(img, end_of_task_context_free_addr,SEEK_SET); // ? +1
    for (int i = 1 ; i < nfile; i++){     //  only task
        fwrite(&taskinfo[i].task_name, 32 * sizeof(char), 1, img);
        
        fwrite(&taskinfo[i].task_block_phyaddr_start, sizeof(uint32_t), 1, img);
        fwrite(&taskinfo[i].task_block_phyaddr_end, sizeof(uint32_t), 1, img);
        fwrite(&taskinfo[i].task_entrypoint, sizeof(uint32_t), 1, img);
    }





    
    
        
}

/* print an error message and exit */
static void error(char *fmt, ...)
{
    va_list args;

    va_start(args, fmt);
    vfprintf(stderr, fmt, args);
    va_end(args);
    if (errno != 0) {
        perror(NULL);
    }
    exit(EXIT_FAILURE);
}
