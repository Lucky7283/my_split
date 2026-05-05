
# my_split


## Overview

`my_split` splits a string into an array of substrings based on a given separator string. Written in pure C with no external dependencies.

## Function Prototype

```c
string_array *my_split(char *str, char *sep);
```

## Return Type

```c
typedef struct s_string_array {
    char **array;  // NULL-terminated array of strings
} string_array;
```

## How It Works

1. Counts occurrences of the separator in the input string
2. Builds an index list of all separator positions
3. Extracts substrings between separators
4. Returns a NULL-terminated array of strings

## Edge Cases Handled

- Empty string → returns `[NULL]`
- Separator not found → returns original string in array
- Multiple consecutive separators → returns empty strings

## Example

```c
string_array *result = my_split("abc def gh-!", "-");
// result->array: ["abc def gh", "!"]
```
