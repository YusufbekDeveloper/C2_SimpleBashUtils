#include "s21_cat.h"

#include <getopt.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int global_line_number = 1;
static int global_prev_blank = 0;

int main(int argc, char* argv[]) {
  FILE* file_name;
  options opt = {0};
  int status = 0;

  if (!scan_opt(argc, argv, &opt)) {
    status = 1;
  }

  if (status == 0) {
    if (argc == 1 || (optind >= argc)) {
      cat_option(stdin, &opt);
    } else {
      while (optind < argc) {
        if (strcmp(argv[optind], "-") == 0) {
          cat_option(stdin, &opt);
        } else {
          file_name = fopen(argv[optind], "r");
          if (file_name == NULL) {
            fprintf(stderr, "%s: %s: No such file or directory\n", argv[0],
                    argv[optind]);
            status = 1;
          } else {
            cat_option(file_name, &opt);
            fclose(file_name);
          }
        }
        optind++;
      }
    }
  }
  return status;
}

int scan_opt(int argc, char** argv, options* opt) {
  int option, option_index = -1;
  int success = 1;

  optind = 1;

  while ((option = getopt_long(argc, argv, short_options, long_options,
                               &option_index)) != -1) {
    switch (option) {
      case 'b':
        opt->b = 1;
        opt->n = 0;
        break;
      case 'e':
        opt->e = 1;
        opt->v = 1;
        break;
      case 'E':
        opt->ee = 1;
        break;
      case 'n':
        if (!opt->b) {
          opt->n = 1;
        }
        break;
      case 's':
        opt->s = 1;
        break;
      case 't':
        opt->t = 1;
        opt->v = 1;
        break;
      case 'T':
        opt->tt = 1;
        break;
      case 'v':
        opt->v = 1;
        break;
      case '?':
        fprintf(stderr, "usage: %s [-benstvET] [file ...]\n", argv[0]);
        success = 0;
        break;
    }
  }
  return success;
}

void cat_option(FILE* file_name, options* opt) {
  char file_buffer[FILE_BUFFER_MAX];

  while (fgets(file_buffer, FILE_BUFFER_MAX, file_name)) {
    int length = strlen(file_buffer);
    int is_blank = (length == 1 && file_buffer[0] == '\n');

    if (opt->s && is_blank && global_prev_blank) {
      continue;
    }
    global_prev_blank = is_blank;

    if (opt->b) {
      if (!is_blank) {
        printf("%6d\t", global_line_number++);
      }
    } else if (opt->n) {
      printf("%6d\t", global_line_number++);
    }

    for (int i = 0; i < length; i++) {
      unsigned char ch = file_buffer[i];
      char_option_cat(ch, opt);
    }
  }
}

void char_option_cat(unsigned char ch, options* opt) {
  opt->print_ch_done = 0;

  if (opt->tt && ch == '\t') {
    printf("^I");
    opt->print_ch_done = 1;
  }

  if ((opt->ee || opt->e) && ch == '\n') {
    printf("$\n");
    opt->print_ch_done = 1;
  }

  if (!opt->print_ch_done && (opt->v || opt->e || opt->t)) {
    if (ch == '\t') {
      if (opt->t) {
        printf("^I");
      } else {
        putchar(ch);
      }
      opt->print_ch_done = 1;
    } else if (ch == '\n') {
      if (opt->e) {
        printf("$\n");
      } else {
        putchar(ch);
      }
      opt->print_ch_done = 1;
    } else if (ch >= 32 && ch < 127) {
      putchar(ch);
      opt->print_ch_done = 1;
    } else if (ch == 127) {
      printf("^?");
      opt->print_ch_done = 1;
    } else if (ch > 127) {
      printf("M-");
      if (ch >= 128 + 32 && ch < 128 + 127) {
        putchar(ch - 128);
      } else if (ch == 128 + 127) {
        printf("^?");
      } else {
        printf("^%c", (ch - 128) + 64);
      }
      opt->print_ch_done = 1;
    } else if (ch < 32) {
      printf("^%c", ch + 64);
      opt->print_ch_done = 1;
    }
  }

  if (!opt->print_ch_done) {
    putchar(ch);
  }
}