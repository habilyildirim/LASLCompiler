#ifndef SYS_H
#define SYS_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>

typedef char** _ar;
typedef size_t _arsize;

typedef struct
{
	bool asm_flag;
	bool obj;
	bool llvm;
	bool ir;
}
arg_flags;

extern arg_flags arg_flagref;

void* srealloc(void* pointer, size_t size);
void* smalloc(size_t size);
int sasprintf(char** pointer, const char* format, ...);
char* sstrdup(const char* value);

bool _isalnum(const char c);
void clear_buffer(char *buffer, size_t *buffer_counter);
char* open_buffer(const char* file_name, size_t* file_size);
bool _isbinary(char value);
bool isbinop (const char* value);
bool is_integer(const char* c);

#endif
