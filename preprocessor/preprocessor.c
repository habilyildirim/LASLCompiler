/*

	LASL Compiler - Preprocessor Engine
	Copyright (C) 2026 Habil Yıldırım

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, either version 3 of the License, or
	(at your option) any later version.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
	GNU General Public License for more details.
	
	You should have received a copy of the GNU General Public License
	along with this program. If not, see <https://www.gnu.org/licenses/>.

*/

#include <time.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <stdint.h>

#include "preprocessor.h"
#include "include.h"
#include "define.h"
#include "../diagnostic.h"

char* root_file;
size_t rf_counter = 0;

static bool is_whitespace(char c)
{
    return c == '\t' || 
    	   c == '\n' ||
    	   c == ' ';
}

typedef struct
{
	bool delimiter_key;
	bool commentline_key;
	bool blockcomment_key;

	size_t escape_count;
} 
_key;

static void pass_scan(char chr, char prechr, _key* key)
{
    if ((*key).delimiter_key == 1)
    {
        if (chr == '\\')
        {
            (*key).escape_count++;
            return;
        }

        if (chr == '"' && (*key).escape_count % 2 == 0)
        {
            (*key).delimiter_key = 0;
            (*key).escape_count = 0;
            return;
        }

        (*key).escape_count = 0;
        return;
    }

    if ((*key).blockcomment_key == 1)
    {
        if (prechr == '~' && chr == '/')
            (*key).blockcomment_key = 0;

        return;
    }

    if ((*key).commentline_key == 1)
    {
        if (chr == '\n')
            (*key).commentline_key = 0;

        return;
    }

    if (chr == '"')
    {
        (*key).delimiter_key = 1;
        (*key).escape_count = 0;
        return;
    }

    if (prechr == '/' && chr == '~')
    {
        (*key).blockcomment_key = 1;
        return;
    }

    if (chr == '~')
    {
        (*key).commentline_key = 1;
        return;
    }
}

static void analyzer(char* converted, incpart* part, define** macro_buffer, _key *key)
{
	root_file = open_buffer(converted, &rf_counter);
	char* prep_buffer = smalloc(256);
	size_t pb_size = 0;

	(*part).top = smalloc((*part).topbuffer_size);
	(*part).middle = smalloc((*part).middlebuffer_size);
	(*part).bottom = smalloc((*part).bottombuffer_size);
	
	for (size_t i = 0; i < rf_counter; i++)
	{
	    if (i + 1 >= (*part).topbuffer_size)
	    {
	        (*part).topbuffer_size *= 2;
	        (*part).top = srealloc((*part).top, (*part).topbuffer_size);
	    }
	    (*part).top[i] = root_file[i];

		if (i > 0)
			pass_scan(root_file[i], root_file[i - 1], key);
		else
			pass_scan(root_file[i], '\0', key);
		
		if (((*key).delimiter_key == 1 || 
			(*key).commentline_key == 1) || 
			(*key).blockcomment_key == 1)
			continue;

	    if (is_whitespace(root_file[i]))
	    {
	        pb_size = 0;
	        prep_buffer[0] = '\0';
	        continue;
	    }

	    if (pb_size + 1 >= 256)
	    /*
	    	Break to let the lexer 
	    	detect buffer overflow.
	    */
	    	break;

	    prep_buffer[pb_size] = root_file[i];
	    pb_size++;
	    prep_buffer[pb_size] = '\0';

	    if (strcmp(prep_buffer, "#include") == 0)
	    {
			char* result = PPparse_include(root_file, rf_counter, i);

			if (result == NULL)
			{
				free(prep_buffer);
				return;
			}

			sync_top(result, &i, part);
			open_middlefile(result, part);
			get_bottom(root_file, i, rf_counter, part);	
			size_t new_size = strlen((*part).top) +
			                  strlen((*part).middle) +
			                  strlen((*part).bottom) + 1;

			free(root_file);
			root_file = srealloc(sstrdup((*part).top), new_size); 
			strcat(root_file, (*part).middle);
			strcat(root_file, (*part).bottom);
			rf_counter = strlen(root_file);
			free(result);
			clear_posstrg(part);
			pb_size = 0;
			continue;
	    }

	    if (strcmp(prep_buffer, "#define") == 0)
	    {
			(*macro_buffer) = srealloc(
				*macro_buffer, sizeof((**macro_buffer)) * 
    			((**macro_buffer).buffer_counter + 1));

			PPparse_define(*macro_buffer, root_file, rf_counter, i);
			(**macro_buffer).buffer_counter++;

			for (; i < rf_counter; i++) // pass define line
			{
			    if (i + 1 >= (*part).topbuffer_size)
			    {
			        (*part).topbuffer_size *= 2;
			        (*part).top = srealloc((*part).top, (*part).topbuffer_size);
			    }

			    (*part).top[i] = root_file[i];
			    if (root_file[i] == '\n')break;
			}

			pb_size = 0;
			continue;
	    }

		if (_isalnum(root_file[i + 1]))
		    continue;

		size_t define_len = 0;
		while (define_len < pb_size && _isalnum(prep_buffer[pb_size - define_len - 1]))
		    define_len++;

		if (define_len == 0)
		    continue;

		const char* macro = find_define(prep_buffer + pb_size - define_len, *macro_buffer);
		if (macro != NULL)
		{
			size_t start = i + 1 - define_len;
			handle_define(start, define_len, macro);
			i = start - 1;
			pb_size = 0;
		}
	}

	free(prep_buffer);
}

