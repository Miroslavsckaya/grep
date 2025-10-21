#include <stdio.h>

#define BUFFER_SIZE 4096

struct config {
  int e_flag;
  int i_flag;
  int v_flag;
  int c_flag;
  int l_flag;
  int n_flag;
  int h_flag;
  int s_flag;
  int f_flag;
  int o_flag;
  struct node* patterns;
  struct node* pattern_files;
  struct node* files;
};

struct node {
  char* data;
  struct node* next;
};

void initialize_config(struct config* config);
int arg_handler(int argc, char** argv, struct config* config);
int shortflags_handler(struct config* config, char* options);
int fill_flags(struct config* config, char option);
void add_file(struct config* config, char* filename);
void search(struct config config);
int has_newline(char* line);
void search_in_file(FILE* file, struct config config, char* filename,
                    int print_filename_flag);
int search_in_line(char* line, struct config config, int line_number,
                   int print_filename_flag, char* filename);
int search_pattern(char* line, struct config config, char* str_pattern,
                   int line_number, char* filename, int print_filename_flag);
void sanitize_string(char* string);
int add_data(struct node** list, char* data);
struct node* create_list(char* data);
int add_node(struct node* list, char* data);
int listlen(struct node* list);
int add_patterns_from_file(FILE* file, struct node** patterns);
int add_patterns_from_files(struct config* config);
void free_list(struct node* list);
void move_to_files(struct config* config);
void output_arg_errors(int code);
void output_pattern_files_error(int code);
void print_config(struct config);
void print_list(struct node* patterns);