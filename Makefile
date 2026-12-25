CC     ?= gcc
CFLAGS := -m64 -std=c11 -O2 -fwrapv -Wall -Wextra -Werror \
          -Isrc/bb -Isrc/blitzsys -Isrc/game

SRCS := src/blitzsys/blitzsys.c \
        src/bb/bb_data.c \
        src/game/vog_globals.c \
        $(sort $(wildcard src/game/[0-9][0-9]_*.c))

.PHONY: check

check:
	@for f in $(SRCS); do \
		$(CC) $(CFLAGS) -fsyntax-only "$$f" || exit 1; \
	done
	@echo "OK: all $$(echo $(SRCS) | wc -w) C11 translation units checked cleanly."
