# get_next_line

**Reading a file line by line, when you can only ask for bytes.**

42 Urduliz · February 2023 · Solo · C, static variables

## The brief

The system knows nothing about lines. You ask it for 42 bytes and it gives you 42 bytes: half a line, or three and a bit. The project
is a function that gives one whole line each time it is called, without reading the entire file, and that works in the same way with
a buffer of 1 byte or of a million.

## My solution

```
file      one\ntwo\nthree
read      one\ntw            a piece of the size of the buffer
answer    one\n              up to the line break
pending   tw                 waits for the next call
```

1. **Read until there is a line break**, adding each piece to what was pending.
2. **Cut there.** The line goes out, and the rest waits in a `static` variable, which is still there when the function is called again.
3. **One place for each file.** Several files can be half read at the same time without mixing.

If reading fails, what was pending is freed: the caller never gets half a line as if it were good.

## Try it

```bash
git clone https://github.com/enekomb/get_next_line.git
cd get_next_line
make
./read_lines README.md
```

`read_lines` shows a file with its lines numbered. Without a file it reads what you type, and ends with `Ctrl+D`. `make test` checks
empty files, lines of 5,000 characters, two files at once and reading errors, with five sizes of buffer.

In your own program:

```c
line = get_next_line(fd);
while (line)
{
	printf("%s", line);
	free(line);
	line = get_next_line(fd);
}
```

| System | What you need |
|---|---|
| Linux | `sudo apt install build-essential git` on Debian or Ubuntu |
| macOS | `xcode-select --install` |
| Windows | [WSL](https://learn.microsoft.com/windows/wsl/install), and then the same as on Linux |

## The code

```
get_next_line.c  Reads, cuts and keeps the rest
text.c           Counts, copies and joins texts
read_lines.c     Small program to try it
test/            Checks with several sizes of buffer
```

---

After handing it in I have gone over it with the help of AI (Claude Code): it used to free the same memory twice if reading failed in the middle of a line, and it only kept one file at a time. If you are at 42, read it to understand it, but
write your own: that is what the project is for.

[MIT](LICENSE) · Eneko Muñoz Bordona
