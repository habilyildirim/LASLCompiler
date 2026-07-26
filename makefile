.PHONY: test
CC = gcc
SRC = main.c common.c preprocessor/preprocessor.c diagnostic.c lexer.c parser.c semantic.c ir.c codegen.c
OBJDIR = build
OBJ = $(addprefix $(OBJDIR)/,$(SRC:.c=.o))
TARGET = bin/seal

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $@

$(OBJDIR)/%.o: %.c
	$(CC) -c $< -o $@

install: $(TARGET)
	cp $(TARGET) /bin/

test:
	./$(TARGET) --Save all --Compile $(F)

clean_all: clean clean_test cleanobj

clean:
	rm $(TARGET)
	rm $(OBJ)

clean_test:
	rm -f *.ll *.s *.o sealir.sir a *.out test/test.c

cleanobj:
	rm $(OBJ)
