#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  int year, month, day;
  int hour, minute, second;
  int status, code;
} Record;

// Функция для преобразования даты в числовое значение для сравнения
long date_to_value(int year, int month, int day) {
  return year * 10000L + month * 100L + day;
}

int main(int argc, char *argv[]) {
  if (argc != 3) {
    printf("n/a");
    return 1;
  }

  char *file_path = argv[1];
  char *date_range = argv[2];

  // Парсинг временного промежутка
  int start_day, start_month, start_year;
  int end_day, end_month, end_year;

  if (sscanf(date_range, "%d.%d.%d %d.%d.%d", &start_day, &start_month,
             &start_year, &end_day, &end_month, &end_year) != 6) {
    printf("n/a");
    return 1;
  }

  // Преобразование дат в числовые значения
  long start_date = date_to_value(start_year, start_month, start_day);
  long end_date = date_to_value(end_year, end_month, end_day);

  FILE *input_file = fopen(file_path, "rb");
  if (!input_file) {
    printf("n/a");
    return 1;
  }

  // Проверяем размер файла
  fseek(input_file, 0, SEEK_END);
  long file_size = ftell(input_file);
  if (file_size == 0 || file_size % sizeof(Record) != 0) {
    printf("n/a");
    fclose(input_file);
    return 1;
  }
  fseek(input_file, 0, SEEK_SET);

  // Создаем временный файл
  char temp_path[1024];
  snprintf(temp_path, sizeof(temp_path), "%s.temp", file_path);
  FILE *temp_file = fopen(temp_path, "wb");
  if (!temp_file) {
    printf("n/a");
    fclose(input_file);
    return 1;
  }

  Record record;
  int records_kept = 0;
  int records_processed = 0;

  // Читаем записи и фильтруем их
  while (fread(&record, sizeof(Record), 1, input_file) == 1) {
    records_processed++;
    long record_date = date_to_value(record.year, record.month, record.day);

    // Если запись не входит в промежуток, сохраняем ее
    if (record_date < start_date || record_date > end_date) {
      if (fwrite(&record, sizeof(Record), 1, temp_file) != 1) {
        printf("n/a");
        fclose(input_file);
        fclose(temp_file);
        remove(temp_path);
        return 1;
      }
      records_kept++;
    }
  }

  fclose(input_file);
  fclose(temp_file);

  // Проверяем, были ли обработаны записи
  if (records_processed == 0) {
    remove(temp_path);
    printf("n/a");
    return 1;
  }

  // Если не осталось записей, удаляем временный файл и выводим n/a
  if (records_kept == 0) {
    remove(temp_path);
    printf("n/a");
    return 1;
  }

  // Заменяем исходный файл временным
  if (remove(file_path) != 0 || rename(temp_path, file_path) != 0) {
    printf("n/a");
    remove(temp_path);
    return 1;
  }

  // Выводим содержимое обновленного файла
  FILE *updated_file = fopen(file_path, "rb");
  if (!updated_file) {
    printf("n/a");
    return 1;
  }

  while (fread(&record, sizeof(Record), 1, updated_file) == 1) {
    printf("%d %d %d %d %d %d %d %d\n", record.year, record.month, record.day,
           record.hour, record.minute, record.second, record.status,
           record.code);
  }

  fclose(updated_file);
  return 0;
}