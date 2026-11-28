#ifndef S21_CAT_H
#define S21_CAT_H

#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_BUFFER_MAX 4096

typedef struct {
  int b;              // number non-blank output lines
  int e;              // display $ at end of each line (implies -v)
  int ee;             // display $ at end of each line
  int n;              // number all output lines
  int s;              // squeeze multiple adjacent blank lines
  int t;              // display tabs as ^I (implies -v)
  int tt;             // display tabs as ^I
  int v;              // display non-printing characters
  int print_ch_done;  // flag to track if character was already printed
} options;

static struct option long_options[] = {
    {"number-nonblank", no_argument, 0, 'b'},
    {"show-ends", no_argument, 0, 'e'},
    {"number", no_argument, 0, 'n'},
    {"squeeze-blank", no_argument, 0, 's'},
    {"show-tabs", no_argument, 0, 't'},
    {"show-nonprinting", no_argument, 0, 'v'},
    {0, 0, 0, 0}};

static const char* short_options = "benstvET";

int scan_opt(int argc, char** argv, options* opt);
void cat_option(FILE* file_name, options* opt);
void char_option_cat(unsigned char ch, options* opt);

#endif  // S21_CAT_H