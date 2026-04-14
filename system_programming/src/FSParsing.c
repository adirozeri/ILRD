#include <ext2fs/ext2_fs.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>

#define BASE_OFFSET 1024

int main() {
    int fd;
    struct ext2_super_block super;
    struct ext2_group_desc group;
    struct ext2_inode inode;
    int target_inode = 12; // Specifically looking for stdbit.h content. i know its here

    fd = open("/dev/ram0", O_RDONLY);
    if (fd < 0) return 1;

    // 1. Get filesystem metadata
    pread(fd, &super, sizeof(super), BASE_OFFSET);
    unsigned int block_size = 1024 << super.s_log_block_size;
    
    // 2. Get Group Descriptor to find the Inode Table
    unsigned int gdt_offset = (super.s_first_data_block + 1) * block_size;
    pread(fd, &group, sizeof(group), gdt_offset);

    // 3. Locate Inode 12
    unsigned int inode_table_offset = (group.bg_inode_table * block_size);
    unsigned int target_offset = inode_table_offset + ((target_inode - 1) * super.s_inode_size);
    
    pread(fd, &inode, sizeof(inode), target_offset);


    // 4. Read the data blocks
    unsigned char *block_buffer = malloc(block_size);
    unsigned int remaining_bytes = inode.i_size;

    for (int i = 0; i < 12 && remaining_bytes > 0; i++) {
        unsigned int block_ptr = inode.i_block[i];
        if (block_ptr == 0) break;

        unsigned int bytes_to_read = (remaining_bytes < block_size) ? remaining_bytes : block_size;
        
        pread(fd, block_buffer, bytes_to_read, (unsigned long)block_ptr * block_size);
        
        write(STDOUT_FILENO, block_buffer, bytes_to_read);
        
        remaining_bytes -= bytes_to_read;
    }


    free(block_buffer);
    close(fd);
    return 0;
}