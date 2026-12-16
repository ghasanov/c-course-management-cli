#ifndef COURSE_H
#define COURSE_H

#include <stddef.h>

typedef enum {
    CATEGORY_CORE = 1,
    CATEGORY_ELECTIVE = 2,
    CATEGORY_LAB = 3,
    CATEGORY_SEMINAR = 4
} CourseCategory;

typedef struct {
    char first_name[40];
    char last_name[40];
    char email[64];
} Instructor;

typedef struct {
    int id;
    char code[20];
    char title[80];
    int credits;
    CourseCategory category;
    Instructor instructor;
} Course;

typedef struct {
    Course *items;
    size_t count;
    size_t capacity;
} CourseList;

typedef struct {
    int use_id;
    int id;
    int use_code;
    char code[20];
    int use_title;
    char title[80];
    int use_credits;
    int credits;
    int use_category;
    CourseCategory category;
    int use_inst_first;
    char inst_first[40];
    int use_inst_last;
    char inst_last[40];
    int use_inst_email;
    char inst_email[64];
} CourseFilter;

typedef enum {
    SORT_BY_ID = 1,
    SORT_BY_CODE,
    SORT_BY_TITLE,
    SORT_BY_CREDITS,
    SORT_BY_CATEGORY,
    SORT_BY_INST_FIRST,
    SORT_BY_INST_LAST,
    SORT_BY_INST_EMAIL
} SortField;

void course_list_init(CourseList *list);
void course_list_free(CourseList *list);
int course_list_reserve(CourseList *list, size_t min_capacity);

int course_add(CourseList *list, Course course);
int course_find_index_by_id(const CourseList *list, int id);
int course_update_by_id(CourseList *list, int id, Course updated);
int course_delete_by_id(CourseList *list, int id);

const char *category_to_string(CourseCategory category);
int category_from_int(int value, CourseCategory *out);

void course_print_one(const Course *c);
void course_print_all(const CourseList *list);

void course_filter_init(CourseFilter *filter);
int course_matches_filter(const Course *c, const CourseFilter *filter);
void course_search_and_filter(const CourseList *list, const CourseFilter *filter);

void course_sort(CourseList *list, SortField field, int descending);

#endif