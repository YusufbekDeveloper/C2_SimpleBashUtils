#include "s21_grep.h"

int main(int argc, char* argv[]) {
  grep_flags flags;
  init_flags(&flags);

  int file_start = parse_arguments(argc, argv, &flags);

  if (file_start < 0) {
    return 1;
  }

  if (flags.pattern_count == 0 && !flags.f_flag) {
    if (!flags.s_flag) {
      fprintf(stderr, "grep: no pattern specified\n");
    }
    return 1;
  }

  // Load patterns from file if -f flag is used
  if (flags.f_flag) {
    if (process_pattern_file(flags.pattern_file, &flags) != 0) {
      return 1;
    }
  }

  int file_count = argc - file_start;

  // If no files specified, read from stdin
  if (file_count == 0) {
    return process_file(NULL, &flags, 1);
  }

  int exit_code = 0;
  for (int i = file_start; i < argc; i++) {
    if (process_file(argv[i], &flags, file_count) != 0) {
      exit_code = 1;
    }
  }

  return exit_code;
}

void init_flags(grep_flags* flags) {
  flags->e_flag = 0;
  flags->i_flag = 0;
  flags->v_flag = 0;
  flags->c_flag = 0;
  flags->l_flag = 0;
  flags->n_flag = 0;
  flags->h_flag = 0;
  flags->s_flag = 0;
  flags->f_flag = 0;
  flags->o_flag = 0;
  flags->pattern_count = 0;
  memset(flags->pattern_file, 0, MAX_FILENAME_LENGTH);
}

int parse_arguments(int argc, char* argv[], grep_flags* flags) {
  int opt;
  int option_index = 0;

  static struct option long_options[] = {{0, 0, 0, 0}};

  while ((opt = getopt_long(argc, argv, "e:ivclnhsf:o", long_options,
                            &option_index)) != -1) {
    switch (opt) {
      case 'e':
        flags->e_flag = 1;
        if (flags->pattern_count < MAX_PATTERNS) {
          strncpy(flags->patterns[flags->pattern_count], optarg,
                  MAX_LINE_LENGTH - 1);
          flags->patterns[flags->pattern_count][MAX_LINE_LENGTH - 1] = '\0';
          flags->pattern_count++;
        }
        break;
      case 'i':
        flags->i_flag = 1;
        break;
      case 'v':
        flags->v_flag = 1;
        break;
      case 'c':
        flags->c_flag = 1;
        break;
      case 'l':
        flags->l_flag = 1;
        break;
      case 'n':
        flags->n_flag = 1;
        break;
      case 'h':
        flags->h_flag = 1;
        break;
      case 's':
        flags->s_flag = 1;
        break;
      case 'f':
        flags->f_flag = 1;
        strncpy(flags->pattern_file, optarg, MAX_FILENAME_LENGTH - 1);
        flags->pattern_file[MAX_FILENAME_LENGTH - 1] = '\0';
        break;
      case 'o':
        flags->o_flag = 1;
        break;
      case '?':
        return -1;
      default:
        return -1;
    }
  }

  // If no -e flag was used, the first non-option argument is the pattern
  if (!flags->e_flag && !flags->f_flag && optind < argc) {
    strncpy(flags->patterns[flags->pattern_count], argv[optind],
            MAX_LINE_LENGTH - 1);
    flags->patterns[flags->pattern_count][MAX_LINE_LENGTH - 1] = '\0';
    flags->pattern_count++;
    optind++;
  }

  return optind;
}

