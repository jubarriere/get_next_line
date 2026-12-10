*This activity has been created as part of the 42 curriculum by julbarri.*

# Get Next Line

## Description

Get Next Line is a C function that reads a file descriptor *one line at a time*. Each call returns the next line (including the separator, if any) and `NULL` when there is nothing left to read or an error occurs.
The separator is `\n` by default, but this implementation lets you change it easily at compile time, without touching the code.

It takes an open file descriptor as its only parameter:

```c
char    *get_next_line(int fd);
```

### Features

This implementation: 
- Returns one line per call, separator included
- Returns the last line even if the file does not end with the separator
- Works with any `BUFFER_SIZE` (tested with `1`, `42` and `10000000`)
- Reads only what is needed : stops reading as a full line available
- Configurable separator at compile time (`-D "SEP=';'"`), `'\n'` by default
- Returns `NULL` on invalid fd, read error or end of file
- No memory leaks (checked with Valgrind)

The goal of this project is to learn how to :
- Read from a file descriptor with `read()` using a fixed-size buffer
- Keep data between function calls with a **static variable**
- Manage dynamic memory without leaks

### Files

| Files | Content |
|---|---|
|`get_next_line.h` | Prototypes, includes, default `BUFFER_SIZE` and `SEP`|
| `get_next_line.c` | `get_next_line` and its main steps functions (read, extract, update) |
| `get_next_line_utils.c` | String helpers : `ft_strlen`, `ft_strchr`, `ft_strcpy`, `ft_substr`, `ft_strjoinfree` |

## Instructions

### Requirements

- `cc` and `make`
- `Valgrind` (optional, for the memory checks in the Testing section)

### Installation

Clone the repository :
``` bash
git clone https://github.com/jubarriere/get_next_line.git
cd get_next_line
```

### Compilation

`get_next_line` has no makefile : compile its files together with your own `main.c`.

```bash
cc -Wall -Werror -Wextra -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c
```
- `-D BUFFER_SIZE=n` : number of bytes  read by each `read()` call (default: `42`)
- `-D "SEP=';'"` : line separator (default: `'\n'`)

### Execution

`get_next_line` is a function, not a program. It is only used in another program.
Include the header in your code :

```c
#include "get_next_line.h"
```

### Exemple Usage

**Main**

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int main(void)
{
    int     fd;
    char    *line;

    fd = open("test.txt", O_RDONLY);
    line = get_next_line(fd);
    while (line)
    {
        printf("%s", line);
        free(line);
        line = get_next_line(fd);
    }
    close(fd);
    return (0);
}
```

```bash
printf "Salut\nOui\nBye" > test.txt
cc -Wall -Werror -Wextra -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c
./a.out
```
Output :
```
Salut
Oui
Bye
```

### Testing

Test with different buffer sizes and edges cases :

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=1 get_next_line.c get_next_line_utils.c main.c && ./a.out
cc -Wall -Wextra -Werror -D BUFFER_SIZE=10000000 get_next_line.c get_next_line_utils.c main.c && ./a.out
printf "" > test.txt          # empty file
printf "\n\n\n" > test.txt    # only separators
printf "Salut\nOui\nBye" > test.txt   # last line without separator
```

Check memory leaks:

```bash
valgrind --leak-check=full ./a.out
```

## Algorithm

`read()` reads blocks of a fixed size, not lines. A block can stop in the middle of a line, or contain several lines.
So the function keeps a **static buffer called `save`**, which stores what was read but not returned yet.

Each call to `get_next_line` does 4 steps:

1. **Check** the input: `fd < 0` or `BUFFER_SIZE <= 0` returns `NULL`.
2. **Read** (`ft_read_save`): while `save` contains no separator and `read()` returns more than 0 bytes, read `BUFFER_SIZE` bytes and append them to `save`.
3. **Extract** (`ft_extract_line`): copy `save` from the start up to the separator (included), or the whole string if there is no separator (last line of the file).
4. **Update** (`ft_update_save`): keep only what comes after the separator in `save`, and free the old one. If nothing is left, `save` becomes `NULL`.

When `read()` returns `0` and `save` is empty, the end of the file is reached: `save` is freed and the function returns `NULL`.


## Known limitations

- Binary files are not supported (undefined behavior per the subject): the helpers stop at the first `'\0'` byte.
- Only one file descriptor is handled at a time.

## Documentation

The documentation is online: [jubarriere.github.io/get_next_line](https://jubarriere.github.io/get_next_line/). The code is commented with [Doxygen](https://www.doxygen.nl/), so you can generate an HTML documentation of every function.

### Requirements

You need Doxygen installed. Check with:

```bash
doxygen --version
```

If it's missing:

- macOS: `brew install doxygen`
- Fedora: `sudo dnf install doxygen`
- Ubuntu / Debian: `sudo apt install doxygen`
- No sudo (e.g. 42 computers): download the Linux binary from [doxygen.nl/download.html](https://www.doxygen.nl/download.html), extract it in your home folder and run it from there.

### Generate the docs

From the `get_next_line` folder:

```bash
doxygen Doxyfile
xdg-open docs/html/index.html   # open docs/html/index.html on macOS
```

The settings are in `Doxyfile`, and the generated files go in `docs/` (ignored by git).

### Comment style

Each file starts with a short block that describes its role, and each function has a block like this one above it:

```c
/**
 * @brief What the function does, in one line.
 *
 * @param name What this parameter is for.
 * @return What the function gives back.
 */
```

If you add a new function, copy this block and adapt it.

## Resources

- `man 2 read`, `man 2 open`, `man 3 malloc`
- The 42 Get Next Line subject for the expected behavior of the function;
- [Doxygen](https://www.doxygen.nl/) and its [manual](https://www.doxygen.nl/manual/index.html), for the code documentation.

### AI usage

AI was used to explain some concepts (static variables, read), generate test cases and to write this README. The library code was written and understood by me.
