#ifndef MACRO_H
#define MACRO_H

#include <stddef.h>

typedef struct
{
	char* name;
	char* value;
	size_t buffer_counter;
}
define;

char* find_define(const char* identifier, define* macro_buffer);
void handle_define(size_t start, size_t name_len, const char* value);
void PPparse_define(define* macro_buffer, char* rf, size_t rf_counter, size_t i);

#endif
