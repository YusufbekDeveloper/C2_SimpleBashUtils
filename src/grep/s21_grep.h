#ifndef S21_GREP_H
#define S21_GREP_H

#include <getopt.h>
#include <regex.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_PATTERNS 1000
#define MAX_LINE_LENGTH 4096
#define MAX_FILENAME_LENGTH 256

typedef struct {
  int e_flag;  // pattern
  int i_flag;  // ignore case
  int v_flag;  // invert match
  int c_flag;  // count only
  int l_flag;  // files with matches only
  int n_flag;  // line numbers
  int h_flag;  // no filenames
  int s_flag;  // suppress errors
  int f_flag;  // patterns from file
  int o_flag;  // only matching parts
  char patterns[MAX_PATTERNS][MAX_LINE_LENGTH];
  int pattern_count;
  char pattern_file[MAX_FILENAME_LENGTH];
} grep_flags;

// Function prototypes
void init_flags(grep_flags* flags);

int parse_arguments(int argc, char* argv[], grep_flags* flags);

int process_file(const char* filename, grep_flags* flags, int file_count);

int process_pattern_file(const char* filename, grep_flags* flags);

int match_line(const char* line, grep_flags* flags);

void print_line(const char* line, const char* filename, int line_number,
                grep_flags* flags, int file_count);

void print_count(const char* filename, int count, grep_flags* flags,
                 int file_count);

void print_filename(const char* filename);

int compile_regex(regex_t* regex, const char* pattern, int ignore_case);

void print_matches_only(const char* line, const char* filename, int line_number,
                        grep_flags* flags, int file_count);

#endif  // S21_GREP_H
