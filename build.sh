set -e
gcc ${TEST_FLAGS:-} -S -O2 -fno-inline -fno-strict-aliasing -mabi=ms -mno-red-zone -fshort-wchar -ffreestanding -fno-asynchronous-unwind-tables -fno-jump-tables -fno-stack-protector -fno-merge-constants -fno-reorder-blocks-and-partition -fno-toplevel-reorder -fno-tree-loop-distribute-patterns main.c -o main.s
python3 imports.py
python3 assemble.py
ld -mi386pep --subsystem windows -e start -s --no-insert-timestamp -o WoW-Termina.exe main.obj
