#include "course.h"
#include "file_cli.h"
#include <stdio.h>

#define DATA_FILE "courses.db"

int main(int argc, char *argv[]) {
    CourseList courses;

    course_list_init(&courses);
    load_courses_from_file(DATA_FILE, &courses);

    if (!handle_cli_args(argc, argv, DATA_FILE, &courses)) {
        run_interactive_cli(DATA_FILE, &courses);
    }

    course_list_free(&courses);
    return 0;
}