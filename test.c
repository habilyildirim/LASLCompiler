/* This file print arrays for test
*/

#include "lexer.h"
#include "parser.h"

void print_tokens(size_t ex)
{
	for (size_t i = 0; i < tokens_counter; i++)
	{
		printf("%zu %s line->%zu column->%zu\n",
			i,
			tokens[i].value,
			tokens[i].line,
			tokens[i].column
		);
	}
	
	if (ex)
		exit(EXIT_SUCCESS);
}

void print_expr(EXPR* e) 
{
    if (!e) 
    	return;
	
    switch ((*e).type)
    {
        case NODE_INT_LITERAL: 
            printf("%s", (*e).literal); 
            break;
        case NODE_IDENTIFIER: 
            printf("%s", (*e).identifier); 
            break;
        case NODE_BINARY:
            printf("(");
            print_expr((*e).binary.left);
            printf(" %s ", (*e).binary.op);
            print_expr((*e).binary.right);
            printf(")");
            break;
        case NODE_UNARY:
            printf("(%s", (*e).unary.op);
            print_expr((*e).unary.value);
            printf(")");
            break;
		case NODE_CALL:
            printf("(");
            printf("call>%s ", (*e).call.callee);
	
            for (size_t i = 0; i < (*e).call.argc; i++)
            {
            	print_expr((*e).call.args[i]);

            	if (i + 1 != (*e).call.argc)
            		printf(",");
            }

            printf(")");
            break;
		case NODE_ARRAY:
            printf("(");
            printf("dim>%s ", (*e).array.name);

            for (size_t i = 0; i < (*e).array.dimc; i++)
            {
            	print_expr((*e).array.dims[i]);

            	if (i + 1 != (*e).array.dimc)
            		printf(", ");
            }

            printf(")");
            break;
        default:
    }
}

void print_ast(size_t ex)
{
	for (size_t i = 0; i < ast_counter; i++)
	{
		switch (ast[i].type)
		{
			case FUNCTION:
				printf("AST %zu - FUNCTION \n", i);
				printf("	->FUNCTION TYPE; %s\n", ast[i].function.type);
				printf("	->FUNCTION NAME; %s\n", ast[i].function.name);
				printf("	->ARGC; %zu\n", ast[i].function.argc);
				break;
			case CALL:
				printf("AST %zu - CALL \n", i);
				printf("	->CALL NAME; %s\n", ast[i].call.callee);
				printf("	->ARGC; %zu\n", ast[i].call.argc);
				printf("	->ARGS -> \n");

				for (size_t j = 0; j < ast[i].call.argc; j++)
				{
					printf("		ARG %zu ", j);
					print_expr(ast[i].call.args[j]);
					printf("\n");
				}

				break;
			case VAR:
				printf("AST %zu - VARIABLE \n", i);
				printf("	->VAR TYPE; %s\n", ast[i].var.type);
				printf("	->VAR NAME; %s\n", ast[i].var.name);
				printf("	->VAR VALUE; "); 

				if(ast[i].var.value != NULL)
					print_expr(ast[i].var.value);

				printf("\n	->DIMS; (");
				for (size_t c = 0; c < ast[i].var.dimc; c++)
				{
					print_expr(ast[i].var.dims[c]);

					if (c + 1 != ast[i].var.dimc)
						printf(", ");
				}

				printf(")\n");
				break;
			case UVAR:
				printf("AST %zu - UNSIGNED VARIABLE \n", i);
				printf("	->VAR TYPE; %s\n", ast[i].var.type);
				printf("	->VAR NAME; %s\n", ast[i].var.name);
				printf("	->VAR VALUE; ");

				if(ast[i].var.value != NULL)
					print_expr(ast[i].var.value);

				printf("\n	->DIMS; (");
				for (size_t c = 0; c < ast[i].var.dimc; c++)
				{
					print_expr(ast[i].var.dims[c]);

					if (c + 1 != ast[i].var.dimc)
						printf(", ");
				}

				printf(")\n");
				break;
			case PARSE_ASSIGNMENT:
				printf("AST %zu - ASSIGNMENT \n", i);
				printf("	->VAR TYPE; %s\n", ast[i].assignment.name);
				printf("	->VAR VALUE; ");
				print_expr(ast[i].assignment.value);

				printf("\n	->DIMS; (");
				for (size_t c = 0; c < ast[i].assignment.dimc; c++)
				{
					print_expr(ast[i].assignment.dims[c]);

					if (c + 1 != ast[i].assignment.dimc) 
						printf(", ");
				}

				printf(")\n");
				break;
			case JUMPER:
				printf("AST %zu - JUMPER \n", i);
				printf("	->CONDITION; ");
				print_expr(ast[i].jumper.condition);
				printf("\n");
				printf("	->LABEL; %s\n", ast[i].jumper.label);
				break;
			case RETURN:
				printf("AST %zu - RETURN \n", i);
				printf("	->RETURN VALUE; ");
				print_expr(ast[i]._return.value);
				printf("\n");
				break;
			case LABEL:
				printf("AST %zu - LABEL \n", i);
				printf("	->NAME; %s\n", ast[i].label.name);
				break;
			default:
		}

		printf("	->SCOPE; %s \n", ast[i].scope);
	}
	printf("AST COUNTER; %zu\n\n", ast_counter);

	if (ex)
		exit(EXIT_SUCCESS);
}
