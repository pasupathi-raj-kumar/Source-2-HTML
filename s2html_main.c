#include <stdio.h>
#include <string.h>
#include "s2html_event.h"
#include "s2html_conv.h"


/********** main **********/

int main (int argc, char *argv[])
{
	FILE * sfp, *dfp; // source and destination file descriptors 
	pevent_t *event;
	char dest_file[100];

	if(argc < 2)
	{
		printf("\nError ! please enter file name and mode\n");
		printf("Usage: <executable> <file name> \n");
		printf("Example : ./a.out abc.txt\n\n");
		return 1;
	}
#ifdef DEBUG
	printf("File to be opened : %s\n", argv[1]);
#endif

	/* opnen the file */

	if(NULL == (sfp = fopen(argv[1], "r")))
	{
		printf("Error! File %s could not be opened\n", argv[1]);
		return 2;
	}
	/* Check for output file */
	if (argc > 2)
	{
		/* Validate that the output file name has .html extension */
		size_t len = strlen(argv[2]);
		if (len < 5 || strcmp(argv[2] + len - 5, ".html") != 0)
		{
			printf("Error! Output file name '%s' must have a .html extension.\n", argv[2]);
			printf("Example : ./a.out source.c output.html\n");
			fclose(sfp);
			return 4;
		}
		/* Use the provided name as-is (already has .html) */
		snprintf(dest_file, sizeof(dest_file), "%s", argv[2]);
	}
	else
	{
		snprintf(dest_file, sizeof(dest_file), "%s", "default.html");
	}
	/* open dest file */
	if (NULL == (dfp = fopen(dest_file, "w")))
	{
		printf("Error! could not create %s output file\n", dest_file);
		fclose(sfp); /* BUG FIX: close source file before returning */
		return 3;
	}

	/* write HTML starting Tags */
	html_begin(dfp, HTML_OPEN);

	/* Read from src file convert into html and write to dest file */

	do
	{
		event = get_parser_event(sfp);
		/* call sourc_to_html */
		source_to_html(dfp, event);
//		printf("In main : Event = %d\n", event);
	} while (event->type != PEVENT_EOF);

	/* Call start_or_end_conv function for ending the convertation */
	html_end(dfp, HTML_CLOSE);
	
	printf("\nOutput file %s generated\n", dest_file);
/* close file */
	fclose(sfp);
	fclose(dfp);

	return 0;
 }
