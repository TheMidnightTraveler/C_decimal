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

int s21_from_float_to_decimal(float src, s21_decimal *dst) {
  int status = 0;
  s21_set_null(dst);

  float abs_src = fabsf(src);
  if (abs_src > 0.0f && abs_src < 1e-28f) {
    status = 1;
  } else if (abs_src >= 7.9228162514264337593543950336e28f) {
    status = 1;
  } else if (isnan(src) || isinf(src)) {
    status = 1;
  } else if (src != 0.0f) {
    double buffer = fabs((double)src);
    int whole_length = (int)log10(buffer) + 1;
    int scale = 7 - whole_length;
    scale = scale > 28 ? 28 : scale;

    int zeros_after_point = whole_length;
    while (buffer < pow(10, --zeros_after_point) && scale < 28) {
      scale++;
    }

    buffer *= pow(10, scale);

    scale = scale < 0 ? 0 : scale;

    uint32_t significant7 = s21_double_banker_round(buffer);

    while (scale > 0 && significant7 % 10 == 0) {
      significant7 /= 10.0;
      scale--;
    }

    dst->bits[0] = significant7;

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

  for (int i = 0; i < scale; i++) {
    s21_decimal_div_by10(&src);
  }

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

    long double value = (long double)src.bits[0] +
                        (long double)src.bits[1] * powl(2, 32) +
                        (long double)src.bits[2] * powl(2, 64);

    value /= pow(10, s21_get_scale(&src));
    value *= s21_get_sign(&src) ? -1 : 1;

    *dst = value;
  }

  return status;
}