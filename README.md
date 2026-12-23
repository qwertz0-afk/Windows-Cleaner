# Temp Cleaner

## Overview

A small C++ command-line tool that frees disk space by cleaning the Windows `TEMP` folder.

It:

1. Scans `TEMP`, including subfolders.
2. Lists files not modified in the last 30 days, and folders that are empty.
3. Shows how much space the files will free.
4. Asks for confirmation, and deletes only if you type `y`.

> **Warning:** deletion is permanent and does not use the Recycle Bin. Empty folders are removed regardless of their age. Review the list before confirming.

## Prerequisites

- Windows 10 or 11
- MinGW-w64 with GCC 9 or newer (`g++`)

## Installation

1. Download or clone the project, then open a terminal in its folder.
2. Build it:

   ```powershell
   g++ main.cpp -o temp-cleaner
   ```

3. Run it:

   ```powershell
   .\temp-cleaner.exe
   ```
