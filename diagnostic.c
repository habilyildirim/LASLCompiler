/*

	LASL Compiler - Diagnostic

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

#include "common.h"
#include "diagnostic.h"
#include "preprocessor/preprocessor.h"

#define HELP_OUT "Useage: lc [options] [value]\n" \
				 "Options:\n" \
				 "	--Save -s     Save to output file.\n" \
				 "		Values:\n" \
				 "		asm\n" \
				 "		obj\n" \
				 "		llvm\n" \
				 "		ir\n" \
				 "	--Compile -c  Show the source file.\n" \
				 "		Values: Source file name.\n" \
				 "	--Output -o   Show the output file name.\n" \
				 "		Values: Output file name\n" \
				 "Useage: lc [information].\n" \
				 "Options:\n" \
				 "	--Help -h     Print this message and exit.\n" \
				 "	--Version -v  Print version and exit.\n"

size_t tab_counter = 0;

static void print_lines(const char* diag, size_t line)
{
	char* file;

	if (diag != NULL)
		file = sstrdup(diag);
	else
		file = sstrdup(root_file);

	const size_t filesize = strlen(file);

	if (line == 0)
	{
		free(file);
		return;
	}

	size_t c = 1;

	for (size_t i = 0; i < filesize; i++)
	{
		if (c == line)
		{
			for (size_t t = i; t < filesize && file[t] == '\t'; t++)
				tab_counter++;
		}

		if (diag != NULL && c == line - 1)
		{
			for (;i < filesize && file[i] != '\n' && file[i] != '\0'; i++)
				printf("%c", file[i]);

				free(file);
				return;
		}

		if (line == 1)
		{
			printf("\t");

			for (size_t j = 0; j < filesize && 
				file[j] != '\n' && file[j] != '\0'; j++)
				printf("%c", file[j]);

			free(file);
			return;
		}

		if (c == line - 1 || c == line)
		{
			printf("\t");

			for (; i < filesize && file[i] != '\n' && file[i] != '\0'; i++)
				printf("%c", file[i]);

			printf("\n");
		}

		if (i < filesize && file[i] == '\n')
			c++;
	}

	free(file);
}

void print_caret(size_t column)
{
	for (size_t i = 0; i < tab_counter; i++)
		printf("~~~~~~~");

	if (column == 1)
	{
		printf("~~~~~~~~");
		printf("^\n");
		return;
	}

	for (size_t i = 1; i < column + 8; i++)
		printf("~");

	printf("^\n");
}

void cli_error(const char* error_out)
{
	printf("CLI error: %s \n", error_out);
	printf(HELP_OUT);
	exit(EXIT_FAILURE);
}

void prep_error(const char* source_file, const size_t line, const size_t column, const PREP_LAYER_ERROR_TYPE ERROR_TYPE)
{
	printf("prep-err~~> %s:%zu:%zu\n", source_file, line, column);
	printf("\n");
	switch (ERROR_TYPE)
	{
		case END_SYMBOL:
			// for diagnostic line control
			printf("| Expected '@' at end of file. (Only included files)\n");
			exit(EXIT_FAILURE);
		case END_SYMBOL_WRONG:
			printf("| The '@' symbol is placed only at the end of included files.\n");
			exit(EXIT_FAILURE);
		default:
	}
}

void lexer_error(const size_t line, const size_t column, const LEXER_LAYER_ERROR_TYPE ERROR_TYPE)
{
	printf("lexer-error~>");

	if (ERROR_TYPE == NULL_BYTE)
	{
		printf("\n");
		printf("| Null byte found in source file.\n");
		exit(EXIT_FAILURE);
	}
	else
	{
		print_lines(diagnostic_mark, line);
		printf(":%zu\n", column);
		print_lines(NULL, line);
	}

	if (line == 1)
		printf("\n");
	print_caret(column);

	switch (ERROR_TYPE)
	{
		case INVALID_CHAR:
			printf("| Invalid char.\n");
			exit(EXIT_FAILURE);
		case INVALID_ESCAPE:
			printf("| Invalid escape.\n");
			exit(EXIT_FAILURE);
		case IS_NOT_HEX:
			printf("| This char is not hexadecimal.\n");
			exit(EXIT_FAILURE);
		case IS_NOT_BIN:
			printf("| This char is not binary.\n");
			exit(EXIT_FAILURE);
		case IS_NOT_DECIMAL:
			printf("| This char is not decimal(number)\n");
			exit(EXIT_FAILURE);
		case MULTIPLE_DOTS:
			printf("| Multiple dots\n");
			exit(EXIT_FAILURE);
		case IDENTIFIER_OVERFLOW:
			printf("| Identifier name overflow. Identifier name must be 256(max) char\n");
			exit(EXIT_FAILURE);
		case UNTERMINATED_LITERAL:
			printf("| Unterminated string or character literal.\n");
			exit(EXIT_FAILURE);
		default:
			printf("| Unexpected error\n");
			exit(EXIT_FAILURE);
	}
}

void parser_error(const size_t line, const size_t column, const PARSER_LAYER_ERROR_TYPE ERROR_TYPE)
{
	printf("parser-error~>");
	print_lines(diagnostic_mark, line);
	printf(":%zu\n", column);
	print_lines(NULL, line);

	if (line == 1)
		printf("\n");
	print_caret(column);

	switch (ERROR_TYPE)
	{
		case MISSING_ARG:
			printf("| Missing argument.\n");
			exit(EXIT_FAILURE);
		case UNEXPECTED_FUNCTION:
			printf("| Syntax error; FUNCTION Useage ~>\nff <DATA_TYPE> <FUNCTION_NAME>(<VAR_DEFINATION>, ...)\n{\n	...\n}\n");
			exit(EXIT_FAILURE);
		case NESTED_FUNCTIONS:
			printf("| Nested error; Functions shoulden not be use nested.");
			exit(EXIT_FAILURE);
		case UNEXPECTED_CALL:
			printf("| Syntax error; CALL Useage ~> <FUNCTION_NAME>(<PARAMETER>, PARAMETER>....)");
			exit(EXIT_FAILURE);
		case UNEXPECTED_UVAR:
			printf("| Syntax error; UNSIGNED VARIABLE Useage ~> unsigned <DATA_TYPE> <VAR_NAME> ....\n");
			exit(EXIT_FAILURE);
		case UNEXPECTED_VAR:
			printf("| Syntax error; VARIABLE Useage ~> <DATA_TYPE> <VAR_NAME> ....\n");
			exit(EXIT_FAILURE);
		case UNEXPECTED_JUMPER:
			printf("| Syntax error; JUMPER Useage ~> jump (<CONDITION>) <IDENTIFIER>\n");
			exit(EXIT_FAILURE);
		case UNEXPECTED_LABEL:
			printf("| Syntax error; LABEL Useage ~> #<IDENTIFIER>\n");
			exit(EXIT_FAILURE);
		case MISSING_SEMICOLON:
			printf("| Syntax error; Missing semicolon (;)\n");
			exit(EXIT_FAILURE);
		case MISSING_DOLLAR:
			printf("| Syntax error; Missing dollar ($)\n");
			exit(EXIT_FAILURE);
		case WRONG_EXPRESSION:
			printf("| Incorrect expression.\n");
			exit(EXIT_FAILURE);
		case WRONG_CHRREQ:
			printf("| Unexpected identifier\n");
			exit(EXIT_FAILURE);
		case UNEXPECTED:
			printf("| Unexpected keyword\n");
			exit(EXIT_FAILURE);
		default:
			printf("| Unexpected error\n");
			exit(EXIT_FAILURE);
	}
}

void semantic_error(const char* source_file, const size_t line, const size_t column, const char* scope, const size_t scpline,
	const size_t scpcolumn, const char* argument, const SEMANTIC_LAYER_ERROR_TYPE ERROR_TYPE)
{
	printf("semantic-error->");
	print_lines(diagnostic_mark, line);
	printf(":%zu:%s\n", column, scope);

	if (argument != NULL)
		printf("         ^~~~~~> %s\n\n", argument);
	else
		printf("\n");

	print_lines(NULL, line);
	if (line == 1)
		printf("\n");

	print_caret(column);

	switch (ERROR_TYPE)
	{
		case REDEFINITION:
			printf("| of redefinition\n");
			exit(EXIT_FAILURE);
		case UNDEFINED:
			printf("| of undefined\n");
			exit(EXIT_FAILURE);
		case GLOBAL_CANNOTRET:
			printf("| Global cannot be return.\n");
			exit(EXIT_FAILURE);
		case CANNOT_RETNULLVAL:
			printf("| Cannot be return to null value.\n");
			exit(EXIT_FAILURE);
		case TYPE_ERROR:
			printf("| Invalid expression type.\n");
			exit(EXIT_FAILURE);
		case ARGC_MISSMATCH:
			printf("| Argument counter miss match to function defination.\n");
			exit(EXIT_FAILURE);
		case WITHOUT_FUNCTION:
			printf("| State without function.\n");
			exit(EXIT_FAILURE);
		case FILE_NOT_OPEN:
			printf("| File not exists or permission error.\n");
			exit(EXIT_FAILURE);
		case MAIN_FUNC_NOT_EXISTS:
			printf("| Main point not exists.\n");
			exit(EXIT_FAILURE);
		default:
			printf("| Unexpected error.\n");
			exit(EXIT_FAILURE);
	}
}

void codegen_error(const size_t line, const size_t column, const CODEGEN_LAYER_ERROR_TYPE ERROR_TYPE)
{
	printf("codegen-error~>");
	print_lines(diagnostic_mark, line);
	printf(":%zu\n", column);
	print_lines(NULL, line);

	if (line == 1)
		printf("\n");
	print_caret(column);

	switch (ERROR_TYPE)
	{
		case LLVM_CANNOT_COMPILE:
			printf("LLVM cannot be compiled\n");
			break;
		case LLVM_CANNOT_LINK:
			printf("LLVM cannot be linked\n");
			break;
		default:
	}
}
