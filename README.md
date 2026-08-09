# Overview

A better alternative to the built in `history` command.

## Inspiration

I learned about the `history` command the other day, and I was interested in how it works. How it handles multiple tabs while keeping a linear history, and how useful it can be
(especially for someone like me who types the same command multiple times). I want to create a similar and potentially a better alternative on my own.

## Goals

My main goal is to expand my understanding of `C++`. I also want to learn benchmarking, eventually, I want to compare how responsive my binary is compared to the default
history command, not that a tool like should be time-deterministic, but rather I'd love to see if I can create a tool better than a built-in shell command being used by millions.

## Acceptance

My main criteria of considering this side project 'complete' is the following.

- Can work across multiple windows and can maintain a correct order of commands
- Potentially more responsive than `history`
- Can be useful beyond spitting out the history (can re-execute the last command in history, can delete the history, etc)

## Quick start

### 1. Build and install

From the repo root, run:

```bash
./update_cmd_records.sh
```

That configures, builds, and installs `cmd_records` to `~/.local/bin`. Re-run this script whenever you change the C++ source so the installed binary stays up to date.

### 2. Update your zsh config

Add these lines to `~/.zshrc` (replace the path with your clone location):

```zsh
# cmd_records: binary on PATH + capture hook
export PATH="$HOME/.local/bin:$PATH"
source ~/gitwork/Command-Records/shell/zsh-hook.zsh
```

Then reload your config (or open a new terminal):

```bash
source ~/.zshrc
```

Check that the tool is found:

```bash
which cmd_records
# should print: /home/ahmed/.local/bin/cmd_records
```

### 3. Use it

Run a few commands, then:

```bash
cmd_records --show
```

Each zsh session keeps its own log in a temp file (`$CMD_RECORDS_FILE`). The file is removed when the shell exits.
