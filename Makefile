CC      ?= gcc
CXX     ?= g++
CFLAGS  := -m64 -std=c11 -O2 -fwrapv -Wall -Wextra -Werror \
           -Isrc/bb -Isrc/blitzsys -Isrc/game

SRCS := src/blitzsys/blitzsys.c \
        src/bb/bb_data.c \
        src/game/vog_globals.c \
        $(sort $(wildcard src/game/[0-9][0-9]_*.c))

BLITZCC := blitzcc_2002/blitzcc_2002

.PHONY: check blitzcc verify-match clean

check:
	@for f in $(SRCS); do \
		$(CC) $(CFLAGS) -fsyntax-only "$$f" || exit 1; \
	done
	@echo "OK: all $$(echo $(SRCS) | wc -w) C11 translation units checked cleanly."

blitzcc:
	@$(MAKE) -C blitzcc_2002 CXX="$(CXX)" -j$$(nproc)

verify-match: blitzcc
	@python3 build/verify_match.py $(if $(BB1111),--bb1111 "$(BB1111)",)

clean:
	@$(MAKE) -C blitzcc_2002 clean
	@rm -f build/vog.1111 build/vog.asm
