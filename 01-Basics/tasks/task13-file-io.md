# Task 13 - Scores File That Saves and Loads

Related note: [13 - File I/O](../notes/13-file-io.md)

## Goal

Save five scores to a file, then read them back in a separate run and print the average.

## Steps

1. Create `task13.cpp`.
2. Ask the user for five integer scores and write them to `scores.txt`, one per line, using `std::ofstream`. Check that the file opened.
3. Close the file, reopen it with `std::ifstream`, and read the scores back with a loop.
4. Print how many scores you read and their average as a `double`.
5. Run the program twice with different scores. Check that the second run overwrites the file, then change the open mode to append and run it again to see the difference.

## Check yourself

- Did you check the file opened in both directions?
- Does the average use a cast, so it is not truncated?
- What happens if you delete `scores.txt` and run the reading part alone?
- Can you explain the difference between the default write mode and `std::ios::app`?
