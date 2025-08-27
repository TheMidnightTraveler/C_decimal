#include "s21_decimal.h"

int s21_is_less(s21_decimal value_1, s21_decimal value_2) {
  int result = 1;

  uint64_t temp_1[6] = {(uint64_t)value_1.bits[0],
                        (uint64_t)value_1.bits[1],
                        (uint64_t)value_1.bits[2],
                        0,
                        0,
                        0};
  uint64_t temp_2[6] = {(uint64_t)value_2.bits[0],
                        (uint64_t)value_2.bits[1],
                        (uint64_t)value_2.bits[2],
                        0,
                        0,
                        0};

  s21_normalize_temps(temp_1, temp_2, s21_get_scale(&value_1),
                                  s21_get_scale(&value_2));

  int sign1 = s21_get_sign(&value_1);
  int sign2 = s21_get_sign(&value_2);

  if (s21_checking_zeros(value_1) && s21_checking_zeros(value_2)) {
    result = 0;
  } else if ((s21_is_equal(value_1, value_2) && sign1 == sign2)) {
    result = 0;
  } else if (sign1 != sign2 && sign1 == 0) {
    result = 0;
  } else if (sign1 != sign2 && sign2 == 0) {
    result = 1;
  } else if (sign1 == sign2 && sign1 == 0) {
    int flag_exit = 1;
    for (int i = 5; i >= 0 && result && flag_exit; i--) {
      if (temp_1[i] > temp_2[i]) {
        result = 0;
        flag_exit = 0;
      } else if (temp_1[i] < temp_2[i]) {
        result = 1;
        flag_exit = 0;
      }
    }
  } else if (sign1 == sign2 && sign1 == 1) {
    int flag_exit = 1;
    for (int i = 5; i >= 0 && result && flag_exit; i--) {
      if (temp_1[i] > temp_2[i]) {
        result = 1;
        flag_exit = 0;
      } else if (temp_1[i] < temp_2[i]) {
        result = 0;
        flag_exit = 0;
      }
    }
  }
  return result;
}

int s21_is_less_or_equal(s21_decimal value_1, s21_decimal value_2) {
  return s21_is_less(value_1, value_2) || s21_is_equal(value_1, value_2);
}

int s21_is_greater(s21_decimal value_1, s21_decimal value_2) {
  return s21_is_less(value_2, value_1);
}

int s21_is_greater_or_equal(s21_decimal value_1, s21_decimal value_2) {
  return s21_is_equal(value_1, value_2) || s21_is_less(value_2, value_1);
}

int s21_is_equal(s21_decimal value_1, s21_decimal value_2) {
  int result = 1;

  uint64_t temp_1[6] = {(uint64_t)value_1.bits[0],
                        (uint64_t)value_1.bits[1],
                        (uint64_t)value_1.bits[2],
                        0,
                        0,
                        0};
  uint64_t temp_2[6] = {(uint64_t)value_2.bits[0],
                        (uint64_t)value_2.bits[1],
                        (uint64_t)value_2.bits[2],
                        0,
                        0,
                        0};

  
  s21_normalize_temps(temp_1, temp_2, s21_get_scale(&value_1),
                                  s21_get_scale(&value_2));

  int sign1 = s21_get_sign(&value_1);
  int sign2 = s21_get_sign(&value_2);

  if (s21_checking_zeros(value_1) && s21_checking_zeros(value_2)) {
    result = 1;
  } else if (sign1 != sign2) {
    result = 0;
  } else {
    for (int i = 0; i < 5 && result; i++) {
      if (temp_1[i] != temp_2[i]) {
        result = 0;
    }
  }
  }
  return result;
}

int s21_is_not_equal(s21_decimal value_1, s21_decimal value_2) {
  return !s21_is_equal(value_1, value_2);
}
