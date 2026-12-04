#include <stdio.h>
#include <stdlib.h>

#define MIN_S 1
#define MAX_S 100
#define MIN_C 1
#define MAX_C 100
#define MIN_R 1
#define MAX_R 100
#define MAX_N 10000
#define MIN_N 0
#define MIN_STATUS 0
#define MAX_STATUS 1
#define MIN_ID 1
#define MAX_ID 10000
#define MIN_SLOT 1
#define MIN_ROOM 1

typedef struct {
    int id;
    int room;
    int slot;
} Record;

typedef struct Node
{
    Record data;
    struct Node *next;
} Node;

typedef struct {
    Node *tail;
    Node *head;
} List;

Node *create_node(Record rec);
int push_back(List *list, Record rec);
int **read_matrix(FILE *in, int *rows, int *cols);
int read_records(FILE *in, List *list, int *count, int rows, int cols);
void free_list(List *list);
void free_matrix(int **matrix, int rows);
void list_init(List *list);


int main(void) {
    FILE *in_mat = fopen("matrix.txt", "r");
    if (in_mat == NULL) {
        perror("matrix.txt");
        return 1;
    }

    FILE *in_rec = fopen("journal.txt", "r");
    if (in_rec == NULL) {
        perror("journal.txt");
        if (fclose(in_mat) != 0) {
            return 1;
        }
        return 1;
    }
    
    int rows, cols;
    int **matrix = read_matrix(in_mat, &rows, &cols);
    if (matrix == NULL) {
        if (fclose(in_mat) != 0) {
            return 1;
        }
        return 1;
    }
    
    List list;
    list_init(&list);

    int count = 0;
    if (read_records(in_rec, &list, &count, rows, cols) != 0) {
        free_list(&list);
        free_matrix(matrix, rows);
        if (fclose(in_mat) != 0) {
            return 1;
        }
        if (fclose(in_rec) != 0) {
            return 1;
        }
        return 1;
    }

    int *cnt_rec = malloc(rows * sizeof(int));
    if (cnt_rec == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        free_list(&list);
        free_matrix(matrix, rows);
        if (fclose(in_mat) != 0) {
            return 1;
        }
        if (fclose(in_rec) != 0) {
            return 1;
        }
        return 1;
    }
    for (int i = 0; i < rows; i++) {
        cnt_rec[i] = 0;
        for (Node *p = list.head; p != NULL; p = p->next) {
            if (p->data.room == i + 1) {
                cnt_rec[i]++;
            }
        }
    }

    int *cnt_mat = malloc(rows * sizeof(int));
    if (cnt_mat == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        free_list(&list);
        free_matrix(matrix, rows);
        free(cnt_rec);
        if (fclose(in_mat) != 0) {
            return 1;
        }
        if (fclose(in_rec) != 0) {
            return 1;
        }
        return 1;
    }
    for (int i = 0; i < rows; i++) {
        cnt_mat[i] = 0;
        for (int j = 0; j < cols; j++) {
            if (matrix[i][j] == 1) {
                cnt_mat[i]++;
            }
        }
    }

    FILE *out = fopen("output.txt", "w");
    if (out == NULL) {
        perror("output.txt");
        free_list(&list);
        free_matrix(matrix, rows);
        if (fclose(in_mat) != 0) {
            return 1;
        }
        if (fclose(in_rec) != 0) {
            return 1;
        }
        free(cnt_rec);
        free(cnt_mat);
        return 1;
    }   

    for (int i = 0; i < rows; i++) {
        fprintf(out, "%d %d %d\n", i + 1, cnt_rec[i], cnt_mat[i]);
    }   

    free_list(&list);
    free_matrix(matrix, rows);
    free(cnt_rec);
    free(cnt_mat);
    int error = 0;
    if (fclose(in_mat) != 0){
        perror("fclose matrix.txt");
        error = 1;
    }
    if (fclose(in_rec) != 0){ 
        perror("fclose journal.txt");
        error = 1;
    }
    if (fclose(out) != 0) {
        perror("fclose output.txt");
        error = 1;
    }
    return error;
}

