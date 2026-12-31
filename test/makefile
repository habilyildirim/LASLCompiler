.DEFAULT_GOAL := all

COMPILER = ../bin/lc
COMPILER_ABS = $(abspath $(COMPILER))
AFL = afl-fuzz

SOURCES = $(wildcard *.lasl)
TARGETS = $(patsubst %.lasl,bin/%,$(SOURCES))

.PHONY: all run clear fuzz-one

# Normal compilation
all: $(TARGETS)

bin:
	mkdir -p bin

bin/%: %.lasl | bin
	$(COMPILER) -c $< -o $@

# Fuzz all LASL files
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

# Fuzz a single LASL file
fuzz-one:
	test -f "$(FILE)"
	rm -rf fuzz
	mkdir -p fuzz
	cp "$(FILE)" fuzz/
	cp -r modules fuzz/
	cd fuzz && \
	if [ -d ../fuzzout/default ]; then \
		$(AFL) -i - -o ../fuzzout -- $(COMPILER_ABS) -c @@ -o /dev/null; \
	else \
		$(AFL) -i . -o ../fuzzout -- $(COMPILER_ABS) -c @@ -o /dev/null; \
	fi

clear:
	rm -rf bin fuzz fuzzout
