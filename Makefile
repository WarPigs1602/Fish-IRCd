.PHONY: all test check install clean

all:
	+cmake --build build/configure --config Release

test check: all
	ctest --test-dir build/configure -C Release --output-on-failure

install: all
	cmake --install build/configure --config Release

clean:
	+cmake --build build/configure --config Release --target clean
