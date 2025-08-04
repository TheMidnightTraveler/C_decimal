#include <limits.h>

#include "s21_decimal.h"

int s21_from_int_to_decimal(int src, s21_decimal *dst) {
  s21_set_null(dst);

  if (src < 0) {
    s21_set_sign(dst, 1);
    src = src == INT_MIN ? src : -src;
  }

  dst->bits[0] = src;
  return 0;
}