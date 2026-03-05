# Buildroot External Tree Bootstrapper - Makefile
# Modular C implementation

CC ?= gcc
CFLAGS ?= -Wall -Wextra -O2 -std=c11
LDFLAGS ?=

TARGET = br2-bootstrap
PREFIX ?= /usr/local
BINDIR = $(PREFIX)/bin

# Source files organized by module
SRCS = \
	src/main.c \
	src/config/config.c \
	src/buildroot/resolver.c \
	src/buildroot/fetcher.c \
	src/external/tree.c \
	src/generator/file_gen.c \
	src/generator/wrapper_gen.c \
	src/utils/logger.c \
	src/utils/string_utils.c \
	src/utils/path_utils.c

OBJS = $(SRCS:.c=.o)
DEPS = $(SRCS:.c=.d)

# Include directories
INCLUDES = -Iinclude -Isrc

.PHONY: all clean install uninstall help

all: $(TARGET)

$(TARGET): $(OBJS)
	@echo "Linking $@..."
	@$(CC) $(OBJS) -o $@ $(LDFLAGS)
	@echo "Build successful: $@"

%.o: %.c
	@echo "Compiling $<..."
	@$(CC) $(CFLAGS) $(INCLUDES) -MMD -MP -c $< -o $@

clean:
	@echo "Cleaning build files..."
	@rm -f $(OBJS) $(DEPS) $(TARGET)
	@echo "Clean complete"

install: $(TARGET)
	@echo "Installing $(TARGET) to $(BINDIR)..."
	@install -d $(BINDIR)
	@install -m 755 $(TARGET) $(BINDIR)/$(TARGET)
	@echo "Installation complete"

uninstall:
	@echo "Uninstalling $(TARGET) from $(BINDIR)..."
	@rm -f $(BINDIR)/$(TARGET)
	@echo "Uninstall complete"

help:
	@echo "Buildroot External Tree Bootstrapper - Build System"
	@echo ""
	@echo "Targets:"
	@echo "  all        - Build the br2-bootstrap binary (default)"
	@echo "  clean      - Remove build artifacts"
	@echo "  install    - Install to $(PREFIX)/bin"
	@echo "  uninstall  - Remove from $(PREFIX)/bin"
	@echo "  help       - Show this help message"
	@echo ""
	@echo "Variables:"
	@echo "  CC         - C compiler (default: gcc)"
	@echo "  CFLAGS     - Compiler flags (default: -Wall -Wextra -O2 -std=c11)"
	@echo "  PREFIX     - Installation prefix (default: /usr/local)"
	@echo ""
	@echo "Examples:"
	@echo "  make"
	@echo "  make clean"
	@echo "  sudo make install"
	@echo "  make PREFIX=~/.local install"

# Include dependency files
-include $(DEPS)

