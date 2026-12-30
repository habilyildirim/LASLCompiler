/*

	LASL Compiler - Parser layer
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

#include "parser.h"
#include "lexer.h"
#include "common.h"
#include "diagnostic.h"

#define _operators _token_type
#define _dtype _token_type

static void overflow_control(const size_t c, PARSER_LAYER_ERROR_TYPE err)
{
	if (c >= tokens_counter)
		parser_error(tokens[c - 1].line, tokens[c - 1].column, err);
}

static int get_precedence(_token t)
{	
    if (t.token_group != BINARY_OP)
        return -1;

    if ((strcmp(t.value, "*") == 0 || strcmp(t.value, "/") == 0) 
    	|| (strcmp(t.value, "%") == 0))
        return 3;

    if (strcmp(t.value, "+") == 0 || strcmp(t.value, "-") == 0)
    	return 2;

    if (strcmp(t.value, "==") == 0 ||
     	strcmp(t.value, "!=") == 0 ||
     	strcmp(t.value, ">=") == 0 ||
     	strcmp(t.value, "<=") == 0 ||
     	strcmp(t.value, "<") == 0  ||
    	strcmp(t.value, ">") == 0)
     	return 1;

    if (strcmp(t.value, "&&") == 0 || strcmp(t.value, "||") == 0)
    	return 0;

    return -1;
}

static EXPR* 
parse_expression (size_t *i, int precedence);

static EXPR* parse_primary(size_t *i)
{
	overflow_control(*i, WRONG_EXPRESSION);
    _token tok = tokens[*i];
    EXPR* node = smalloc(sizeof(EXPR));
    memset(node, 0, sizeof(EXPR));

	// Handle negative expression
    if (tok.token_type == SYMBOL_MINUS)
    {
        (*i)++;
        EXPR* operand = parse_primary(i);
        EXPR* node = smalloc(sizeof(EXPR));
        memset(node, 0, sizeof(EXPR));
        (*node).type = NODE_UNARY;
        (*node).unary.op = sstrdup("-");
        (*node).unary.value = operand;
        return node;
    }

    // Handle not expression
    if (tok.token_type == LOPERATOR_NOT)
    {
        (*i)++;
        EXPR* operand = parse_primary(i);
        EXPR* node = smalloc(sizeof(EXPR));
        memset(node, 0, sizeof(EXPR));
        (*node).type = NODE_NOT;
        (*node).unary.op = sstrdup("!");
        (*node).unary.value = operand;
        return node;
    }

    if (tok.token_group == _IDENTIFIER) 
    {
        (*node).type = NODE_IDENTIFIER;
        (*node).identifier = sstrdup(tok.value);
        (*i)++;

        // Call expression
    	if (*i < tokens_counter && tokens[*i].token_type == SYMBOL_LPAREN)
    	{
        	(*i)++;

        	EXPR** args = NULL;
        	size_t arg_count = 0;

        	while (*i < tokens_counter && tokens[*i].token_type != SYMBOL_RPAREN)
        	{
            	args = srealloc(args, sizeof(EXPR*) * (arg_count + 1));
            	args[arg_count++] = parse_expression(i, 0);

           		if (tokens[*i].token_type != SYMBOL_COMMA)
                	break;
        		(*i)++;
        	}

        	if (tokens[*i].token_type != SYMBOL_RPAREN)
        		parser_error(tokens[*i - 1].line, tokens[*i - 1].column, WRONG_EXPRESSION);
        	(*i)++;

        	EXPR* node = smalloc(sizeof(EXPR));
        	memset(node, 0, sizeof(EXPR));

        	(*node).type = NODE_CALL;
        	(*node).call.callee = sstrdup(tok.value);
        	(*node).call.args = args;
        	(*node).call.argc = arg_count;

        	return node;
    	}

		// Array expression
    	if (*i < tokens_counter && tokens[*i].token_type == SYMBOL_LBRACKET)
    	{
        	(*i)++;
        	EXPR** dims = NULL;
        	size_t dim_count = 0;

        	while (*i < tokens_counter && tokens[*i].token_type != SYMBOL_LBRACKET)
        	{
            	dims = srealloc(dims, sizeof(EXPR*) * (dim_count + 1));
            	dims[dim_count++] = parse_expression(i, 0);

           		if (tokens[*i].token_type != SYMBOL_COMMA)
                	break;

        		(*i)++;
        	}

        	if (tokens[*i].token_type != SYMBOL_RBRACKET)
        		parser_error(tokens[*i - 1].line, tokens[*i - 1].column, WRONG_EXPRESSION);
        	(*i)++;

        	EXPR* node = smalloc(sizeof(EXPR));
        	memset(node, 0, sizeof(EXPR));
        	(*node).type = NODE_ARRAY;
        	(*node).array.name = sstrdup(tok.value);
        	(*node).array.dims = dims;
        	(*node).array.dimc = dim_count;
        	return node;
    	}
 
        return node;
    }

    if (tok.token_type == INTEGER_LITERAL)
    {
        (*node).type = NODE_INT_LITERAL;
        (*node).literal = sstrdup(tok.value);
        (*i)++;
        return node;
    }

    if (tok.token_type == SYMBOL_LPAREN)
    {
        (*i)++;
        EXPR* inner = parse_expression(i, 0);
		overflow_control(*i, WRONG_EXPRESSION);
        (*i)++;
        free(node);
        return inner;
    }

	parser_error(tok.line, tok.column, WRONG_EXPRESSION);
}

static EXPR* parse_expression(size_t *i, int precedence)
{
    EXPR* left = parse_primary(&(*i));

    while (*i < tokens_counter && 
    		isbinop(tokens[*i].value) && 
    		get_precedence(tokens[*i]) >= precedence)
    {
        _token tok_op = tokens[*i];
        char* op = sstrdup(tok_op.value);
        size_t op_prec = get_precedence(tok_op);
        (*i)++;
        
        EXPR* right = parse_expression(i, op_prec + 1);
        EXPR* bin = smalloc(sizeof(EXPR));
        memset(bin, 0, sizeof(EXPR));
        (*bin).type = NODE_BINARY;
        (*bin).binary.left = left;
        (*bin).binary.right = right;
        (*bin).binary.op = op;
        left = bin;
    }

    return left;
}

static void free_expr(EXPR* e)
{
    if (!e)
    	return;

    switch ((*e).type)
    {
        case NODE_BINARY:
            free_expr((*e).binary.left);
            free_expr((*e).binary.right);
            free((*e).binary.op);
            break;
        case NODE_IDENTIFIER:
            free((*e).identifier);
            break;
        case NODE_INT_LITERAL:
            free((*e).literal);
            break;
        case NODE_CALL:
            for (size_t i = 0; i < (*e).call.argc; i++)
                free_expr((*e).call.args[i]);
        default:
            break;
    }

    free(e);
}

static AST parse_include(size_t *i, size_t c)
{
	AST result;

	result.seq = c;
	result.type = INCLUDE;

	if (tokens[*i + 1].token_type != STRING_LITERAL)
		parser_error(tokens[*i].line, tokens[*i].column, UNEXPECTED_INCLUDE);

	result.include.lib = tokens[*i + 1].value;
	(*i)++;
	return result;
}

static AST parse_macro(size_t *i, size_t c)
{
	AST result;
	
	result.type = MACRO;
	result.seq = c;
	(*i)++;

	if (tokens[*i].token_type != IDENTIFIER)
		parser_error(tokens[*i].line, tokens[*i].column, UNEXPECTED_MACRO);

	result.macro.name = tokens[*i].value;
	(*i)++;

	char* temp = smalloc(strlen(tokens[*i].value) + 1);
	if (tokens[*i].token_type == SYMBOL_DOLAR)
	{
		result.macro.value = NULL;
		return result;
	}
			
	strcpy(temp, tokens[*i].value);
	(*i)++;

	for (;tokens[*i].token_type != SYMBOL_DOLAR; (*i)++)
	{
		overflow_control(*i, MISSING_DOLLAR);
		temp = srealloc(temp, strlen(temp) + strlen(tokens[*i].value) + 1);
		strcat(temp, tokens[*i].value);
	}

	temp[strlen(temp)] = '\0';
	result.macro.value = temp;
	return result;
}

static AST parse_var(size_t *i, size_t c)
{
	AST result;
	result.type = VAR;
	result.seq = c;

	result.var.type = tokens[*i].value;
	(*i)++;
	
	if (tokens[*i].token_type != IDENTIFIER)
		parser_error(tokens[*i].line, tokens[*i].column, UNEXPECTED_VAR);

	result.var.name = tokens[*i].value;
	(*i)++;
	
	if (tokens[*i].token_type == SYMBOL_LBRACKET)
	{
		EXPR** dims = NULL;
		(*i)++;
		size_t dim_count = 0;

		for (;(*i) < tokens_counter; (*i)++)
		{
			dims = srealloc(dims, sizeof(EXPR*) * (dim_count + 1));
			dims[dim_count++] = parse_expression(&(*i), 0);

			if (tokens[*i].token_type != SYMBOL_COMMA)
				break;
		}

		if (tokens[*i].token_type != SYMBOL_RBRACKET)
			parser_error(tokens[*i].line, tokens[*i].column, UNEXPECTED_VAR);

		result.var.dimc = dim_count;
		result.var.dim_key = 1;
		result.var.dims = dims;
		(*i)++;
	}
	else
		result.var.dim_key = 0;

	if (tokens[*i].token_type == SYMBOL_ASSIGN)
	{
		(*i)++;
		result.var.value = parse_expression(&(*i), 0);
		overflow_control(*i, MISSING_SEMICOLON);

		if (tokens[*i].token_type != SYMBOL_SEMICOLON)
			parser_error(tokens[*i].line, tokens[*i].column, MISSING_SEMICOLON);

		return result;
	}

	EXPR* null = smalloc(32);
	null[0].type = NODE_INT_LITERAL;
	null[0].literal = "0";
	overflow_control(*i, MISSING_SEMICOLON);
	result.var.value = null;

	if (tokens[*i].token_type != SYMBOL_SEMICOLON)
		parser_error(tokens[*i].line, tokens[*i].column, MISSING_SEMICOLON);

	return result;
}

static AST parse_assignment(size_t *i, size_t c)
{
	AST result;
	
	result.type = PARSE_ASSIGNMENT;
	result.seq = c;
	result.assignment.name = NULL;
	result.assignment.value = parse_expression(&(*i), 0);
	overflow_control(*i, MISSING_SEMICOLON);

	if (tokens[*i].token_type != SYMBOL_SEMICOLON)
		parser_error(tokens[*i].line, tokens[*i].column, MISSING_SEMICOLON);

	return result;
}

static AST parse_call(size_t *i, size_t c)
{
	AST result;

	result.type = CALL;
	result.seq = c;

	EXPR* inner_ast = parse_expression(&(*i), 0);
	overflow_control(*i, MISSING_SEMICOLON);

	result.call.callee = (*inner_ast).call.callee;
	result.call.argc = (*inner_ast).call.argc;
	result.call.args = NULL;
	
	for (size_t j = 0; j < (*inner_ast).call.argc; j++)
	{
		result.call.args = srealloc(result.call.args, sizeof(EXPR*) * (j + 1));
		result.call.args[j] = (*inner_ast).call.args[j];
	}

	if (tokens[*i].token_type != SYMBOL_SEMICOLON)
		parser_error(tokens[*i].line, tokens[*i].column, MISSING_SEMICOLON);

	return result;
}

static AST parse_return(size_t *i, size_t c)
{
	AST result;
	
	result.type = RETURN;
	result.seq = c;
	(*i)++;

	result._return.value = parse_expression(&(*i), 0);
	overflow_control(*i, MISSING_SEMICOLON);

	if (tokens[*i].token_type != SYMBOL_SEMICOLON)
		parser_error(tokens[*i].line, tokens[*i].column, MISSING_SEMICOLON);

	return result;
}

static AST parse_jumper(size_t *i, size_t c)
{
	AST result;
	
	result.type = JUMPER;
	result.seq = c;
	(*i)++;
	
	if (tokens[*i].token_type != SYMBOL_LPAREN)
		parser_error(tokens[*i].line, tokens[*i].column, UNEXPECTED_JUMPER);
	(*i)++;
	
	result.jumper.condition = parse_expression(&(*i), 0);

	if (tokens[*i].token_type != SYMBOL_RPAREN)
		parser_error(tokens[*i].line, tokens[*i].column, UNEXPECTED_JUMPER);
	(*i)++;
	
	if (tokens[*i].token_type != IDENTIFIER)
		parser_error(tokens[*i].line, tokens[*i].column, UNEXPECTED_JUMPER);

	result.jumper.label = tokens[*i].value;
	(*i)++;

	overflow_control(*i, MISSING_SEMICOLON);

	if (tokens[*i].token_type != SYMBOL_SEMICOLON)
		parser_error(tokens[*i].line, tokens[*i].column, MISSING_SEMICOLON);

	return result;
}

static AST parse_label(size_t *i, size_t c)
{
	AST result;

	result.type = LABEL;
	result.seq = c;
	(*i)++;
	
	if (tokens[*i].token_type != IDENTIFIER)
		parser_error(tokens[*i].line, tokens[*i].column, UNEXPECTED_LABEL);
	
	result.label.name = tokens[*i].value;
	return result;
}

AST* ast;
size_t ast_counter = 0;
char* scope;
size_t scope_line = 0;
size_t scope_column = 0;

static AST parse_function(size_t *i, size_t c)
{
	AST result;

	result.type = FUNCTION;
	result.seq = c;
	(*i)++;

	if (tokens[*i].token_group != DTYPE)
		parser_error(tokens[*i].line, tokens[*i].column, UNEXPECTED_FUNCTION);

	result.function.type = tokens[*i].value;
	(*i)++;

	if (tokens[*i].token_type != IDENTIFIER)
		parser_error(tokens[*i].line, tokens[*i].column, UNEXPECTED_FUNCTION);

	result.function.name = tokens[*i].value;
	scope = sstrdup(tokens[*i].value);
	(*i)++;

	if (tokens[*i].token_type != SYMBOL_LPAREN)
		parser_error(tokens[*i].line, tokens[*i].column, UNEXPECTED_FUNCTION);
	(*i)++;

	/* PARSE FUNCTION PARAMETERS */

	result.function.args = NULL;
	size_t argc = 0;

	while (tokens[*i].token_type != SYMBOL_RPAREN)
	{
		if (tokens[*i].token_type == SYMBOL_COMMA)
			(*i)++;

		if (tokens[*i].token_group == DTYPE)
		{	
			result.function.args = srealloc(result.function.args, 
				sizeof(*result.function.args) * (argc + 1));
			result.function.args[argc].type = tokens[*i].value;
			(*i)++;

			if (tokens[*i].token_type == IDENTIFIER)
			{
				result.function.args[argc].name = tokens[*i].value;
				(*i)++;
				argc++;
				continue;
			}

			parser_error(tokens[*i].line, tokens[*i].column, UNEXPECTED_FUNCTION);
		}

		parser_error(tokens[*i].line, tokens[*i].column, UNEXPECTED_FUNCTION);
	}

	result.function.argc = argc;
	(*i)++;

	if (tokens[*i].token_type != SYMBOL_LBRACE)
		parser_error(tokens[*i].line, tokens[*i].column, UNEXPECTED_FUNCTION);

	return result;
}

