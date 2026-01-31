# Mini Version Control System (Git-like) in C++

## Overview
A lightweight version control system inspired by Git, implemented in C++.  
The project demonstrates core version-control concepts such as content-addressed
storage using SHA-1 hashing, snapshot-based commits, commit history traversal,
and restoring previous versions.

## Features
- Repository initialization
- SHA-1 based content hashing
- Snapshot-based commits
- Commit history (`log`, `log --all`)
- Checkout to restore previous versions
- HEAD pointer tracking

## Commands
- `vcs init`
- `vcs commit -m "message"`
- `vcs log`
- `vcs log --all`
- `vcs checkout <commit-hash>`
- `vcs head`

## How It Works
Each commit stores a snapshot mapping filenames to hashed file contents.
Commits are linked using parent pointers, and HEAD tracks the current state.

## Limitations
- No branching or merging
- Tracks files in a single directory
- Simplified compared to full Git

## Author
Aditya Kumar
