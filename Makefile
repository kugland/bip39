all: build test

build/build.ninja:
	meson setup build

build: build/build.ninja .PHONY
	meson compile -C build

test: build
	meson test -C build --print-errorlogs

clean:
	rm -rf build

format: build/build.ninja
	meson compile -C build --ninja-args=clang-format

mkwordlists:
	./mkwordlists.pl

.PHONY:
