/*
     File        : file.C

     Author      : Riccardo Bettati
     Modified    : 2021/11/28

     Description : Implementation of simple File class, with support for
                   sequential read/write operations.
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
#include "file.H"

/*--------------------------------------------------------------------------*/
/* CONSTRUCTOR/DESTRUCTOR */
/*--------------------------------------------------------------------------*/

File::File(FileSystem* _fs, int _id) {
    inode = _fs->LookupFile(_id);
    position = 0;
    _fs->disk->read(inode->block_no, block_cache);
}

File::~File() {
    // Save data to disk
    FileSystem* fs = inode->fs;
    fs->disk->write(inode->block_no, block_cache);
    fs->disk->write(0, (unsigned char*)fs->inodes);
}

/*--------------------------------------------------------------------------*/
/* FILE FUNCTIONS */
/*--------------------------------------------------------------------------*/

int File::Read(unsigned int _n, char *_buf) {
    Console::puts("reading from file\n");
    unsigned int count = 0;
    while(count < _n && position < inode->length){
        // Copy from cache into buffer
        _buf[count] = block_cache[position];
        position++;
        count++;
    }
    // return number of bytes read
    return count;
}

int File::Write(unsigned int _n, const char *_buf) {
    Console::puts("writing to file\n");
    unsigned int count = 0;
    while(count < _n && position < SimpleDisk::BLOCK_SIZE)
    {
        //copy from buffer into cache
        block_cache[position] = _buf[count];
        /*Position can change from each read and write operation*/
        position++;
        count++;
    }
    if (position > inode->length) inode->length = position;
    return count;
}

void File::Reset() {
    Console::puts("resetting file\n");
    /* Brings back the position to the initial (0) position*/
    position = 0;
}

bool File::EoF() {
    Console::puts("checking for EoF\n");
    // Return whether position equals the file length.
    Console::puts("FUNCTION NOT IMPLEMENTED\n");
    assert(false);
}
