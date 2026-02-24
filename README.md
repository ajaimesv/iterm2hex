# iTerm2 to hex file converter

This program converts an iterm2 [theme file](https://iterm2colorschemes.com/) into a hex file containing hex colors suitable for [setvtrgb](https://manpages.debian.org/bookworm/kbd/setvtrgb.8.en.html).

The `themes` directory contains multiple converted theme files, ready to try.

## Compiling and running the program

Compiling the code:
```shell
c++ -std=c++17 -O2 -Wall -Wextra -pedantic src/main.cpp src/pugixml.cpp -o ./iterm2hex
```

Running the program:
```shell
./iterm2hex < some-theme.itermcolors > some-theme.hex
```

Also, `colors.sh` is a small script to visualize the applied TTY colors.

## Testing in TTY

> **Note:** A hex file is not intended to use with a terminal emulator like Alacitty, Kitty or iTerm.

Try the following from a real TTY terminal:

```shell
setvtrgb themes/Everblush.hex
```

## Thank you

Thanks to:

- The wonderful [pugixml](https://github.com/zeux/pugixml) project.

