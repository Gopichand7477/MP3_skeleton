#include "mp3_header.h"
#include <stdlib.h>

// Function to edit the selected ID3 tag in an MP3 file
void edit(struct MP3 *mp3)
{
    // Open the original MP3 file in read-binary mode
    mp3->org_mp3_fptr = fopen(mp3->mp3_filename, "rb");

    // Check whether the original MP3 file is opened successfully
    if (mp3->org_mp3_fptr == NULL)
    {
        printf("Unable to open the Original file.\n");
        return;
    }

    // Create a temporary MP3 file in write-binary mode
    mp3->dup_mp3_fptr = fopen("temp.mp3", "wb");

    // Check whether the temporary file is created successfully
    if (mp3->dup_mp3_fptr == NULL)
    {
        printf("Unable to create Temporary file.\n");
        fclose(mp3->org_mp3_fptr);
        return;
    }

    // Declare an array to store the 10-byte ID3 header
    char header[10];

    // Read the ID3 header from the original MP3 file
    if (fread(header, 1, 10, mp3->org_mp3_fptr) != 10)
    {
        printf("Unable to Read ID3 header.\n");
        return;
    }

    // Copy the ID3 header into the temporary MP3 file
    if (fwrite(header, 1, 10, mp3->dup_mp3_fptr) != 10)
    {
        printf("Unable to write ID3 header.\n");
        return;
    }

    // Initialize the variable to store the ID3 tag size
    int tag_size = 0;

    int i;

    // Extract the tag size from the four synchsafe bytes
    for (i = 6; i < 10; i++)
    {
        tag_size = (tag_size << 7) | (header[i] & 0x7F);
    }

    // Initialize variables to track processed and new tag sizes
    int processed_size = 0;
    int new_tag_size = 0;

    // Process each ID3 frame until the complete tag is read
    while (processed_size < tag_size)
    {
        char tag[5];

        // Read the frame ID from the original MP3 file
        if (fread(tag, 1, 4, mp3->org_mp3_fptr) != 4)
        {
            return;
        }

         // Add the null character to terminate the frame ID string
        tag[4] = '\0';

        // Stop processing when an empty frame is encountered
        if (tag[0] == '\0')
        {
            break;
        }

        // Write the frame ID into the temporary MP3 file
        if (fwrite(tag, 1, 4, mp3->dup_mp3_fptr) != 4)
        {
            return;
        }

        // Declare arrays to store frame size and frame flags
        unsigned char size_bytes[4];
        unsigned char flags[2];

        int frame_size;
        int match = 0;

        // Read the four-byte frame size
        if (fread(size_bytes, 1, 4, mp3->org_mp3_fptr) != 4)
        {
            printf("Unable to read the size bytes.\n");
            return;
        }

        // Copy the frame size bytes into an integer variable
        memcpy(&frame_size, size_bytes, 4);

        // Read the two-byte frame flags
        if (fread(flags, 1, 2, mp3->org_mp3_fptr) != 2)
        {
            printf("Unable to read the frame flags.\n");
            return;
        }

         // Convert the frame size from big-endian to host byte order
        toggle_endianess(mp3, &frame_size);

        // Check whether the artist frame is selected for editing
        if (strcmp(mp3->edit_option, "-a") == 0 &&
            strcmp(tag, "TPE1") == 0)
        {
            match = 1;
        }

        // Check whether the album frame is selected for editing
        else if (strcmp(mp3->edit_option, "-A") == 0 &&
                 strcmp(tag, "TALB") == 0)
        {
            match = 1;
        }

        // Check whether the title frame is selected for editing
        else if (strcmp(mp3->edit_option, "-t") == 0 &&
                 strcmp(tag, "TIT2") == 0)
        {
            match = 1;
        }

        // Check whether the year frame is selected for editing
        else if (strcmp(mp3->edit_option, "-y") == 0 &&
                 strcmp(tag, "TYER") == 0)
        {
            match = 1;
        }

        // Check whether the content frame is selected for editing
        else if (strcmp(mp3->edit_option, "-m") == 0 &&
                 strcmp(tag, "TCON") == 0)
        {
            match = 1;
        }

        // Check whether the comment frame is selected for editing
        else if (strcmp(mp3->edit_option, "-c") == 0 &&
                 strcmp(tag, "COMM") == 0)
        {
            match = 1;
        }

        // Replace the selected frame with the new content
        if (match == 1)
        {
            // Handle the comment frame separately because it contains language and description fields
            if (strcmp(tag, "COMM") == 0)
            {
                // Declare an array to store the comment encoding and language information
                unsigned char prefix[5];

                // Read the existing comment prefix from the original file
                fread(prefix, 1, 5, mp3->org_mp3_fptr);

                // Skip the remaining old comment content
                fseek(mp3->org_mp3_fptr, frame_size - 5, SEEK_CUR);

                // Calculate the size of the new comment frame content
                int new_size = 5 + strlen(mp3->new_content);

                int temp_size = new_size;

                // Convert the new frame size into big-endian byte order
                toggle_endianess(mp3, &temp_size);

                // Write the new comment frame size
                if (fwrite(&temp_size, 1, 4, mp3->dup_mp3_fptr) != 4)
                {
                    printf("Unable to write the new frame size.\n");
                    return;
                }

                // Copy the original frame flags into the temporary file
                if (fwrite(flags, 1, 2, mp3->dup_mp3_fptr) != 2)
                {
                    printf("Unable to write frame flags\n");
                    return;
                }

                // Write the original comment prefix
                fwrite(prefix, 1, 5, mp3->dup_mp3_fptr);

                // Write the new comment content
                fwrite(mp3->new_content, 1, strlen(mp3->new_content),
                       mp3->dup_mp3_fptr);

                // Update the total size of the new ID3 tag
                new_tag_size += 10 + new_size;
            }
            else
            {
                // Skip old frame content in the original file
                fseek(mp3->org_mp3_fptr, frame_size, SEEK_CUR);

                // Calculate the size of the new frame content including encoding byte
                int new_size = strlen(mp3->new_content) + 1;

                int temp_size = new_size;

                // Convert the new frame size into big-endian byte order
                toggle_endianess(mp3, &temp_size);

                // Write the new frame size into the temporary file
                fwrite(&temp_size, 1, 4, mp3->dup_mp3_fptr);

                // Copy the original frame flags into the temporary file
                fwrite(flags, 1, 2, mp3->dup_mp3_fptr);

                 // Declare the encoding byte for the new text frame
                char encoding = 0;

                // Write the text encoding byte
                fwrite(&encoding, 1, 1, mp3->dup_mp3_fptr);

                 // Write the new text content into the temporary file
                fwrite(mp3->new_content, 1, strlen(mp3->new_content),
                       mp3->dup_mp3_fptr);

                // Update the total size of the new ID3 tag
                new_tag_size += 10 + new_size;
            }
        }
        else
        {
            // Copy the original frame size bytes into the temporary file
            if (fwrite(size_bytes, 1, 4, mp3->dup_mp3_fptr) != 4)
            {
                printf("Unable to write the size bytes.\n");
                return;
            }

            // Copy the original frame flags into the temporary file
            if (fwrite(flags, 1, 2, mp3->dup_mp3_fptr) != 2)
            {
                printf("Unable to write the frame flags.\n");
                return;
            }

            // Allocate memory to store the original frame content
            char *buffer = malloc(frame_size);

            // Check whether memory allocation is successful
            if (buffer == NULL)
            {
                printf("Malloc allocation failed.\n");
                return;
            }

            // Read the original frame content into the buffer
            if (fread(buffer, 1, (size_t)frame_size, mp3->org_mp3_fptr) != (size_t)frame_size)
            {
                printf("Unable to read frame content.\n");
                free(buffer);
                return;
            }

            // Update the total size of the copied ID3 tag
            new_tag_size += 10 + frame_size;

            // Write the original frame content into the temporary file
            if (fwrite(buffer, 1, (size_t)frame_size, mp3->dup_mp3_fptr) != (size_t)frame_size)
            {
                printf("Unable to write the frame content.\n");
                free(buffer);
                return;
            }

            // Release the dynamically allocated memory
            free(buffer);
        }

        // Update the total number of bytes processed
        processed_size += 10 + frame_size;
    }

    // Declare a buffer to copy the remaining MP3 audio data
    char buffer[8192];
    int bytes;

    // Move the file pointer to the beginning of the audio data
    fseek(mp3->org_mp3_fptr, 10 + tag_size, SEEK_SET);

    // Copy the remaining audio data from the original file to the temporary file
    while ((bytes = fread(buffer, 1, sizeof(buffer),
                          mp3->org_mp3_fptr)) > 0)
    {
        fwrite(buffer, 1, bytes, mp3->dup_mp3_fptr);
    }

    // Store the updated ID3 tag size
    int temp = new_tag_size;

    // Convert the new tag size into four synchsafe bytes
    for (int i = 9; i >= 6; i--)
    {
        header[i] = temp & 0x7F;
        temp >>= 7;
    }

    // Move the temporary file pointer to the ID3 header size field
    fseek(mp3->dup_mp3_fptr, 6, SEEK_SET);

    // Update the ID3 header with the new tag size
    fwrite(header + 6, 1, 4, mp3->dup_mp3_fptr);

    // Close both original and temporary MP3 files
    fclose(mp3->org_mp3_fptr);
    fclose(mp3->dup_mp3_fptr);

    // Remove the original MP3 file
    if (remove(mp3->mp3_filename) != 0)
    {
        printf("Unable to remove original file.\n");
        return;
    }

    // Rename the temporary file with the original MP3 filename
    if (rename("temp.mp3", mp3->mp3_filename) != 0)
    {
        printf("Unable to rename temporary file.\n");
        return;
    }

    // Display a success message after editing the MP3 tag
    printf("MP3 tag edited successfully.\n");
}