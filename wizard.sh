set -eu
gcc -S -O2 -fno-inline -fno-strict-aliasing -mabi=ms -mno-red-zone -fshort-wchar -ffreestanding -fno-asynchronous-unwind-tables -fno-jump-tables -fno-stack-protector -fno-merge-constants -fno-reorder-blocks-and-partition -fno-toplevel-reorder -fno-tree-loop-distribute-patterns -DVERSION="L\"$1\"" wizard.c -o main.s
python3 imports.py --wizard
python3 assemble.py
ld -mi386pep --subsystem windows -e start -s --no-insert-timestamp -o TerminaWizard.exe main.obj
