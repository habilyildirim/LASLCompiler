.DEFAULT_GOAL := all

COMPILER = ../bin/lc
COMPILER_ABS = $(abspath $(COMPILER))
AFL = afl-fuzz

SOURCES = $(wildcard *.lasl)
TARGETS = $(patsubst %.lasl,bin/%,$(SOURCES))

.PHONY: all run clear fuzz-one

all: $(TARGETS)

bin:
	mkdir -p bin

bin/%: %.lasl | bin
	$(COMPILER) -c $< -o $@

run:
	rm -rf fuzz
	mkdir -p fuzz
	cp $(SOURCES) fuzz/
	cp -r modules fuzz/
	cd fuzz && \
	if [ -d ../fuzzout/default ]; then \
		$(AFL) -i - -o ../fuzzout -- $(COMPILER_ABS) -c @@ -o /dev/null; \
	else \
		$(AFL) -i . -o ../fuzzout -- $(COMPILER_ABS) -c @@ -o /dev/null; \
	fi

%.lasl:
	test -f "$@"
	rm -rf fuzz
	mkdir -p fuzz
	cp "$@" fuzz/
	cp -r modules fuzz/
	cd fuzz && \
	if [ -d ../fuzzout/default ]; then \
		$(AFL) -i - -o ../fuzzout -- $(COMPILER_ABS) -c @@ -o /dev/null; \
	else \
		$(AFL) -i . -o ../fuzzout -- $(COMPILER_ABS) -c @@ -o /dev/null; \
	fi

clear:
	rm -rf bin fuzz fuzzout
