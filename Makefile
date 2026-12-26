# Build the prime-palindrome search.
#
# The program needs CLN (Class Library for Numbers). It is located with
# pkg-config, falling back to Homebrew or a plain /usr/local install.

ifeq ($(origin CXX),default)
CXX := clang++
endif

CXXFLAGS ?= -std=c++14 -O2 -Wall
LDLIBS   ?= -lcln

SRC := cln\ test/cln\ test/main.cpp
BIN := bin/prime-palindrome

ifeq ($(shell pkg-config --exists cln 2>/dev/null && echo yes),yes)
CPPFLAGS += $(patsubst -I%,-isystem %,$(shell pkg-config --cflags-only-I cln))
LDFLAGS  += $(shell pkg-config --libs-only-L cln)
else
CLN_PREFIX := $(or $(shell brew --prefix cln 2>/dev/null),/usr/local)
CPPFLAGS += -isystem $(CLN_PREFIX)/include
LDFLAGS  += -L$(CLN_PREFIX)/lib
endif

.PHONY: all run clean

all: $(BIN)

$(BIN): $(SRC) Makefile
	@mkdir -p $(@D)
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) $(SRC) $(LDFLAGS) $(LDLIBS) -o $@

run: $(BIN)
	@./$(BIN)

clean:
	rm -rf bin
