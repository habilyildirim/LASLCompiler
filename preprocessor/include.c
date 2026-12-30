#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#include "include.h"
#include "preprocessor.h"
#include "../diagnostic.h"

static char* trim_string(char* str)
{
    if (str == NULL)
        return NULL;

    while (isspace((unsigned char)*str))
    	str++;
    if (*str == '"' || *str == '\'')
    	str++;

    char* end = str + strlen(str);
    
	while (end > str && isspace((unsigned char)*(end - 1)))
		end--;
	if (end > str && (*(end - 1) == '"' || *(end - 1) == '\''))
		end--;

    *end = '\0';
    return str;
}

char* PPparse_include(char* rf, size_t rf_counter, size_t i)
{
    size_t start = i + 1;

    for (++i; i < rf_counter && rf[i] == ' '; i++);
    if (i >= rf_counter || rf[i] != '"')return NULL;
    for (++i; i < rf_counter && rf[i] != '"'; i++);
    if (i >= rf_counter)return NULL;

    size_t end = i;
    size_t include_len = end - start + 1;
    size_t ft_size = 128;
    while (include_len + 1 > ft_size)ft_size *= 2;

    char* for_top = smalloc(ft_size);
    memcpy(for_top, &rf[start], include_len);
    for_top[include_len] = '\0';
    return for_top;
}

void open_middlefile(char* path, incpart* part)
{
	char* tmp_path = trim_string(path);
	(*part).middle = open_buffer(tmp_path, &(*part).incfile_size);

	if (strlen((*part).middle) < 2 ||
	    (*part).middle[strlen((*part).middle) - 2] != '@')
	    prep_error(path, 0, 0, END_SYMBOL);
}

void sync_top(char* synced, size_t* i, incpart* part)
{
	/*
		add remaining chars to top 
		buffer after detected "INCLUDE" 
	*/
    (*i)++;

    for (size_t c = 0; synced[c] != '\0'; c++)
    {
        if (*i + 1 >= (*part).topbuffer_size)
        {
            (*part).topbuffer_size *= 2;
            (*part).top = srealloc((*part).top, (*part).topbuffer_size);
        }

        (*part).top[*i] = synced[c];
        (*i)++;
    }

    if (*i + 2 >= (*part).topbuffer_size)
    {
        (*part).topbuffer_size *= 2;
        (*part).top = srealloc((*part).top, (*part).topbuffer_size);
    }

    (*part).top[*i] = '\n';
    (*part).top[*i + 1] = '\0';
}

void get_bottom(char* rf, size_t start, size_t stop, incpart* part)
{
    size_t l = 0;

    for (size_t c = start + 1; c < stop; c++)
    {
        if (l + 1 >= (*part).bottombuffer_size)
        {
            (*part).bottombuffer_size *= 2;
            (*part).bottom = srealloc((*part).bottom, (*part).bottombuffer_size);
        }

        (*part).bottom[l] = rf[c];
        l++;
    }

    (*part).bottom[l] = '\0';
}

void clear_posstrg(incpart* part)
{
    clear_buffer((*part).middle, &(*part).middlebuffer_size);
    clear_buffer((*part).bottom, &(*part).bottombuffer_size);

    (*part).middlebuffer_size = 128;
    (*part).bottombuffer_size = 128;

    (*part).middle = smalloc((*part).middlebuffer_size);
    (*part).bottom = smalloc((*part).bottombuffer_size);
}