int process_file(const char* filename, grep_flags* flags, int file_count) {
  FILE* file;
  char line[MAX_LINE_LENGTH];
  int line_number = 0;
  int match_count = 0;
  int found_match = 0;

  if (filename == NULL) {
    file = stdin;
  } else {
    file = fopen(filename, "r");
    if (file == NULL) {
      if (!flags->s_flag) {
        perror(filename);
      }
      return 1;
    }
  }

  while (fgets(line, sizeof(line), file) != NULL) {
    line_number++;

    // Remove newline if present
    size_t len = strlen(line);
    if (len > 0 && line[len - 1] == '\n') {
      line[len - 1] = '\0';
    }

    int match = match_line(line, flags);

    if (match) {
      match_count++;
      found_match = 1;

      if (flags->l_flag) {
        if (filename != NULL) {
          printf("%s\n", filename);
        }
        break;
      }

      if (!flags->c_flag) {
        if (flags->o_flag) {
          print_matches_only(line, filename, line_number, flags, file_count);
        } else {
          print_line(line, filename, line_number, flags, file_count);
        }
      }
    }
  }

  if (flags->c_flag) {
    print_count(filename, match_count, flags, file_count);
  }

  if (filename != NULL) {
    fclose(file);
  }

  return found_match ? 0 : 1;
}

int process_pattern_file(const char* filename, grep_flags* flags) {
  FILE* file = fopen(filename, "r");
  if (file == NULL) {
    if (!flags->s_flag) {
      perror(filename);
    }
    return 1;
  }

  char line[MAX_LINE_LENGTH];
  while (fgets(line, sizeof(line), file) != NULL &&
         flags->pattern_count < MAX_PATTERNS) {
    // Remove newline if present
    size_t len = strlen(line);
    if (len > 0 && line[len - 1] == '\n') {
      line[len - 1] = '\0';
    }

    strncpy(flags->patterns[flags->pattern_count], line, MAX_LINE_LENGTH - 1);
    flags->patterns[flags->pattern_count][MAX_LINE_LENGTH - 1] = '\0';
    flags->pattern_count++;
  }

  fclose(file);
  return 0;
}

int match_line(const char* line, grep_flags* flags) {
  for (int i = 0; i < flags->pattern_count; i++) {
    regex_t regex;
    if (compile_regex(&regex, flags->patterns[i], flags->i_flag) != 0) {
      continue;
    }

    int match = regexec(&regex, line, 0, NULL, 0) == 0;
    regfree(&regex);

    if (match) {
      return flags->v_flag ? 0 : 1;
    }
  }

  return flags->v_flag ? 1 : 0;
}

void print_line(const char* line, const char* filename, int line_number,
                grep_flags* flags, int file_count) {
  if (file_count > 1 && !flags->h_flag && filename != NULL) {
    printf("%s:", filename);
  }

  if (flags->n_flag) {
    printf("%d:", line_number);
  }

  printf("%s\n", line);
}

void print_count(const char* filename, int count, grep_flags* flags,
                 int file_count) {
  if (file_count > 1 && !flags->h_flag && filename != NULL) {
    printf("%s:", filename);
  }
  printf("%d\n", count);
}

void print_filename(const char* filename) { printf("%s\n", filename); }

int compile_regex(regex_t* regex, const char* pattern, int ignore_case) {
  int flags = REG_EXTENDED;
  if (ignore_case) {
    flags |= REG_ICASE;
  }
  return regcomp(regex, pattern, flags);
}

void print_matches_only(const char* line, const char* filename, int line_number,
                        grep_flags* flags, int file_count) {
  for (int i = 0; i < flags->pattern_count; i++) {
    regex_t regex;
    if (compile_regex(&regex, flags->patterns[i], flags->i_flag) != 0) {
      continue;
    }

    regmatch_t match;
    const char* search_line = line;

    while (regexec(&regex, search_line, 1, &match, 0) == 0) {
      int should_print = !flags->v_flag;

      if (should_print) {
        if (file_count > 1 && !flags->h_flag && filename != NULL) {
          printf("%s:", filename);
        }

        if (flags->n_flag) {
          printf("%d:", line_number);
        }

        // Print the matched substring
        for (int j = match.rm_so; j < match.rm_eo; j++) {
          putchar(search_line[j]);
        }
        printf("\n");
      }

      // Move to the next possible match
      search_line += match.rm_eo;
      if (match.rm_so == match.rm_eo) {
        search_line++;
      }
    }

    regfree(&regex);
  }
}