int **read_matrix(FILE *in, int *rows, int *cols) {
    int r;
    if (fscanf(in, "%d", &r) != 1 || r < MIN_R || r > MAX_R) {
        fprintf(stderr, "Invalid number of rows\n");
        return NULL;
    }
    int c;
    if (fscanf(in, "%d", &c) != 1 || c < MIN_C || c > MAX_C) {
        fprintf(stderr, "Invalid number of columns\n");
        return NULL;
    }
    int **mat = malloc(r * sizeof(int *));
    if (!mat) {
        fprintf(stderr, "Memory allocation failed\n");
        return NULL;
    }
    for (int i = 0; i < r; i++) {
        mat[i] = malloc(c * sizeof(int));
        if (!mat[i]) {
            fprintf(stderr, "Memory allocation failed\n");
            for (int j = 0; j < i; j++) {
                free(mat[j]);
            }
            free(mat);
            return NULL;
        }
    }
    for (int i = 0; i < r; i++) {
        for (int j = 0; j < c; j++) {
            if (fscanf(in, "%d", &mat[i][j]) != 1 || mat[i][j] < MIN_STATUS || mat[i][j] > MAX_STATUS) {
                fprintf(stderr, "Invalid matrix element at (%d, %d)\n", i + 1, j + 1);
                for (int k = 0; k <= i; k++) {
                    free(mat[k]);
                }
                free(mat);
                return NULL;
            }
        }
    }
    *rows = r;
    *cols = c;
    return mat;
}

void list_init(List *list) {
    list->head = NULL;
    list->tail = NULL;
}

Node *create_node(Record rec) {
    Node *node = malloc(sizeof(*node));
    if (!node) {
        fprintf(stderr, "Memory allocation failed\n");
        return NULL;
    }
    node->data = rec;
    node->next = NULL;
    return node;
}


int push_back(List *list, Record rec)
{
    Node *node = create_node(rec);
    if (node == NULL)
    {
        return 1;
    }

    node->next = NULL;

    if (list->tail == NULL)
    {
        list->head = list->tail = node;
    }
    else
    {
        list->tail->next = node;
        list->tail = node;
    }
    return 0;
}

int read_records(FILE *in, List *list, int *count, int rows, int cols) {
    int n;
    if (fscanf(in, "%d", &n) != 1 || n < 0 || n > MAX_N) {
        fprintf(stderr, "Invalid number of records\n");
        return 1;
    }
    *count = n;

    for (int i = 0; i < n; i++) {
        Record rec;
        if (fscanf(in, "%d %d %d", &rec.id, &rec.room, &rec.slot) != 3 ||
            rec.id < MIN_ID || rec.id > MAX_ID ||
            rec.room < MIN_ROOM || rec.room > rows ||
            rec.slot < MIN_SLOT || rec.slot > cols) {
            fprintf(stderr, "Invalid record data at line %d\n", i + 2);
            return 1;
        }
        Node *p = list->head;
        while (p != NULL) {
            if (p->data.id == rec.id) {
                fprintf(stderr, "Duplicate ID %d at line %d\n", rec.id, i + 2);
                return 1;
            }
            p = p->next;
        }
        if (push_back(list, rec) != 0) {
            fprintf(stderr, "Memory allocation error\n");
            return 1;
        }
    }
    return 0;
}

void free_list(List *list)
{
    while (list->head != NULL)
    {
        Node *next = list->head->next;
        free(list->head);
        list->head = next;
    }
    list->head = NULL;
    list->tail = NULL;
}

void free_matrix(int **matrix, int rows) {
    for (int i = 0; i < rows; i++) {
        free(matrix[i]);
    }
    free(matrix);
}
