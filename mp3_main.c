/* Name: N. Gopi chand
Date: 11-11-2026
batch: 26018B
discription: MP3 Tag Reader and Editor – Project Description

1. MP3 Tag Reader and Editor is a C programming project used to read and modify MP3 file metadata.
2. It works with ID3 tags stored inside MP3 audio files.
3. The project provides two main operations: View and Edit.
4. The View operation displays the metadata of an MP3 file.
5. It reads information such as song title, artist, album, year, genre, and comments.
6. The Edit operation allows users to modify selected MP3 tag information.
7. Command-line arguments are used to select the required operation.
8. File handling functions are used to read and write MP3 data in binary mode.
9. Frame IDs are used to identify different metadata fields.
10. Bitwise operations are used to handle ID3 tag sizes and byte conversion.
11. A temporary file is created to store the modified MP3 data.
12. The original audio data and unchanged metadata are preserved during editing.
13. The updated ID3 header is written with the new tag size.
14. Dynamic memory allocation is used to handle frame data.
15. This project improves knowledge of C programming, pointers, structures, file handling, and bitwise operations.*/
#include "mp3_header.h"

int main(int argc, char *argv[])
{
    struct MP3 mp3 = {0};

    int ret = validate_cla(argc, argv, &mp3);

    if (ret == VIEW)
    {
        view(&mp3);
    }
    else if (ret == EDIT)
    {
        edit(&mp3);
    }

    return 0;
}