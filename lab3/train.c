#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define MIN_STUDENT_ID 0
#define MIN_STUDENT_COURSE 1
#define MAX_STUDENT_COURSE 6
#define MIN_STUDENT_SCORE 0.0
#define MAX_STUDENT_SCORE 5.0
#define MIN_NUM_OF_ROWS 0
#define MAX_NUM_OF_ROWS 1000

typedef struct Student {
  int id;
  int course;
  double score;
} Student;

typedef struct Node {
  Student data;
  struct Node *next;
} Node;

// Work with list
Node *create_node(Student student);
Node *find_node_by_id(Node *head, int id);
bool append_node(Node **head, Student student);
void free_list(Node **head);

// Train funcs
bool remove_node(Node **head, int id);
void remove_below_average(Node **head, double average);
int count_students_by_course(Node *head, int course);

// Input and validation
bool validate_data(Node *head, Student student);
bool read_list(Node **head, FILE *input, int n);

// Processing
double get_average_score(Node *head);
void partition_list(Node **head, double average);

// Output and resources
bool write_list(FILE *output, Node *head);
bool close_file(FILE **file, const char *filename);
void cleanup(Node **head, FILE **input, FILE **output);
void print_list(Node *head);

int main(void) {
  FILE *input = NULL;
  FILE *output = NULL;
  Node *head = NULL;

  // Open input file
  input = fopen("input.txt", "r");
  if (input == NULL) {
    fprintf(stderr, "Cannot open input.txt\n");
    cleanup(&head, &input, &output);
    return EXIT_FAILURE;
  }

  // Read num of rows
  int n;
  if (fscanf(input, "%d", &n) != 1 || n < MIN_NUM_OF_ROWS ||
      n > MAX_NUM_OF_ROWS) {
    fprintf(stderr, "Invalid record count\n");
    cleanup(&head, &input, &output);
    return EXIT_FAILURE;
  }

  // Read list
  if (!read_list(&head, input, n)) {
    cleanup(&head, &input, &output);
    return EXIT_FAILURE;
  }

  // Close input file
  if (!close_file(&input, "input.txt")) {
    cleanup(&head, &input, &output);
    return EXIT_FAILURE;
  }

  // Calculate average score
  double average = get_average_score(head);

  // Debug print list before rearrange
  print_list(head);

  // Rearrange nodes
  partition_list(&head, average);

  // Debug print list after rearrange
  print_list(head);

  printf("Count students by course:\n");
  for (int i = MIN_STUDENT_COURSE; i <= MAX_STUDENT_COURSE; i++) {
    int student_num = count_students_by_course(head, i);
    printf("Course %d: %d students\n", i, student_num);
  }

  // Open output file
  output = fopen("output.txt", "w");
  if (output == NULL) {
    fprintf(stderr, "Cannot open output.txt\n");
    cleanup(&head, &input, &output);
    return EXIT_FAILURE;
  }

  // Write result
  if (!write_list(output, head)) {
    fprintf(stderr, "Error writing output.txt\n");
    cleanup(&head, &input, &output);
    return EXIT_FAILURE;
  }

  if (!close_file(&output, "output.txt")) {
    cleanup(&head, &input, &output);
    return EXIT_FAILURE;
  }

  cleanup(&head, &input, &output);
  return EXIT_SUCCESS;
}

Node *create_node(Student student) {
  Node *new_node = malloc(sizeof *new_node);
  if (new_node == NULL) {
    return NULL;
  }

  new_node->data = student;
  new_node->next = NULL;

  return new_node;
}

Node *find_node_by_id(Node *head, int id) {
  Node *current = head;

  while (current != NULL && current->data.id != id) {
    current = current->next;
  }

  return current;
}

bool append_node(Node **head, Student student) {
  Node *new_node = create_node(student);
  if (new_node == NULL) {
    return false;
  }

  if (*head == NULL) {
    *head = new_node;
  } else {
    Node *current = *head;

    while (current->next != NULL) {
      current = current->next;
    }

    current->next = new_node;
  }

  return true;
}

void free_list(Node **head) {
  Node *current = *head;

  while (current != NULL) {
    Node *next = current->next;
    free(current);
    current = next;
  }

  *head = NULL;
}

