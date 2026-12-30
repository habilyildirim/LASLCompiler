#ifndef INCLUDE_H
#define INCLUDE_H

#include <stddef.h>

/*
	top holds chars from the start of 
	the root file up to the include point

	middle holds chars from the include 
	point to the end of the included file

	bottom: holds chars from the end of the 
	included file to the end of the root file
*/

// Include parts
typedef struct
{
	char* top;
	char* middle;
	char* bottom;

	size_t topbuffer_size;
	size_t middlebuffer_size;
	size_t bottombuffer_size;

	size_t incfile_size;
}
incpart;

char* PPparse_include(char* rf, size_t rf_counter, size_t i);
void open_middlefile(char* path, incpart* part);
void sync_top(char* synced, size_t* i, incpart* part);
void get_bottom(char* rf, size_t start, size_t stop, incpart* part);
void clear_posstrg(incpart* part);

#endif
