# Tests on a PC, with made-up files only:  make -C tests
CC ?= gcc
PYTHON ?= $(shell python3 -c "print('python3')" 2>/dev/null || echo python)
SAN ?= $(shell echo "int main(void){return 0;}" | $(CC) -x c -fsanitize=address,undefined -o /dev/null - 2>/dev/null && echo -g -fsanitize=address,undefined)
.PHONY: test
test:
	@mkdir -p build
	$(CC) -std=gnu11 -O2 -Wall host_misc.c ../source/kit.c -o build/host_misc
	./build/host_misc self
	$(CC) -std=gnu11 -O2 -Wall $(SAN) host_webfont.c ../source/webfont.c -o build/host_webfont
	./build/host_webfont
	$(CC) -std=gnu11 -O2 -Wall host_kit.c ../source/kit.c -o build/host_kit
	$(PYTHON) -I test_kit.py build/host_kit
	$(PYTHON) -I ../tools/make_gm9.py --check
