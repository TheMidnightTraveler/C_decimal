#include <limits.h>
#include <math.h>

#include "s21_decimal.h"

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