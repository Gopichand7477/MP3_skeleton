#include "mp3_header.h"

// Function to validate command-line arguments and identify the operation
int validate_cla(int argc, char *argv[], struct MP3 *mp3)
{
	// Check whether any command-line arguments are provided
    if( argc == 1 )
    {
		printf("------------------------------------------------------------------------------\n");
		printf("ERROR: ./a.out : INVALID ARGUMENTS\n");
		printf("USAGE : To view please pass like: ./a.out -v mp3filename\n");
		printf("To edit please pass like: ./a.out -e -t/-a/-A/-m/-y/-c changing_text mp3filename\n");
		printf("To get help pass like : ./a.out --help\n");
		printf("------------------------------------------------------------------------------\n");
		return 0;
    }

	// Display help information when --help option is passed
    if( (strcmp(argv[1], "--help") == 0) )
    {
		printf("------------------------------->HELP<-----------------------------------------\n");
		printf("1. -v -> to view mp3 file contents\n");
		printf("2. -e -> to edit mp3 file contents\n");
		printf("\t\t2.1. -t -> to edit song title\n");
		printf("\t\t2.2. -a -> to edit artist name\n");
		printf("\t\t2.3. -A -> to edit album name\n");
		printf("\t\t2.4. -y -> to edit year\n");
		printf("\t\t2.5. -m -> to edit content\n");
		printf("\t\t2.6. -c -> to edit comment\n");
		printf("------------------------------------------------------------------------------\n");
		return 0; 
    }

	// Check whether the user selected the view operation
    if(!strcmp(argv[1], "-v"))
    {
		// Validate the number of arguments for viewing an MP3 file
		if(argc == 3)
		{
			// Check whether the given filename has the .mp3 extension
			if(strrchr(argv[2], '.') != NULL && strcmp(strrchr(argv[2], '.'), ".mp3") == 0)
			{
				// Store the MP3 filename in the structure
				mp3->mp3_filename=argv[2];
				return VIEW;
			}
			else{
				// Display an error for an invalid file extension
				printf("ERROR-> Invalid extension.\n");
				return 0;
			}
		}	
		else
		{
			// Display an error when the argument count is incorrect
			printf("ERROR-> Arguments must be 3 only.\n");
			return 0;
		}
	}
    // Check whether the user selected the edit operation
    if (strcmp(argv[1], "-e") == 0)
	{
		// Validate the number of arguments for editing an MP3 file
		if (argc != 5)
		{
			printf("ERROR: Invalid edit arguments\n");
			return 0;
		}

		// Validate the editing option provided by the user
		if (strcmp(argv[2], "-t") != 0 &&
			strcmp(argv[2], "-a") != 0 &&
			strcmp(argv[2], "-A") != 0 &&
			strcmp(argv[2], "-y") != 0 &&
			strcmp(argv[2], "-m") != 0 &&
			strcmp(argv[2], "-c") != 0)
		{
			printf("ERROR: Invalid edit option\n");
			return 0;
		}

		// Return EDIT to indicate that the edit operation is selected
		mp3->edit_option = argv[2];
		mp3->new_content = argv[3];
		mp3->mp3_filename = argv[4];

		// Return EDIT to indicate that the edit operation is selected
		return EDIT;
	}
	// Return zero when an invalid operation is provided
	return 0;
}

// Function to convert the byte order of an integer from little-endian to big-endian
void toggle_endianess(struct MP3 *mp3, int *size)
{
	// Avoid unused parameter warning
	(void)mp3;
	
	// Reverse the byte order of the given integer using bitwise operations
	*size = ((*size & 0x000000FF) << 24) |
			((*size & 0x0000FF00) << 8)  |
			((*size & 0x00FF0000) >> 8)  |
			((*size & 0xFF000000) >> 24);
}