.PHONY: all build format tidy cppcheck

all: format cppcheck tidy

build:
	cmake -B build
	cmake --build build

cppcheck:
	cppcheck --enable=all --inconclusive --suppress=missingIncludeSystem --suppress=normalCheckLevelMaxBranches --error-exitcode=1 src/p*

format:
	clang-format -i $(shell find src/p* -name "*.c")
	clang-format -n $(shell find src/p* -name "*.c")
	
	clang-format -i $(shell find src/p* -name "*.h")
	clang-format -n $(shell find src/p* -name "*.h")

tidy: build
	# clang-tidy $$(find src/p2/* -name "*.c" -o -name "*.h") --header-filter='^$$' -p build/
	clang-tidy src/p2/ringbuffer.c src/p2/ringbuffer.h src/p2/stream-saver.c --header-filter='^$$' -p build/

