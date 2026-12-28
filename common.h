#ifndef SYS_H
#define SYS_H

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdbool.h>

typedef char** _ar;
typedef uint _arsize;

typedef struct
{
	bool asm_flag;
	bool obj;
	bool llvm;
	bool ir;
}
arg_flags;

extern arg_flags arg_flagref;

void* srealloc(void* pointer, uint size);
void* smalloc(uint size);
int sasprintf(char** pointer, const char* format, ...);
char* sstrdup(const char* value);

void ar_at(_ar *ary, char* data, int index, _arsize *arsize);
bool _isalnum(const char c);
void clear_buffer(char *buffer, uint *buffer_counter);
char* open_buffer(const char* file_name, uint* file_size);
bool _isbinary(char value);
bool isbinop (const char* value);
bool is_integer(const char* c);

#endif
