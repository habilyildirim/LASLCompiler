#include "common.h"
#include <stdint.h>
#include <stdbool.h>
#include <stdarg.h>

void* srealloc(void* pointer, uint size)
{
    if (size == 0)
    {
    	perror("memory(realloc) size error!");
    	exit(EXIT_FAILURE);
    }
    
    void* tmp = realloc(pointer, size);

    if (tmp == NULL)
    {
    	perror("memory(realloc) error!");
    	exit(EXIT_FAILURE);
    }

    return tmp;
}

void* smalloc(uint size)
{
	void* tmp = malloc(size);

	if (tmp == NULL)
	{
		perror("memory(malloc) error!");
		exit(EXIT_FAILURE);
	}

	return tmp;
}

char* sstrdup(const char* value)
{
	char* tmp = strdup(value);

	if (tmp == NULL)
	{
		perror("memory(strdup) error!");
		exit(EXIT_FAILURE);
	}

	return tmp;
}

int sasprintf(char** pointer, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    int result = vasprintf(pointer, format, args);
    va_end(args);

    if (result == -1) 
    {
    	perror("memory(asprintf) error!");
    	exit(EXIT_FAILURE);
    }

    return result;
}

void ar_at(_ar *ary, char* data, int index, _arsize *arsize)
{
	(*arsize)++;
	(*ary) = srealloc((*ary), sizeof(char*) * (*arsize));
	(*ary)[index] = data;
}

bool _isalnum(const char c)
{
	/*
		[a-zA-Z0-9], _
	*/

	if(isalnum(c) || c == '_')
		return 1;

	return 0;
}

void clear_buffer(char *buffer, uint *buffer_counter)
{
	memset(buffer, 0, sizeof((char*)buffer));
	(*buffer_counter) = 0;
}

char* open_buffer(const char* file_name, uint* file_size)
{
    FILE* file = fopen(file_name, "rb");

    if (file == NULL)
    {
    	printf("%s:\n", file_name);
    	perror("fopen error!");
    	exit(EXIT_FAILURE);
    }

	fseek(file, 0, SEEK_END);
	(*file_size) = ftell(file);
	rewind(file);

	char* lines = smalloc((*file_size) + 1);

	if (lines == NULL)
	{
		printf("%s:\n", file_name);
		perror("memory(malloc) error!");
		fclose(file);
		exit(EXIT_FAILURE);
	}

	long fread_size = fread(lines, 1, (*file_size), file);
	lines[fread_size] = '\0';
	(*file_size) = fread_size;

	fclose(file);
	return lines;
}

bool _isbinary(char value)
{
	if(value == '0' || value == '1')
		return 1;

	return 0;
}

bool isbinop (const char* value)
{
	if (strcmp(value, "+") == 0 || 
		strcmp(value, "-") == 0 || 
		strcmp(value, "*") == 0 || 
		strcmp(value, "/") == 0 || 
		strcmp(value, "%") == 0 || 
		strcmp(value, "&&") == 0 || 
		strcmp(value, "||") == 0 ||
		strcmp(value, "==") == 0 ||
		strcmp(value, "!=") == 0 ||
		strcmp(value, "<=") == 0 ||
		strcmp(value, ">=") == 0 ||
		strcmp(value, "<") == 0 ||
		strcmp(value, ">") == 0)
		return 1;

	return 0;
}

bool is_integer(const char* c)
{
	for (uint i = 0; i < strlen(c); i++)
	{
		if (!isdigit(c[i]) && c[i] != '.')
			return 0;
	}

	return 1;
}