typedef struct
{
	char* file_name;
	size_t line;
}
dpfile_layer;

char* diagnostic_mark;

static void diagnostic_marker(char* rf_path, _key* key)
{
	size_t dpb_size = 128;
	size_t dpb_counter = 0;
	char* dp_buffer = smalloc(dpb_size * sizeof(char));

	size_t layer_size = 128;
	size_t layer_point = 0;
	dpfile_layer* layer = smalloc(layer_size * sizeof(dpfile_layer));

	layer[layer_point].file_name = rf_path;
	layer[layer_point].line = 1;

	diagnostic_mark = smalloc(1);
	diagnostic_mark[0] = '\0';

	for (size_t i = 0; root_file[i] != '\0'; i++)
	{
		if (dpb_counter + 1 >= dpb_size)
		{
			dpb_size *= 2;
			dp_buffer = srealloc(dp_buffer, dpb_size);
		}

		if (layer_point + 1 >= layer_size)
		{
			layer_size *= 2;
			layer = srealloc(layer, layer_size * sizeof(dpfile_layer));
		}

		if (root_file[i] == '@')
		{
			if (layer_point == 0)
			{
				prep_error(rf_path, layer[layer_point].line,
				           dpb_counter, END_SYMBOL_WRONG);
			}

			free(layer[layer_point].file_name);
			layer_point--;

			if (layer_point == 0)
				layer[layer_point].line++;
		}

		if (root_file[i] == '\n')
		{
			char* dm_tmpline = NULL;
			char* filename = layer[layer_point].file_name;

			while (*filename == ' ' || *filename == '\n')
				filename++;

			sasprintf(&dm_tmpline, "%s:%u\n",
			          filename, layer[layer_point].line);

			diagnostic_mark = srealloc(diagnostic_mark,
				strlen(diagnostic_mark) + strlen(dm_tmpline) + 1);

			strcat(diagnostic_mark, dm_tmpline);
			layer[layer_point].line++;
			free(dm_tmpline);
		}

		if (i > 0)
			pass_scan(root_file[i], root_file[i - 1], key);
		else
			pass_scan(root_file[i], '\0', key);

		if ((*key).delimiter_key ||
		    (*key).commentline_key ||
		    (*key).blockcomment_key)
			continue;

		if (root_file[i] == ' ' || root_file[i] == '\n')
		{
			dpb_counter = 0;
			dp_buffer[0] = '\0';
			continue;
		}

		dp_buffer[dpb_counter] = root_file[i];
		dpb_counter++;
		dp_buffer[dpb_counter] = '\0';

		if (strcmp(dp_buffer, "#include") == 0)
		{
			char* result = PPparse_include(root_file, rf_counter, i);

			if (result == NULL)
			{
				for (size_t c = 1; c <= layer_point; c++)
					free(layer[c].file_name);

				free(layer);
				free(dp_buffer);
				return;
			}

			layer_point++;
			layer[layer_point].file_name = result;
			layer[layer_point].line = 1;
		}
	}

	for (size_t c = 1; c <= layer_point; c++)
		free(layer[c].file_name);

	free(layer);
	free(dp_buffer);
}

void pp_main(char** converted)
{
	incpart part;
	part.incfile_size = 128;
	part.topbuffer_size = 128;
	part.middlebuffer_size = 128;
	part.bottombuffer_size = 128;

	define* macro_buffer = malloc(sizeof((*macro_buffer)));
	(*macro_buffer).buffer_counter = 0;

	_key key;
	key.delimiter_key = 0;
	key.commentline_key = 0;
	key.blockcomment_key = 0;
	key.escape_count = 0;

	analyzer(*converted, &part, &macro_buffer, &key);

	key.delimiter_key = 0;
	key.commentline_key = 0;
	key.blockcomment_key = 0;
	key.escape_count = 0;

	diagnostic_marker(*converted, &key);

	free(part.top);
	free(part.middle);
	free(part.bottom);

	for (size_t i = 0; i < macro_buffer->buffer_counter; i++)
	{
	    free(macro_buffer[i].name);
	    free(macro_buffer[i].value);
	}
	
	free(macro_buffer);
}
