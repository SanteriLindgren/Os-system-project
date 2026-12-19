# OS and systemprogramming projects

C implementations for three projects from Operating systems and systemprogramming course repository: reverse, unix utilities (my-cat, my-grep, my-zip, my-unzip), and the wish shell.

## Files
- `project1-reverse/reverse.c`
- `project2-utilities/my-cat.c`
- `project2-utilities/my-grep.c`
- `project2-utilities/my-zip.c`
- `project2-utilities/my-unzip.c`
- `project3-shell/wish.c`

## Compiling
Tested on Ubuntu (WSL) with gcc:

```bash
gcc -o project1-reverse/reverse project1-reverse/reverse.c -Wall -Werror
gcc -o project2-utilities/my-cat project2-utilities/my-cat.c -Wall -Werror
gcc -o project2-utilities/my-grep project2-utilities/my-grep.c -Wall -Werror
gcc -o project2-utilities/my-zip project2-utilities/my-zip.c -Wall -Werror
gcc -o project2-utilities/my-unzip project2-utilities/my-unzip.c -Wall -Werror
gcc -o project3-shell/wish project3-shell/wish.c -Wall -Werror
```

## Running
```bash
# reverse
./project1-reverse/reverse [input.txt] [output.txt]

# unix utilities
./project2-utilities/my-cat file1.txt [file2.txt ...]
./project2-utilities/my-grep searchterm [file1.txt ...]
./project2-utilities/my-zip file1.txt [file2.txt ...] > out.z
./project2-utilities/my-unzip out.z

# wish shell
./project3-shell/wish [batch.txt]
```