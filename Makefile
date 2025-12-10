# Compiler and flags
CC = gcc
CFLAGS = -g -Wall

# Executable name
TARGET = resultc

# Source files
SRCS = main.c ast.c symtab.c sema.c eval.c parser.tab.c lex.yy.c
OBJS = $(SRCS:.c=.o)

# Default target
all: $(TARGET)

# Linking the final executable
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

# Rule for parser.tab.c and parser.tab.h
parser.tab.c parser.tab.h: parser.y
	bison -d parser.y

# Rule for lex.yy.c
lex.yy.c: lexer.l parser.tab.h
	flex lexer.l

main.o: parser.tab.h
parser.tab.o: parser.tab.h
lex.yy.o: parser.tab.h
sema.o: sema.h ast.h symtab.h
eval.o: eval.h ast.h symtab.h

# Generic rule for compiling .c to .o
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Clean up build artifacts
clean:
	rm -f $(TARGET) $(OBJS) lex.yy.c parser.tab.c parser.tab.h

.PHONY: all clean
