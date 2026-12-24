CC ?= cc
CFLAGS ?= -O2 -Wall -Wextra
PREFIX ?= $(HOME)/.local

UNAME_S := $(shell uname -s)
SYS_LIBS :=
ifeq ($(UNAME_S),Linux)
	SYS_LIBS := -lpthread -lm
endif

.PHONY: all clean test bootstrap docs install uninstall

all: build/shec

build/libshe_runtime.a: runtime/she_runtime.c runtime/she_runtime.h
	@mkdir -p build
	$(CC) $(CFLAGS) -c runtime/she_runtime.c -o build/she_runtime.o
	ar rcs build/libshe_runtime.a build/she_runtime.o

build/shec: build/libshe_runtime.a bootstrap/shec.ll selfhost/*.she
	$(CC) -O2 -Wno-override-module bootstrap/shec.ll build/libshe_runtime.a -o build/shec_boot $(SYS_LIBS)
	./build/shec_boot build selfhost/shec.she -o build/shec
	@rm -f build/shec_boot

bootstrap: build/shec
	./build/shec build selfhost/shec.she -o /tmp/shec_s2 --emit-ll
	$(CC) -O0 -Wno-override-module /tmp/shec_s2.ll build/libshe_runtime.a -o /tmp/shec_s2 $(SYS_LIBS)
	/tmp/shec_s2 build selfhost/shec.she -o /tmp/shec_s3 --emit-ll
	diff -s /tmp/shec_s2.ll /tmp/shec_s3.ll
	@rm -f /tmp/shec_s2 /tmp/shec_s2.ll /tmp/shec_s3.ll

test: build/shec
	bash test/run_tests.sh

docs: build/shec
	./build/shec run tools/docgen.she

install: build/shec build/libshe_runtime.a
	install -d $(PREFIX)/bin $(PREFIX)/lib/she/std
	install -m 755 build/shec $(PREFIX)/bin/shec
	install -m 644 build/libshe_runtime.a $(PREFIX)/lib/she/libshe_runtime.a
	install -m 644 std/*.she std/she_raylib.c $(PREFIX)/lib/she/std/

uninstall:
	rm -rf $(PREFIX)/bin/shec $(PREFIX)/lib/she

clean:
	rm -rf build
