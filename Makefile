.PHONY: all build format tidy cppcheck

all: format cppcheck tidy

build:
	cmake -B build
	cmake --build build

cppcheck:
	cppcheck --enable=all --inconclusive --suppress=missingIncludeSystem --error-exitcode=1 src/p*

format:
	clang-format -i $(shell find src/p* -name "*.c")
	clang-format -n $(shell find src/p* -name "*.c")
	
	clang-format -i $(shell find src/p* -name "*.h")
	clang-format -n $(shell find src/p* -name "*.h")

tidy: build
	clang-tidy $$(find src/p2/* -name "*.c" -o -name "*.h") --header-filter='^$$' -p build/

