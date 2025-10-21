#include "grep_lib.h"

#include <regex.h>
#include <stdlib.h>
#include <string.h>

void initialize_config(struct config* config) {
  config->e_flag = 0;
  config->i_flag = 0;
  config->v_flag = 0;
  config->c_flag = 0;
  config->l_flag = 0;
  config->n_flag = 0;
  config->h_flag = 0;
  config->s_flag = 0;
  config->f_flag = 0;
  config->o_flag = 0;
  config->patterns = NULL;
  config->pattern_files = NULL;
  config->files = NULL;
}

int arg_handler(int argc, char** argv, struct config* config) {
  int code = 0;
  int commandlinepattern = 1;

  for (int i = 1; i < argc; i++) {
    if (config->e_flag) {
      if (add_data(&config->patterns, argv[i])) code = 1;
      config->e_flag = 0;
      commandlinepattern = 0;
    } else if (config->f_flag) {
      if (add_data(&config->pattern_files, argv[i])) code = 3;
      config->f_flag = 0;
      commandlinepattern = 0;
    } else if (argv[i][0] == '-') {
      if (shortflags_handler(config, argv[i])) code = 2;
    } else if (commandlinepattern) {
      if (add_data(&config->patterns, argv[i])) code = 1;
      commandlinepattern = 0;
    } else {
      if (add_data(&config->files, argv[i])) code = 4;
    }
  }

  return code;
}

int shortflags_handler(struct config* config, char* options) {
  int res = 0;
  if (!options || !config)
    res = 1;
  else {
    int len = strlen(options);
    if (len < 2) res = 1;
    for (int i = 1; i < len; i++) {
      if (!res) res = fill_flags(config, options[i]);
    }
  }

  return res;
}

int fill_flags(struct config* config, char option) {
  int res = 0;

  switch (option) {
    case 'e':
      config->e_flag = 1;
      break;
    case 'i':
      config->i_flag = 1;
      break;
    case 'v':
      config->v_flag = 1;
      break;
    case 'c':
      config->c_flag = 1;
      break;
    case 'l':
      config->l_flag = 1;
      break;
    case 'n':
      config->n_flag = 1;
      break;
    case 'h':
      config->h_flag = 1;
      break;
    case 's':
      config->s_flag = 1;
      break;
    case 'f':
      config->f_flag = 1;
      break;
    case 'o':
      config->o_flag = 1;
      break;
    default:
      res = 1;
      break;
  }

  return res;
}

void search(struct config config) {
  FILE* file = NULL;
  struct node* cur = config.files;
  int print_filename_flag = listlen(config.files) > 1 && !config.h_flag;

  while (cur) {
    file = fopen(cur->data, "r");
    if (!file) {
      if (!config.s_flag) fprintf(stderr, "File %s doesn't exist\n", cur->data);
    } else {
      search_in_file(file, config, cur->data, print_filename_flag);
      fclose(file);
    }
    cur = cur->next;
  }
}

void search_in_file(FILE* file, struct config config, char* filename,
                    int print_filename_flag) {
  char buffer[BUFFER_SIZE] = {0};
  int line_count = 0;
  int matches = 0;

  while (fgets(buffer, BUFFER_SIZE, file)) {
    line_count++;
    matches += search_in_line(buffer, config, line_count, print_filename_flag,
                              filename);
  }

  if (config.l_flag && matches)
    printf("%s\n", filename);
  else if (config.c_flag) {
    if (print_filename_flag) printf("%s:", filename);
    printf("%d\n", matches);
  }
}

int has_newline(char* line) {
  int res = 0;
  for (int i = 0; i < BUFFER_SIZE && line[i] != 0; i++) {
    if (line[i] == '\n') res = 1;
  }

  return res;
}

int search_in_line(char* line, struct config config, int line_number,
                   int print_filename_flag, char* filename) {
  struct node* cur = config.patterns;
  int res = 0;

  while (cur) {
    if (search_pattern(line, config, cur->data, line_number, filename,
                       print_filename_flag))
      res = 1;

    cur = cur->next;
  }

  if (!config.c_flag && !config.l_flag && !config.o_flag) {
    if ((config.v_flag && !res) || (!config.v_flag && res)) {
      if (print_filename_flag) printf("%s:", filename);
      if (config.n_flag) printf("%d:", line_number);

      printf("%s", line);
      if (!has_newline(line)) printf("\n");
    }
  }

  return res;
}

