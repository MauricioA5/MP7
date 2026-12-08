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
    /*Allocate / copy disk + inodes*/
    disk = _disk;
    inodes = new Inode[MAX_INODES];
    // Read the inode table from block 0 into inode array
    disk->read(0, (unsigned char*)inodes);
    // Set inode file system pointers
    for (unsigned int i = 0; i < MAX_INODES; ++i) {
        inodes[i].fs = this;
    }
    // Allocate free blocks
    free_blocks = new unsigned char[SimpleDisk::BLOCK_SIZE];
    // Read the bitmap from block 1 into free_blocks.
    disk->read(1,(unsigned char*)free_blocks);

    // Mount() Succesful
    Console::puts("Disk Mounted\n");
    return true;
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
    /*Format() succesful*/
    Console::puts("Disk Formatted\n");
    return true;
}

Inode * FileSystem::LookupFile(int _file_id) {
    Console::puts("looking up file with id = "); Console::puti(_file_id); Console::puts("\n");
    // Look through occupied inodes for file ID.
    for (unsigned int i = 0; i < MAX_INODES; ++i) {
        if (inodes[i].id == _file_id) {
            return &inodes[i];
        }
    }
    return nullptr;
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
