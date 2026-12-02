# EWU Research Matchmaker

A console application in C (CSE207 Data Structures project). A student enters research interests and the program lists the EWU faculty whose interests match, then lets the student send a supervisor request. An administrator can add, delete, search and display faculty and view pending requests.

## Data structures

| Structure | Used for |
|---|---|
| Singly linked list (head, tail) | Master storage of all faculty records |
| Binary search tree | Index of pointers to list nodes, by faculty code |
| Queue (FIFO) | The student's interests, in the order typed |
| Stack (LIFO) | Faculty matching one interest, printed in reverse |
| Queue (FIFO) | Pending supervisor requests |

## Build and run

```bash
gcc -std=c99 -Wall -Wextra -o matchmaker main.c
./matchmaker
```

Run it from the folder that contains `faculty.txt`. `requests.txt` is created when the first request is queued. No external libraries are needed.

## Menus

- **Main:** 1) User  2) Admin  0) Exit
- **User:** Enter interests (`q` to finish), view matches, then submit a request (name, student ID, email, faculty code; `q` skips). If nothing matches, you are asked for interests again.
- **Admin:** Password is the `PASSWORD` constant in `main.c` (3 attempts).
  - 1) Add
  - 2) Delete
  - 3) Display all
  - 4) Search by code (BST)
  - 5) View pending requests
  - 0) Logout

## Data files

- `faculty.txt`: One faculty per line, `code|name|interest1,interest2,...`. Lines starting with `#` and blank lines are ignored.
- `requests.txt`: One request per line, `name|studentId|email|facultyCode`.

## Limits

- Code: up to 7 characters
- Name: up to 49 characters
- Up to 5 interests, each up to 19 characters
- The `|` character is not allowed in any field.
- A code must not start with `#`.

## Files

- `main.c`: Main program source code
- `faculty.txt`: Sample data (14 fictional faculty)
- `requests.txt`: Sample supervisor request data
- `Project_Report.docx`: Project report
- `README.md`: Project documentation
