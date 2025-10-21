#include <stdio.h>
#include <stdlib.h>

typedef struct {
  int year, month, day;
  int hour, minute, second;
  int status, code;
} Record;

int read_record(FILE *file, long index, Record *record) {
  if (fseek(file, index * sizeof(Record), SEEK_SET) != 0) {
    return -1;
  }
  if (fread(record, sizeof(Record), 1, file) != 1) {
    return -1;
  }
  return 0;
}

int write_record(FILE *file, long index, Record *record) {
  if (fseek(file, index * sizeof(Record), SEEK_SET) != 0) {
    return -1;
  }
  if (fwrite(record, sizeof(Record), 1, file) != 1) {
    return -1;
  }
  return 0;
}

int compare_records(Record *a, Record *b) {
  if (a->year != b->year)
    return a->year - b->year;
  if (a->month != b->month)
    return a->month - b->month;
  if (a->day != b->day)
    return a->day - b->day;
  if (a->hour != b->hour)
    return a->hour - b->hour;
  if (a->minute != b->minute)
    return a->minute - b->minute;
  return a->second - b->second;
}

int swap_records(FILE *file, long i, long j) {
  Record a, b;
  if (read_record(file, i, &a) != 0 || read_record(file, j, &b) != 0) {
    return -1;
  }
  if (write_record(file, i, &b) != 0 || write_record(file, j, &a) != 0) {
    return -1;
  }
  return 0;
}

int selection_sort(FILE *file, long n) {
  for (long i = 0; i < n - 1; i++) {
    long min_index = i;
    Record min_record;
    if (read_record(file, i, &min_record) != 0) {
      return -1;
    }
    for (long j = i + 1; j < n; j++) {
      Record current;
      if (read_record(file, j, &current) != 0) {
        return -1;
      }
      if (compare_records(&current, &min_record) < 0) {
        min_index = j;
        min_record = current;
      }
    }
    if (min_index != i && swap_records(file, i, min_index) != 0) {
      return -1;
    }
  }
  return 0;
}

void print_record(Record *r) {
  printf("%d %d %d %d %d %d %d %d\n", r->year, r->month, r->day, r->hour,
         r->minute, r->second, r->status, r->code);
}

int print_file_content(FILE *file) {
  fseek(file, 0, SEEK_END);
  long size = ftell(file);
  if (size == 0 || size % sizeof(Record) != 0) {
    return -1;
  }
  long n = size / sizeof(Record);
  fseek(file, 0, SEEK_SET);
  Record r;
  for (long i = 0; i < n; i++) {
    if (read_record(file, i, &r) != 0) {
      return -1;
    }
    print_record(&r);
  }
  return 0;
}

int main(int argc, char *argv[]) {
  if (argc != 2) {
    printf("n/a");
    return 1;
  }

  char *file_path = argv[1];
  int choice;

  while (1) {
    if (scanf("%d", &choice) != 1 || choice < 0 || choice > 2) {
      printf("n/a");
      break;
    }

    if (choice == 0) {
      FILE *file = fopen(file_path, "rb");
      if (!file || print_file_content(file) != 0) {
        printf("n/a");
      }
      if (file)
        fclose(file);
    } else if (choice == 1) {
      FILE *file = fopen(file_path, "rb+");
      if (!file) {
        printf("n/a");
        continue;
      }
      fseek(file, 0, SEEK_END);
      long size = ftell(file);
      if (size == 0 || size % sizeof(Record) != 0) {
        printf("n/a");
        fclose(file);
        continue;
      }
      long n = size / sizeof(Record);
      if (selection_sort(file, n) != 0 || print_file_content(file) != 0) {
        printf("n/a");
      }
      fclose(file);
    } else if (choice == 2) {
      Record new_record;
      if (scanf("%d %d %d %d %d %d %d %d", &new_record.year, &new_record.month,
                &new_record.day, &new_record.hour, &new_record.minute,
                &new_record.second, &new_record.status,
                &new_record.code) != 8) {
        printf("n/a");
        continue;
      }
      FILE *file = fopen(file_path, "rb+");
      if (!file) {
        file = fopen(file_path, "wb+");
      }
      if (!file) {
        printf("n/a");
        continue;
      }
      fseek(file, 0, SEEK_END);
      long size = ftell(file);
      if (size % sizeof(Record) != 0) {
        printf("n/a");
        fclose(file);
        continue;
      }
      long n = size / sizeof(Record);
      if (write_record(file, n, &new_record) != 0) {
        printf("n/a");
        fclose(file);
        continue;
      }
      src n++;
      if (selection_sort(file, n) != 0 || print_file_content(file) != 0) {
        printf("n/a");
      }
      fclose(file);
    }
  }

  return 0;
}