#define AST_NODE_COMMIT() \
    do { \
        ast[ast_counter].scope = sstrdup(scope); \
        ast[ast_counter].line = tokens[i].line; \
        ast[ast_counter].column = tokens[i].column; \
        ast[ast_counter].scpline = scope_line; \
        ast[ast_counter].scpcolumn = scope_column; \
        ast_counter++; \
        ast = srealloc(ast, sizeof(AST) * ast_counter * 2); \
    } while(0)

void parser_main()
{
	ast = smalloc(sizeof(AST) * 2);
	scope = smalloc(255);
	strcpy(scope, "global");

	for (size_t i = 0; i < tokens_counter; i++)
	{
		// If brace is closed then clean the scope.
		if (strcmp(scope, "global") != 0 && tokens[i].token_type == SYMBOL_RBRACE)
		{
			strcpy(scope, "global");
			continue;
		}

		/* PARSE DATA TYPE */

		const size_t tmp_line = tokens[i].line;
		const size_t tmp_column = tokens[i].column;

		if (tokens[i].token_group == DTYPE)
		{	
			ast[ast_counter] = parse_var(&i, ast_counter);
			ast[ast_counter].scope = sstrdup(scope);
			ast[ast_counter].line = tmp_line;
			ast[ast_counter].column = tmp_column;
			ast[ast_counter].scpline = scope_line;
			ast[ast_counter].scpcolumn = scope_column;
			ast_counter++;
			ast = srealloc(ast, sizeof(AST) * ast_counter * 2);
			continue;
		}

		/* PARSE IDENTIFIER ASSIGNMENT */

		//overflow_control(i, MISSING_ARG);
		if (tokens[i].token_type == IDENTIFIER && 
			(tokens[i + 1].token_type == SYMBOL_ASSIGN || 
			tokens[i + 1].token_type == SYMBOL_LBRACKET))
		{
			char* var_name = tokens[i].value;
			EXPR** dims = NULL;
			size_t dim_count = 0;
			bool dim_key = 0;

			if (tokens[i + 1].token_type == SYMBOL_LBRACKET)
			{
				/*
					n[array_dims] = expression;
					  ^
					  |- i+2
				*/
				i+=2;
				while (i < tokens_counter && tokens[i].token_type != SYMBOL_LBRACKET)
				{
            		dims = srealloc(dims, sizeof(EXPR*) * (dim_count + 1));
            		dims[dim_count++] = parse_expression(&i, 0);

           			if (tokens[i].token_type != SYMBOL_COMMA)
                		break;
					i++;
				}

				if (tokens[i].token_type != SYMBOL_RBRACKET)
					parser_error(tokens[i - 1].line, tokens[i - 1].column, WRONG_EXPRESSION);
				if (tokens[i + 1].token_type != SYMBOL_ASSIGN)
					break;

				i++;
				dim_key = 1;
			}
			else 
				i++;

			if (tokens[i].token_type != SYMBOL_ASSIGN)
				break;
			i++;

			ast[ast_counter] = parse_assignment(&i, ast_counter);
			ast[ast_counter].assignment.name = var_name;
			ast[ast_counter].assignment.dim_key = dim_key;
			ast[ast_counter].assignment.dims = dims;
			ast[ast_counter].assignment.dimc = dim_count;
			AST_NODE_COMMIT();
			continue;
		}

		/* PARSE CALL */
		overflow_control(i, MISSING_ARG);
		if (tokens[i].token_type == IDENTIFIER && tokens[i + 1].token_type == SYMBOL_LPAREN)
		{
			ast[ast_counter] = parse_call(&i, ast_counter);
			AST_NODE_COMMIT();
			continue;
		}

		/* PARSE */
		switch (tokens[i].token_type)
		{
			case KEYWORD_INCLUDE:
				ast[ast_counter] = parse_include(&i, ast_counter);
				AST_NODE_COMMIT();
				break;
			case KEYWORD_MACRO:
				ast[ast_counter] = parse_macro(&i, ast_counter);
				AST_NODE_COMMIT();
				break;
			case KEYWORD_RETURN:
				ast[ast_counter] = parse_return(&i, ast_counter);
				AST_NODE_COMMIT();
				break;
			case KEYWORD_JUMPER:
				ast[ast_counter] = parse_jumper(&i, ast_counter);
				AST_NODE_COMMIT();
				break;
			case KEYWORD_LABEL:
				ast[ast_counter] = parse_label(&i, ast_counter);
				AST_NODE_COMMIT();
				break;
			case KEYWORD_FUNCTION:
				if (strcmp(scope, "global") != 0)
					parser_error(tokens[i].line, tokens[i].column, UNEXPECTED_FUNCTION);

				ast[ast_counter] = parse_function(&i, ast_counter);
				AST_NODE_COMMIT();
				scope_line = tokens[i].line;
				scope_column = tokens[i].column;
				break;
			case SYMBOL_HASH:
				// Preprocessor directive
				break;
			default:
				parser_error(tokens[i].line, tokens[i].column, UNEXPECTED);
		}
	}

	if (strcmp(scope, "global") != 0)
		parser_error(scope_line, scope_column, UNEXPECTED_FUNCTION);
}
