# Login System

A small register and login program. Users are saved to `users.txt`, one per line, in the format `username,password`. Logging in reads the file and checks the pair.

## How to build and run

```bash
g++ -std=c++20 -Wall -Wextra -o /tmp/login-system main.cpp
/tmp/login-system
```

Run it from the folder where you want `users.txt` to live. The file is created on the first registration.

## How it works

Registering appends a line to `users.txt` with `std::ios::app`, so old users are not wiped. Logging in reads the file line by line, splits each line at the comma, and compares both parts. Empty usernames and passwords are refused, and a comma in a username is refused too, because a comma would break the file format.

## Sample run

```text
--- Login System ---
1. Register
2. Login
3. Quit
Choose an option: 1
Username: sara
Password: secret123
Registered. Welcome, sara!
```

## A serious warning

Passwords here are stored as plain text, so anyone who opens `users.txt` can read them. That is fine for learning file I/O, and completely unacceptable for a real system. Real systems store a hash, never the password itself, and they add a salt. Do not reuse this design for anything real.

## What it practices

- Notes 06, 07, 11, 13: input, strings, structs, file I/O
- Reading a file line by line and splitting on a delimiter
- Append mode versus truncate mode

## Try it yourself

- Refuse registration when the username already exists.
- Add a third menu option that lists registered usernames, without showing passwords.
- Store each user on a line with a third field, like a registration date.
