# Build the prime-palindrome search.
#
# The program needs CLN (Class Library for Numbers). It is located with
# pkg-config, falling back to Homebrew or a plain /usr/local install.

ifeq ($(origin CXX),default)
CXX := clang++
endif

CXXFLAGS ?= -std=c++14 -O2 -Wall
LDLIBS   ?= -lcln

space :=
space +=
# Real path, usable quoted in recipes and in the JSON compilation database.
SRC := cln$(space)test/cln$(space)test/main.cpp
# Same path with make escapes, for prerequisite/dependency lists.
SRC_DEP := cln\ test/cln\ test/main.cpp
BIN := bin/prime-palindrome

ifeq ($(shell pkg-config --exists cln 2>/dev/null && echo yes),yes)
CPPFLAGS += $(patsubst -I%,-isystem %,$(shell pkg-config --cflags-only-I cln))
LDFLAGS  += $(shell pkg-config --libs-only-L cln)
else
CLN_PREFIX := $(or $(shell brew --prefix cln 2>/dev/null),/usr/local)
CPPFLAGS += -isystem $(CLN_PREFIX)/include
LDFLAGS  += -L$(CLN_PREFIX)/lib
endif

.PHONY: all run clean compile_commands

# The compilation database is built by default: it is one cheap printf, and it
# must exist before an editor opens the source.
all: $(BIN) compile_commands.json

$(BIN): $(SRC_DEP) Makefile
	@mkdir -p $(@D)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) "$(SRC)" $(LDFLAGS) $(LDLIBS) -o $@

run: $(BIN) compile_commands.json
	@./$(BIN)

# Compilation database for clangd/other language servers. Without this file
# clangd climbs out of the project and picks up ../compile_flags.txt, which
# targets a different project (C++20 + boost) and knows nothing about CLN.
#
# Always regenerated when called directly, so flag overrides on the command
# line are captured; the file rule below regenerates only when this Makefile
# changes.
compile_commands:
	@{ printf '[\n  {\n    "directory": "%s",\n    "file": "%s",\n    "arguments": [' "$$PWD" "$(SRC)"; \
	   first=1; for a in $(CXX) $(CPPFLAGS) $(CXXFLAGS); do \
	     if [ $$first = 1 ]; then first=0; else printf ', '; fi; \
	     printf '"%s"' "$$a"; \
	   done; \
	   printf ', "%s"]\n  }\n]\n' "$(SRC)"; } > compile_commands.json

compile_commands.json: Makefile
	@$(MAKE) --no-print-directory compile_commands

clean:
	rm -rf bin compile_commands.json
