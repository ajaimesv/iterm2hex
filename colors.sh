#!/bin/bash

TEXT="The quick brown fox jumps over the lazy dog"

# Loop through standard ANSI colors (0-15)
for COLOR in {0..15}; do
  echo -e "Color ${COLOR}: \033[38;5;${COLOR}m${TEXT}\033[0m"
done

# Reset color
echo -e "\033[0m"
