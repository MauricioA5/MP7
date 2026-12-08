/*
     File        : file_system.C

     Author      : Riccardo Bettati
     Modified    : 2021/11/28

     Description : Implementation of simple File System class.
                   Has support for numerical file identifiers.
 */

/*--------------------------------------------------------------------------*/
/* DEFINES */
/*--------------------------------------------------------------------------*/

    /* -- (none) -- */

/*--------------------------------------------------------------------------*/
/* INCLUDES */
/*--------------------------------------------------------------------------*/

#include "assert.H"
#include "console.H"
#include "file_system.H"

/*--------------------------------------------------------------------------*/
/* CLASS Inode */
/*--------------------------------------------------------------------------*/

/* You may need to add a few functions, for example to help read and store 
   inodes from and to disk. */

/*--------------------------------------------------------------------------*/
/* CLASS FileSystem */
/*--------------------------------------------------------------------------*/

/*--------------------------------------------------------------------------*/
/* CONSTRUCTOR */
/*--------------------------------------------------------------------------*/

FileSystem::FileSystem() {
    disk = nullptr;
    size = 0;
    inodes = nullptr;
    free_blocks = nullptr;
    Console::puts("File system has been initialized");
}

FileSystem::~FileSystem() {
    Console::puts("unmounting file system\n");
    /* Make sure that the inode list and the free list are saved. */
    Console::puts("FUNCTION NOT IMPLEMENTED\n");
    assert(false);
}


/*--------------------------------------------------------------------------*/
/* FILE SYSTEM FUNCTIONS */
/*--------------------------------------------------------------------------*/


bool FileSystem::Mount(SimpleDisk * _disk) {
    Console::puts("mounting file system from disk\n");
    // Save _disk in the disk member.
    // Allocate MAX_INODES entries for inodes and one block of bytes for free_blocks.
    // Read block 0 into inodes.
    // Set each inode's fs pointer to this file system.
    // Read block 1 into free_blocks.
    // Return true.
    Console::puts("FUNCTION NOT IMPLEMENTED\n");
    assert(false);
}

bool FileSystem::Format(SimpleDisk * _disk, unsigned int _size) { // static!
    Console::puts("Formatting disk\n");
    // Calculate how many disk blocks fit in _size.
    unsigned int num_blocks = _size / SimpleDisk::BLOCK_SIZE;
    // Make inode table and mark all entries as unused (-1)
    Inode table[MAX_INODES] = {};
    for(auto& entry: table){entry.id = -1;}
    // Write the empty inode table to block 0.
    _disk->write(0, (unsigned char*)table);
    // Free block bitmap: Start everything as used
    unsigned char bitmap[SimpleDisk::BLOCK_SIZE];
    for(auto& entry: bitmap){entry = 0xFF;} // all bits marked as used
    // Leave 0 & 1 for metadata, free based on number of blocks
    for(unsigned int block = 2; block < num_blocks; ++block){
        bitmap[block / 8] &= ~(1u << (block % 8)); // not and
    }
    // Write the bitmap to block 1.
    _disk->write(1,bitmap);
    /*Succesfully completed*/
    Console::puts("Disk Formatted\n");
    return true;
}

Inode * FileSystem::LookupFile(int _file_id) {
    Console::puts("looking up file with id = "); Console::puti(_file_id); Console::puts("\n");
    /* Here you go through the inode list to find the file. */
    Console::puts("FUNCTION NOT IMPLEMENTED\n");
    assert(false);
}

bool FileSystem::CreateFile(int _file_id) {
    Console::puts("creating file with id:"); Console::puti(_file_id); Console::puts("\n");
    /* Here you check if the file exists already. If so, throw an error.
       Then get yourself a free inode and initialize all the data needed for the
       new file. After this function there will be a new file on disk. */
    Console::puts("FUNCTION NOT IMPLEMENTED\n");
    assert(false);
}

bool FileSystem::DeleteFile(int _file_id) {
    Console::puts("deleting file with id:"); Console::puti(_file_id); Console::puts("\n");
    /* First, check if the file exists. If not, throw an error. 
       Then free all blocks that belong to the file and delete/invalidate 
       (depending on your implementation of the inode list) the inode. */
    Console::puts("FUNCTION NOT IMPLEMENTED\n");
    assert(false);
}
