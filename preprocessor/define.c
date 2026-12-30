#include <string.h>
#include <stdlib.h>

#include "define.h"
#include "preprocessor.h"

char* find_define(const char* identifier, define *macro_buffer)
{
	for (size_t i = 0; i < (*macro_buffer).buffer_counter; i++)
	{
		if (strcmp(identifier, macro_buffer[i].name) == 0)
			return macro_buffer[i].value;
	}

	return NULL;
}

void handle_define(size_t start, size_t name_len, const char* value)
{
    const char* tail = root_file + start + name_len;
    size_t value_len = strlen(value);
    size_t tail_len = strlen(tail);

    char* result = smalloc(start + value_len + tail_len + 1);
    memcpy(result, root_file, start);
    memcpy(result + start, value, value_len);
    memcpy(result + start + value_len, tail, tail_len + 1);

    free(root_file);
    root_file = result;
    rf_counter = start + value_len + tail_len;
}

void PPparse_define(define* macro_buffer, char* rf, 
	size_t rf_counter, size_t i)
{
    for (++i; i < rf_counter && rf[i] == ' '; i++);
    size_t start = i;
    for (;i < rf_counter && rf[i] != ' ' && rf[i] != '\n'; i++);
    size_t define_len = i - start;
    char* define_name = smalloc(define_len + 1);
    memcpy(define_name, &rf[start], define_len);
    define_name[define_len] = '\0';

    for (;i < rf_counter && rf[i] == ' '; i++);
    start = i;
    for (;i < rf_counter && rf[i] != '\n'; i++);
    define_len = i - start;
    char* define_value = smalloc(define_len + 1);
    memcpy(define_value, &rf[start], define_len);
    define_value[define_len] = '\0';

    macro_buffer[(*macro_buffer).buffer_counter].name = define_name;
    macro_buffer[(*macro_buffer).buffer_counter].value = define_value;
}