int search_pattern(char* line, struct config config, char* str_pattern,
                   int line_number, char* filename, int print_filename_flag) {
  regex_t pattern;
  regmatch_t match;
  int res = 0;

  sanitize_string(str_pattern);
  if (!strlen(str_pattern)) res = 1;

  if (config.i_flag)
    regcomp(&pattern, str_pattern, REG_ICASE);
  else
    regcomp(&pattern, str_pattern, REG_NEWLINE);

  if (!res) {
    while (!regexec(&pattern, line, 1, &match, 0)) {
      res = 1;
      if (config.o_flag) {
        if (print_filename_flag) printf("%s:", filename);
        if (config.n_flag) printf("%d:", line_number);

        printf("%.*s\n", (int)(match.rm_eo - match.rm_so), line + match.rm_so);
      }

      line += match.rm_eo;
    }
  }

  regfree(&pattern);
  return res;
}

void sanitize_string(char* string) {
  char* new_line = strchr(string, '\n');

  if (new_line) *new_line = 0;
}

struct node* create_list(char* data) {
  struct node* list = NULL;
  list = malloc(sizeof(struct node));

  if (list) {
    list->data = malloc(strlen(data) + 1);
    list->next = NULL;

    if (!list->data) {
      free(list);
      list = NULL;
    } else {
      strcpy(list->data, data);
    }
  }

  return list;
}

int add_node(struct node* list, char* data) {
  int res = 0;
  struct node* new = NULL;

  if (!list) res = 1;

  new = malloc(sizeof(struct node));
  if (new) {
    new->data = malloc(strlen(data) + 1);
    new->next = NULL;
    if (!new->data) {
      res = 1;
      free(new);
    } else {
      strcpy(new->data, data);
      while (list->next) {
        list = list->next;
      }
      list->next = new;
    }
  } else {
    res = 1;
  }

  return res;
}

void free_list(struct node* list) {
  struct node* cur = list;

  while (cur) {
    cur = list->next;
    free(list->data);

    free(list);
    list = cur;
  }
}

int add_data(struct node** list, char* data) {
  int code = 0;
  if (!list) code = 1;

  if (!(*list)) {
    *list = create_list(data);
    if (!(*list)) code = 1;
  } else {
    if (add_node(*list, data)) code = 1;
  }

  return code;
}

void output_arg_errors(int code) {
  switch (code) {
    case 1:
      fprintf(stderr, "Memory error: pattern can't be added\n");
      break;
    case 2:
      fprintf(stderr, "Wrong options\n");
      break;
    case 3:
      fprintf(stderr, "Memory error: pattern file can't be added\n");
      break;
    case 4:
      fprintf(stderr, "Memory error: file can't be added\n");
      break;
  }
}

int add_patterns_from_file(FILE* file, struct node** patterns) {
  int code = 0;
  char buffer[BUFFER_SIZE] = {0};

  while (!code && fgets(buffer, BUFFER_SIZE, file)) {
    code = add_data(patterns, buffer);
  }

  return code;
}

void print_list(struct node* list) {
  while (list) {
    printf("%s ", list->data);
    list = list->next;
  }
  printf("\n");
}

void print_config(struct config config) {
  printf("flag e is %d\n", config.e_flag);
  printf("flag i is %d\n", config.e_flag);
  printf("flag v is %d\n", config.e_flag);
  printf("flag c is %d\n", config.e_flag);
  printf("flag l is %d\n", config.e_flag);
  printf("flag n is %d\n", config.e_flag);
  printf("flag h is %d\n", config.e_flag);
  printf("flag s is %d\n", config.e_flag);
  printf("flag f is %d\n", config.e_flag);
  printf("flag o is %d\n", config.e_flag);
  printf("patterns are: ");
  print_list(config.patterns);
  printf("patterns files are: ");
  print_list(config.pattern_files);
  printf("files: ");
  print_list(config.files);
}

int listlen(struct node* list) {
  int count = 0;

  while (list) {
    count++;
    list = list->next;
  }

  return count;
}

int add_patterns_from_files(struct config* config) {
  FILE* file = NULL;
  int code = 0;
  struct node* cur = config->pattern_files;

  while (cur) {
    file = fopen(cur->data, "r");

    if (!file) {
      code = 1;
    } else {
      if (add_patterns_from_file(file, &config->patterns)) code = 2;
      fclose(file);
    }

    cur = cur->next;
  }

  return code;
}

void output_pattern_files_error(int code) {
  switch (code) {
    case 1:
      fprintf(stderr, "Something wrong with pattern file\n");
      break;
    case 2:
      fprintf(stderr, "Memory error: patterns from file can't be added\n");
      break;
  }
}