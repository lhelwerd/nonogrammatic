# Implementation files
IMPL:=Nonogram.cc Hints.cc

# File with main function
MAIN:=main

# Object files that are made during compilation
OBJS:=$(IMPL:.cc=.o) main.o

RESDIR:=h
RESEXT:=

ifneq ($(findstring .EXE,$(PATHEXT)),)
	SHELL=cmd.exe
	MAIN:=$(MAIN).exe
endif

CXXFLAGS=-Wall -Wextra -std=c++11

all: CXXFLAGS+=-O2
all: $(MAIN)

.PHONY: debug
debug: DEBUG=1
debug: CXXFLAGS+=-DDEBUG -g
debug: debugmode.txt $(MAIN)

.PHONY: profile
profile: CXXFLAGS+=-pg
profile: clean $(MAIN)

$(MAIN): $(OBJS) main.o
	g++ $(CXXFLAGS) -o $@ $(OBJS) $(LDFLAGS)
main.o: main.cc
	g++ $(CXXFLAGS) -c $<
%.o: %.cc %.h
	g++ $(CXXFLAGS) -c $<

.PHONY: clean
clean:
	-rm -f $(MAIN) $(OBJS) debugmode.txt gmon.out
debugmode.txt:
	-rm -f $(MAIN) $(OBJS) && echo 1 > $@

