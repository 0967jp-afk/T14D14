#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  int year, month, day;
  int hour, minute, second;
  int status, code;
} Record;

int main(int argc, char *argv[]) {
  if (argc != 3) {
    printf("n/a");
    return 1;
  }

  char *file_path = argv[1];
  char *search_date = argv[2];

  // Парсинг даты из формата "ДД.ММ.ГГГГ"
  int day, month, year;
  if (sscanf(search_date, "%d.%d.%d", &day, &month, &year) != 3) {
    printf("n/a");
    return 1;
  }

  FILE *file = fopen(file_path, "rb");
  if (!file) {
    printf("n/a");
    return 1;
  }

  // Проверяем размер файла
  fseek(file, 0, SEEK_END);
  long file_size = ftell(file);
  if (file_size == 0 || file_size % sizeof(Record) != 0) {
    printf("n/a");
    fclose(file);
    return 1;
  }

  fseek(file, 0, SEEK_SET);

  Record record;
  int found = 0;

  // Последовательно читаем записи до конца файла
  while (fread(&record, sizeof(Record), 1, file) == 1) {
    if (record.day == day && record.month == month && record.year == year) {
      printf("%d", record.code);
      found = 1;
      break;
    }
  }

  if (!found) {
    printf("n/a");
  }

  fclose(file);
  return 0;
}