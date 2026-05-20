# Overview
A better alternative to the built in `history` command.

## Inspiration
I learned about the `history` command the other day, and I was interested in how it works. How it handles multiple tabs while keeping a linear history, and how useful it can be
(especially for someone like me who types the same command multiple times). I want to create a similar and potentially a better alternative on my own. 

## Goals
My main goal is to expand my understanding of `C++`. I also want to learn benchmarking, eventually, I want to compare how responsive my binary is compared to the default 
history command, not that a tool like should be time-deterministic, but rather I'd love to see if I can create a tool better than a built-in shell command being used by millions.

# Acceptance
My main criteria of considering this side project 'complete' is the following.
* Can work across multiple windows and can maintain a correct order of commands
* Potentially more responsive than `history`
* Can be useful beyond spitting out the history (can re-execute the last command in histry, can delete the history, etc)
