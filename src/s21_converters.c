#include "s21_decimal.h"

// 0 — OK;
// 1 — ошибка конвертации.

// int main() {

//     //             из дец в инт
//     // s21_decimal a;
//     // s21_set_decimal(&a, 3400, 0, 0, 2, 0);
//     // int result = 0;
//     // int status = s21_from_decimal_to_int(a, &result);
//     // int expected = 34;

//     // printf("status = %d\n", status);
//     // printf("result = %d\nexpected = %d\n", result, expected);


//     //              из инта в дец
//     // s21_decimal result, expected;
//     // s21_set_null(&result);
//     // int number = -(INT_MAX - 7);
//     // int status = s21_from_int_to_decimal(number, &result);
//     // s21_set_decimal(&expected, INT_MAX - 7, 0, 0, 0, 1);

//     // printf("status = %d\n", status);
//     // printf("result:\n");
//     // s21_print_decimal(&result);
//     // printf("expected:\n");
//     // s21_print_decimal(&expected);


//                 //  из float в дец
//     s21_decimal result, expected;
//     s21_set_null(&result);
//     float number = 0.012345678;
//     int status = s21_from_float_to_decimal(number, &result);
//     s21_set_decimal(&expected, 123456789, 0, 0, 3, 0);

//     printf("status = %d\n", status);
//     printf("result:\n");
//     s21_print_decimal(&result);
//     printf("expected:\n");
//     s21_print_decimal(&expected);



//     //              из дец в флоат
//     // s21_decimal a;
//     // s21_set_decimal(&a, 123456789, 0, 0, 3, 0);
//     // float number = 0;
//     // int status = s21_from_decimal_to_float(a, &number);
//     // float expected = 123456.789;

//     // printf("status = %d\n", status);
//     // printf("number = %f\nexpected = %f\n", number, expected);


//     return 0;
// }

int s21_from_int_to_decimal(int src, s21_decimal *dst) {
  s21_set_null(dst);

  if (src < 0) {
    s21_set_sign(dst, 1);

    // INT_MIN == (uint32)INT_MIN и -INT_MIN == INT_MIN,
    // поэтому, при src == INT_MIN, можно не умножать на -1
    src = src == INT_MIN ? src : -src;
  }

  dst->bits[0] = src;
  return 0;
}

int s21_from_float_to_decimal(float src, s21_decimal *dst) {
  int status = 0;
  s21_set_null(dst);

  // Проверки src
  float abs_src = fabsf(src);
  if (abs_src > 0.0f && abs_src < 1e-28f) {
    status = 1;
  } else if (abs_src >= 7.9228162514264337593543950336e28f) {
    status = 1;
  } else if (isnan(src) || isinf(src)) {
    status = 1;
  } else if (src != 0.0f) {
    // Используем double для большей точности
    double buffer = fabs((double)src);
    int whole_length = (int)log10(buffer) + 1;
    int scale = 7 - whole_length;

    // Увеличиваем scale на количество 0, между точкой и первой не нулевой
    // цифрой, чтобы при `buffer *= pow(10, scale)` получить 7 цифр до точки
    int zeros_after_point = whole_length;
    while (buffer < pow(10, --zeros_after_point)) {
      scale++;
    }

    // Преобразуем buffer в формат 1234567.8.
    // Если целая часть (whole_length) больше 7, то делим,
    // а если меньше - умножаем
    buffer *= pow(10, scale);

    // Т.к. whole_length может быть больше 7, то scale может стать отрицательным
    // В таком случае scale должен быть равен 0
    scale = scale < 0 ? 0 : scale;

    uint32_t significant7 = s21_double_banker_round(buffer);

    // Убираем лишние нули после точки
    while (scale > 0 && significant7 % 10 == 0) {
      significant7 /= 10.0;
      scale--;
    }

    dst->bits[0] = significant7;

    // Дописываем нули после значищих цифр, если целая часть больше 7
    for (int i = 0; i < whole_length - 7; i++) {
      s21_mul_by10(dst);
    }

    int sign = src < 0.0f;
    dst->bits[3] = ((uint32_t)scale << 16) | ((uint32_t)sign << 31);
  }

  return status;
}

int s21_from_decimal_to_int(s21_decimal src, int *dst) {
  int status = 0;
  int scale = s21_get_scale(&src);

  // Преобразуем src в целое значение без округления
  for (int i = 0; i < scale; i++) {
    s21_decimal_div_by10(&src);
  }

  // При положительном src, whole будет ограничен INT_MAX
  // При отрицательном - |INT_MIN|
  uint32_t limit = s21_get_sign(&src) ? INT_MIN : INT_MAX;
  uint32_t whole = src.bits[0];
  if (whole > limit || src.bits[1] != 0 || src.bits[2] != 0) {
    status = 1;
  } else {
    *dst = s21_get_sign(&src) ? -whole : whole;
  }

  return status;
}

int s21_from_decimal_to_float(s21_decimal src, float *dst) {
  int status = 0;

  if (dst == NULL || s21_get_scale(&src) > 28) {
    status = 1;
  } else {
    *dst = 0;

    // Получаем значение мантиссы src и храним это значение в value
    // Средний и старший биты умножаются на 2^32 и 2^64,
    // т.к. они начинаются с 32 и 64 битов
    long double value = (long double)src.bits[0] +
                        (long double)src.bits[1] * powl(2, 32) +
                        (long double)src.bits[2] * powl(2, 64);

    // В данный момент value хранит значение без точки.
    // Поэтому делим value на 10^scale, что поставит точку в нужное месте
    value /= pow(10, s21_get_scale(&src));
    value *= s21_get_sign(&src) ? -1 : 1;

    *dst = value;
  }

  return status;
}
