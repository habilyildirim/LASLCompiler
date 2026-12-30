COMPILER = ../bin/lc
SOURCES = $(wildcard *.lasl)
TARGETS = $(patsubst %.lasl,bin/%,$(SOURCES))

all: $(TARGETS)

bin:
	mkdir -p bin

bin/%: %.lasl | bin
	$(COMPILER) -c $< -o $@

clear:
	rm -f $(TARGETS)

.PHONY: all clear
