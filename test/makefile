.DEFAULT_GOAL := all

COMPILER = ../bin/lc
COMPILER_ABS = $(abspath $(COMPILER))
AFL = afl-fuzz

SOURCES = $(wildcard *.lasl)
TARGETS = $(patsubst %.lasl,bin/%,$(SOURCES))

FUZZ_TARGETS = $(filter %.lasl,$(MAKECMDGOALS))

.PHONY: all clear $(FUZZ_TARGETS)

all: $(TARGETS)

bin:
	mkdir -p bin

bin/%: %.lasl | bin
	$(COMPILER) -c $< -o $@

$(FUZZ_TARGETS):
	test -f "$@"
	rm -rf fuzz fuzzout
	mkdir -p fuzz
	cp "$@" fuzz/
	cp -r modules fuzz/
	mkdir -p fuzzout
	$(AFL) -i fuzz -o fuzzout -- $(COMPILER_ABS) -c @@ -o /dev/null

clear:
	rm -rf bin fuzz fuzzout
