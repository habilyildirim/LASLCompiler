.PHONY: test
CC = gcc
SRC = main.c common.c preprocessor/preprocessor.c preprocessor/define.c preprocessor/include.c diagnostic.c lexer.c parser.c semantic.c ir.c codegen.c
OBJDIR = build
OBJ = $(addprefix $(OBJDIR)/,$(SRC:.c=.o))
TARGET = bin/lc

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $@

$(OBJDIR)/%.o: %.c
	$(CC) -g -O0 -c $< -o $@

install: $(TARGET)
	cp $(TARGET) /bin/

test:
	AFL_USE_ASAN=1 $(MAKE) CC=afl-clang-fast

clear_all: clean clean_test cleanobj

clear:
	rm $(TARGET)
	rm $(OBJ)

clean_test:
	rm -f *.ll *.s *.o laslir.sir a *.out test/test.c

cleanobj:
	rm $(OBJ)
