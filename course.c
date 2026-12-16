#include "course.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INITIAL_CAPACITY 8

static void to_lower_copy(const char *src, char *dst, size_t dst_size) {
    size_t i = 0;
    if (dst_size == 0) {
        return;
    }
    while (src[i] != '\0' && i + 1 < dst_size) {
        dst[i] = (char)tolower((unsigned char)src[i]);
        i++;
    }
    dst[i] = '\0';
}

static int contains_substring_ci(const char *haystack, const char *needle) {
    char h_low[160];
    char n_low[160];
    if (!haystack || !needle) {
        return 0;
    }
    if (needle[0] == '\0') {
        return 1;
    }
    to_lower_copy(haystack, h_low, sizeof(h_low));
    to_lower_copy(needle, n_low, sizeof(n_low));
    return strstr(h_low, n_low) != NULL;
}

void course_list_init(CourseList *list) {
    list->items = NULL;
    list->count = 0;
    list->capacity = 0;
}

void course_list_free(CourseList *list) {
    free(list->items);
    list->items = NULL;
    list->count = 0;
    list->capacity = 0;
}

int course_list_reserve(CourseList *list, size_t min_capacity) {
    size_t new_cap;
    Course *resized;

    if (min_capacity <= list->capacity) {
        return 1;
    }

    new_cap = (list->capacity == 0) ? INITIAL_CAPACITY : list->capacity;
    while (new_cap < min_capacity) {
        new_cap *= 2;
    }

    resized = (Course *)realloc(list->items, new_cap * sizeof(Course));
    if (!resized) {
        return 0;
    }

    list->items = resized;
    list->capacity = new_cap;
    return 1;
}

int course_add(CourseList *list, Course course) {
    if (course_find_index_by_id(list, course.id) != -1) {
        return 0;
    }
    if (!course_list_reserve(list, list->count + 1)) {
        return 0;
    }
    list->items[list->count] = course;
    list->count++;
    return 1;
}

int course_find_index_by_id(const CourseList *list, int id) {
    size_t i;
    for (i = 0; i < list->count; i++) {
        if (list->items[i].id == id) {
            return (int)i;
        }
    }
    return -1;
}

int course_update_by_id(CourseList *list, int id, Course updated) {
    int idx = course_find_index_by_id(list, id);
    if (idx == -1) {
        return 0;
    }
    if (updated.id != id && course_find_index_by_id(list, updated.id) != -1) {
        return 0;
    }
    list->items[idx] = updated;
    return 1;
}

int course_delete_by_id(CourseList *list, int id) {
    int idx = course_find_index_by_id(list, id);
    size_t i;
    if (idx == -1) {
        return 0;
    }
    for (i = (size_t)idx; i + 1 < list->count; i++) {
        list->items[i] = list->items[i + 1];
    }
    list->count--;
    return 1;
}

const char *category_to_string(CourseCategory category) {
    switch (category) {
        case CATEGORY_CORE:     return "Core";
        case CATEGORY_ELECTIVE: return "Elective";
        case CATEGORY_LAB:      return "Lab";
        case CATEGORY_SEMINAR:  return "Seminar";
        default:                return "Unknown";
    }
}

int category_from_int(int value, CourseCategory *out) {
    if (value < CATEGORY_CORE || value > CATEGORY_SEMINAR) {
        return 0;
    }
    if (out) {
        *out = (CourseCategory)value;
    }
    return 1;
}

void course_print_one(const Course *c) {
    printf("ID: %d | Code: %-10s | Title: %-28s | Credits: %d | Category: %-8s | Instructor: %s %s (%s)\n",
           c->id,
           c->code,
           c->title,
           c->credits,
           category_to_string(c->category),
           c->instructor.first_name,
           c->instructor.last_name,
           c->instructor.email);
}

void course_print_all(const CourseList *list) {
    size_t i;
    if (list->count == 0) {
        printf("No courses stored.\n");
        return;
    }
    printf("\n--- Total Courses: %zu ---\n", list->count);
    for (i = 0; i < list->count; i++) {
        printf("%zu. ", i + 1);
        course_print_one(&list->items[i]);
    }
}

void course_filter_init(CourseFilter *filter) {
    memset(filter, 0, sizeof(*filter));
}

int course_matches_filter(const Course *c, const CourseFilter *filter) {
    if (filter->use_id && c->id != filter->id) {
        return 0;
    }
    if (filter->use_code && !contains_substring_ci(c->code, filter->code)) {
        return 0;
    }
    if (filter->use_title && !contains_substring_ci(c->title, filter->title)) {
        return 0;
    }
    if (filter->use_credits && c->credits != filter->credits) {
        return 0;
    }
    if (filter->use_category && c->category != filter->category) {
        return 0;
    }
    if (filter->use_inst_first && !contains_substring_ci(c->instructor.first_name, filter->inst_first)) {
        return 0;
    }
    if (filter->use_inst_last && !contains_substring_ci(c->instructor.last_name, filter->inst_last)) {
        return 0;
    }
    if (filter->use_inst_email && !contains_substring_ci(c->instructor.email, filter->inst_email)) {
        return 0;
    }
    return 1;
}

void course_search_and_filter(const CourseList *list, const CourseFilter *filter) {
    size_t i;
    size_t matches = 0;

    printf("\n--- Matching Courses ---\n");
    for (i = 0; i < list->count; i++) {
        if (course_matches_filter(&list->items[i], filter)) {
            matches++;
            printf("%zu. ", matches);
            course_print_one(&list->items[i]);
        }
    }

    if (matches == 0) {
        printf("No courses matched your search/filter criteria.\n");
    } else {
        printf("Total matched: %zu\n", matches);
    }
}

static int compare_courses(const Course *a, const Course *b, SortField field, int descending) {
    int cmp = 0;

    switch (field) {
        case SORT_BY_ID:
            cmp = (a->id > b->id) - (a->id < b->id);
            break;
        case SORT_BY_CODE:
            cmp = strcmp(a->code, b->code);
            break;
        case SORT_BY_TITLE:
            cmp = strcmp(a->title, b->title);
            break;
        case SORT_BY_CREDITS:
            cmp = (a->credits > b->credits) - (a->credits < b->credits);
            break;
        case SORT_BY_CATEGORY:
            cmp = strcmp(category_to_string(a->category), category_to_string(b->category));
            break;
        case SORT_BY_INST_FIRST:
            cmp = strcmp(a->instructor.first_name, b->instructor.first_name);
            break;
        case SORT_BY_INST_LAST:
            cmp = strcmp(a->instructor.last_name, b->instructor.last_name);
            break;
        case SORT_BY_INST_EMAIL:
            cmp = strcmp(a->instructor.email, b->instructor.email);
            break;
        default:
            cmp = 0;
            break;
    }

    if (cmp == 0) {
        cmp = (a->id > b->id) - (a->id < b->id);
    }

    return descending ? -cmp : cmp;
}

void course_sort(CourseList *list, SortField field, int descending) {
    size_t i, j;
    if (list->count < 2) {
        return;
    }

    for (i = 0; i + 1 < list->count; i++) {
        size_t best = i;
        for (j = i + 1; j < list->count; j++) {
            if (compare_courses(&list->items[j], &list->items[best], field, descending) < 0) {
                best = j;
            }
        }
        if (best != i) {
            Course temp = list->items[i];
            list->items[i] = list->items[best];
            list->items[best] = temp;
        }
    }
}