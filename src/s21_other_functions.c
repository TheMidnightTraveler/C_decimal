#include "s21_decimal.h"

int s21_floor(s21_decimal value, s21_decimal *result) {
  int output = 0;
  s21_set_null(result);

  if (!s21_correct_decimal(&value)) {
    output = 1;
  } else {
    int scale = s21_get_scale(&value);
    int sign = s21_get_sign(&value);
    s21_set_decimal(result, value.bits[0], value.bits[1], value.bits[2], scale,
                    s21_get_sign(&value));
    int flag_number_not_zerro = 0;
    for (int i = 0; i < scale - 1; i++) {
      if (s21_decimal_get_last_number(result) != 0) {
        flag_number_not_zerro = 1;
      };
      s21_decimal_div_by10(result);
    }

    if (!sign) {
      s21_decimal_div_by10(result);
    } else {
      s21_decimal_div_by10(result);
      result->bits[0] = result->bits[0] + flag_number_not_zerro;
    }
    s21_set_scale(result, 0);
  }
  return output;
}

int s21_truncate(s21_decimal value, s21_decimal *result) {
  int output = 0;
  s21_set_null(result);

  if (!s21_correct_decimal(&value)) {
    output = 1;
  } else {
    int scale = s21_get_scale(&value);
    s21_set_decimal(result, value.bits[0], value.bits[1], value.bits[2], scale,
                    s21_get_sign(&value));
    for (int i = 0; i < scale; i++) {
      s21_decimal_div_by10(result);
    }
    s21_set_scale(result, 0);
  }
  return output;
}

int s21_negate(s21_decimal value, s21_decimal *result) {
  int output = 0;
  s21_set_null(result);

  if (!s21_correct_decimal(&value)) {
    output = 1;
  } else {
    int sign = s21_get_sign(&value);
    int scale = s21_get_scale(&value);
    s21_set_decimal(result, value.bits[0], value.bits[1], value.bits[2], scale,
                    !sign);
  }

  return output;
}

int s21_round(s21_decimal value, s21_decimal *result) {
  int output = 0;
  s21_set_null(result);

  if (!s21_correct_decimal(&value)) {
    output = 1;
  } else {
    int scale = s21_get_scale(&value);
    s21_set_decimal(result, value.bits[0], value.bits[1], value.bits[2], scale,
                    s21_get_sign(&value));

    for (int i = 0; i < scale - 1; i++) s21_decimal_div_by10(result);
    int last_number = s21_decimal_get_last_number(result);
    if (last_number < 5) {
      s21_decimal_div_by10(result);
    } else {
      s21_decimal_div_by10(result);
      result->bits[0] = result->bits[0] + 1;
    }
    s21_set_scale(result, 0);
  }
  return output;
}