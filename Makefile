CC=gcc
CFLAGS=-O2
STRIP=strip
INSTALL=install

INSTALL_PATH=/usr/bin/

SOURCES=$(shell find . -name "*.c")
BINARIES=$(patsubst %.c, %, $(SOURCES))

.PHONY: all clean install

all: $(BINARIES)

%: %.c
	$(CC) $(CFLAGS) $< -o $@
	$(STRIP) $@

install: all
	for f in $(BINARIES); do \
		$(INSTALL) -m 755 $$f $(INSTALL_PATH); \
	done

clean:
	rm -rf $(BINARIES)