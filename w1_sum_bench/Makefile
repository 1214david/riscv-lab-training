CC      := gcc
CFLAGS  := -Wall -Wextra -std=c11

all: bench_O0 bench_O2 asm

bench_O0: sum_bench.c
	$(CC) $(CFLAGS) -O0 sum_bench.c -o bench_O0

bench_O2: sum_bench.c
	$(CC) $(CFLAGS) -O2 sum_bench.c -o bench_O2

asm: sum_bench.c
	$(CC) $(CFLAGS) -O0 -S sum_bench.c -o sum_bench_O0.s
	$(CC) $(CFLAGS) -O2 -S sum_bench.c -o sum_bench_O2.s

run: bench_O0 bench_O2
	./bench_O0
	./bench_O2

clean:
	rm -f bench_O0 bench_O2 sum_bench_O0.s sum_bench_O2.s