bool remove_node(Node **head, int id) {
  if (head == NULL || *head == NULL) {
    return false;
  }

  Node *current = *head;
  Node *previous = NULL;

  while (current != NULL && current->data.id != id) {
    previous = current;
    current = current->next;
  }

  if (current == NULL) {
    return false;
  }

  if (current == *head) {
    *head = current->next;
  } else {
    previous->next = current->next;
  }

  free(current);
  return true;
}

void remove_below_average(Node **head, double average) {
  Node *current = *head;
  Node *previous = NULL;

  while (current != NULL) {
    Node *next = current->next;

    if (current->data.score < average) {
      if (current == *head) {
        *head = next;
      } else {
        previous->next = next;
      }

      free(current);

      current = next;
      continue;
    }

    previous = current;
    current = next;
  }
}

int count_students_by_course(Node *head, int course) {
  int num_of_students = 0;

  Node *current = head;
  while (current != NULL) {
    if (current->data.course == course) {
      num_of_students++;
    }

    current = current->next;
  }

  return num_of_students;
}

bool validate_data(Node *head, Student student) {
  return student.id > MIN_STUDENT_ID && student.course >= MIN_STUDENT_COURSE &&
         student.course <= MAX_STUDENT_COURSE &&
         student.score >= MIN_STUDENT_SCORE &&
         student.score <= MAX_STUDENT_SCORE &&
         find_node_by_id(head, student.id) == NULL;
}

bool read_list(Node **head, FILE *input, int n) {
  for (int i = 0; i < n; i++) {
    Student student;

    if (fscanf(input, "%d %d %lf", &student.id, &student.course,
               &student.score) != 3) {
      fprintf(stderr, "Invalid input at record %d\n", i + 1);
      return false;
    }

    if (!validate_data(*head, student)) {
      fprintf(stderr, "Invalid student data at record %d\n", i + 1);
      return false;
    }

    if (!append_node(head, student)) {
      fprintf(stderr, "Memory allocation error\n");
      return false;
    }
  }

  return true;
}

double get_average_score(Node *head) {
  double sum = 0.0;
  int count = 0;

  Node *current = head;

  while (current != NULL) {
    sum += current->data.score;
    count++;
    current = current->next;
  }

  if (count == 0) {
    return 0.0;
  }

  return sum / count;
}

void partition_list(Node **head, double average) {
  if (head == NULL || *head == NULL) {
    return;
  }

  Node *first_head = NULL;
  Node *first_tail = NULL;

  Node *second_head = NULL;
  Node *second_tail = NULL;

  Node *current = *head;
  while (current != NULL) {
    Node *next = current->next;
    current->next = NULL;

    if (current->data.score >= average) {
      if (first_head == NULL) {
        first_head = current;
        first_tail = current;
      } else {
        first_tail->next = current;
        first_tail = current;
      }
    } else {
      if (second_head == NULL) {
        second_head = current;
        second_tail = current;
      } else {
        second_tail->next = current;
        second_tail = current;
      }
    }

    current = next;
  }

  if (first_head == NULL) {
    *head = second_head;
  } else {
    first_tail->next = second_head;
    *head = first_head;
  }
}

bool write_list(FILE *output, Node *head) {
  Node *current = head;

  while (current != NULL) {
    if (fprintf(output, "%d %d %.2f\n", current->data.id, current->data.course,
                current->data.score) < 0) {
      return false;
    }

    current = current->next;
  }

  return true;
}

bool close_file(FILE **file, const char *filename) {
  if (file == NULL || *file == NULL) {
    return true;
  }

  FILE *stream = *file;
  *file = NULL;

  if (fclose(stream) == EOF) {
    fprintf(stderr, "Error closing %s\n", filename);
    return false;
  }

  return true;
}

void cleanup(Node **head, FILE **input, FILE **output) {
  free_list(head);

  if (*input != NULL) {
    close_file(input, "input.txt");
  }

  if (*output != NULL) {
    close_file(output, "output.txt");
  }
}

void print_list(Node *head) {
  Node *current = head;

  while (current != NULL) {
    printf("[%d: %d - %.2lf]", current->data.id, current->data.course,
           current->data.score);
    printf(" -> ");

    if (current->next == NULL) {
      printf("NULL");
    }

    current = current->next;
  }

  printf("\n");
}
