#include "grep_lib.h"

int main(int argc, char* argv[]) {
  struct config config;
  int res = 0;
  int code = 0;

  if (argc < 3) {
    fprintf(stderr, "Usage: s21_grep.c [OPTIONS] PATTERN FILE\n");
    code = 2;
    return code;
  }

  initialize_config(&config);

  res = arg_handler(argc, argv, &config);

  if (res) {
    output_arg_errors(res);
    code = 1;
  }

  if (config.pattern_files) {
    res = add_patterns_from_files(&config);
    if (res) {
      output_pattern_files_error(res);
      code = 1;
    }
  }

  if (!code) search(config);

  free_list(config.patterns);
  free_list(config.files);
  free_list(config.pattern_files);

  return code;
}
