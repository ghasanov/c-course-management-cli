# Course Management CLI

A command-line Course Management System written in C with modular libraries, dynamic memory allocation, file I/O, multi-field search and filtering, sorting, input error control, and command-line arguments.

## Data Model

- `CourseCategory` (`enum`): `CATEGORY_CORE`, `CATEGORY_ELECTIVE`, `CATEGORY_LAB`, `CATEGORY_SEMINAR`
- `Instructor` (`struct`): `first_name`, `last_name`, `email` (nested struct)
- `Course` (`struct`):
  - `id`
  - `code`
  - `title`
  - `credits`
  - `category`
  - `instructor`

## Project Files

- `main.c`: Program entry point, initialization, argument/menu dispatch, and cleanup
- `course.h` / `course.c`: Data structures, dynamic array storage, CRUD, search/filter, and sorting
- `file_cli.h` / `file_cli.c`: File persistence, CLI argument handling, input validation, and interactive menu
- `.gitignore`: Ignores build artifacts and OS/editor files

## Build

```bash
clang -Wall -Wextra -std=c11 main.c course.c file_cli.c -o app