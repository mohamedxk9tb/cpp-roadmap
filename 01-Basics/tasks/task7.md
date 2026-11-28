# Task 7 - Word Counter and Reverser

Related note: [07 - Strings](../notes/07-strings.md)

## Goal

Read a sentence, count its words, and print the sentence reversed character by character.

## Steps

1. Create `task7.cpp` and read a full line with `std::getline`.
2. Count the words by counting spaces, then adding one if the line is not empty. Trim the edge case of an empty line.
3. Build a reversed string by looping from the last index down to 0 and appending each character.
4. Print the word count and the reversed sentence.

## Check yourself

- Does an empty line give 0 words, not 1?
- Does "hello world" reverse to "dlrow olleh"?
- Did you use `length() - 1` for the last index?
- Test with a single word and with a sentence that has double spaces. What breaks?
