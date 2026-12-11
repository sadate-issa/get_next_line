*This project has been created as part of 42 curriculum by saissa-m.*

## Description
get_next_line is a C function that reads a file line by line, one call at a time. It is a project that teaches file descriptor, read, static variables, memory management and buffer manipulation.

The primary goal is to implement a function that returns the next line from a file descriptor each time it is called, handling any buffer size efficiently.

If there is nothing left to read or if an error occurs, it should return NULL.

The returned line should include the terminating \n character, except when the end of the file is reached and the file does not end with a \n character.

In the bonus, the function works with multiple file descriptors simultaneously.

## Instructions

* **Create text files mandatory part:**
* echo "Line 1\nLine 2\nLine 3" > text.txt
* touch empty.txt
* echo -n "No newline at end" > no_newline.txt

* **Create text files bonus part:**
* echo "Fichier 1 ligne 1\nFichier 1 ligne 2\nFichier 1 ligne 3" > file1.txt
* echo "Fichier 2 ligne 1\nFichier 2 ligne 2\nFichier 2 ligne 3" > file2.txt
* **Compilation mandatory part:** gcc -Wall -Wextra -Werror -D BUFFER_SIZE=4 get_next_line.c get_next_line_utils.c
* **Compilation bonus part:** gcc -Wall -Wextra -Werror -D BUFFER_SIZE=4 get_next_line_bonus.c get_next_line_utils_bonus.c
* **Stack size management:** ulimit -s 10000000
* **Time out management for francinette --strict:** --timeout 120.
* **Execution:** ./a.out
* **Test with different files and buffer sizes:**
* empty.txt
* no_newline.txt
* gcc...-D BUFFER_SIZE=1...
* gcc...-D BUFFER_SIZE=9999...
* gcc...-D BUFFER_SIZE=10000000...

## Resources

### Documentation & Tutorials
- [**man read**](https://man7.org/linux/man-pages/man2/read.2.html) - Understanding the `read()` system call
- [**man open**](https://man7.org/linux/man-pages/man2/open.2.html) - File descriptor operations
- [**get_next_line tutorial**](https://www.youtube.com/watch?v=U6hEX-rmGYM)- video tutorial
- [**File descriptor and open**](https://www.codequoi.com/manipuler-un-fichier-a-laide-de-son-descripteur-en-c/) - File handling basics
- [**Read**](https://www.codequoi.com/manipuler-un-fichier-a-laide-de-son-descripteur-en-c/#read--lire-depuis-un-descripteur-de-fichier-en-c) - Understanding read
- [**Static Variables**](https://www.geeksforgeeks.org/c/static-variables-in-c/) - How static variables work
- [**Malloc**](https://www.codequoi.com/malloc-allouer-memoire-en-c/) - Understanding malloc

### AI Usage

AI was used for the following tasks:

| Task | Purpose |
|------|---------|
| **Explanation** | Understanding static variables and file descriptors |
| **Testing strategy** | Creating comprehensive test cases |
| **Documentation** | Writing this README |

## Algorithm Explanation
### Overview
The algorithm uses a static buffer to preserve leftover data between function calls, enabling line-by-line reading without losing track of the file position.

### Key Components

#### 1. **Static Variable (`tmp`)**
- **Mandatory:** `static char *tmp;`
- **Bonus:** `static char *tmp[FOPEN_MAX];`
- **Purpose:** Stores leftover characters after extracting a line
- **Why static?** Preserves data between successive calls to `get_next_line()`

#### 2. **Read Strategy**
The function reads in chunks of `BUFFER_SIZE` bytes until:
- A newline character (`\n`) is found, OR
- The end of file (EOF) is reached

#### 3. **Line Extraction**
Once enough data is available:
1. Extract everything up to and including `\n`
2. Return this as the current line
3. Store the remainder in `tmp` for the next call

### Algorithm Flow

#### **The Main Function: get_next_line()**


**The steps:**

1. **Security check** → “Does the file exist? Can I read it?”

2. **Read and fill** → “I read the file until I find a `\n` (line break) or there is nothing left to read (end of file).”

3. **Extract the line** → “I cut it out to retrieve ONLY the line to return.”

4. **Keep the rest** → “I keep what remains after the `\n` in my static variable for the next call.”

5. **Return the line** → “I return the line!”

6. Call **the get_next_line function again** → “I return the line!”

#### **The Helper Functions**

1. **read_and_fill_tmp()** - Read the file in chunks until it finds `\n` or there is nothing left to read (end of file)

2. **ft_strjoin_and_free()** - Join `s1` and `s2`, then free `s1`

3. **extract_line()** - Cut `tmp` to retrieve ONE line

4. **clean_tmp()** - Keep what remains AFTER `\n`

#### **The utils Functions**
- These functions are part of Libft then already knowed
- These functions are useful in many projects

1. **ft_strchr()** - Searches for `\n`.

2. **ft_strdup()** - Copies a string into another and returns the allocated copy.

3. **ft_strlen()** - Determine the size to allocate with malloc, etc.

4. **ft_substr()** - Extracts part of a character string.

4. **ft_strjoin()** - Concatenates `tmp` and `buff`, and returns the new string.

### Bonus: Multiple File Descriptors
- Use an **array of static pointers** indexed by file descriptor number.
- Use `FD_MAX` to prevent array overflow
