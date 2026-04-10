.PHONY: all build format tidy cppcheck

all: format tidy cppcheck build

build:
	cmake -B build
	cmake --build build

cppcheck:
	cppcheck --enable=all --inconclusive --suppress=missingIncludeSystem --error-exitcode=1 src/p*

format:
	clang-format -i $(shell find src/p* -name "*.c")
	clang-format -n $(shell find src/p* -name "*.c")

tidy:
	clang-tidy --fix $(shell find src/p* -name "*.c") --header-filter='^$$' -p build/

