#include "s21_decimal.h"

// int main() {

//   s21_decimal a, b, result, expected;
//   s21_set_decimal(&a, MAX_UINT32_T - 1, 0xFFFFFFFF, 0xFFFFFFFF, 0, 0);
//   s21_set_decimal(&b, 5000001, 0, 0, 7, 0);
//   s21_set_decimal(&expected, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0, 0);
//   int status = s21_add(a, b , &result);

//   printf("STATUS = %d\n", status);
//   s21_print_decimal(&result);
//   return 0;
// }


long double number_decimal(s21_decimal *src) {
  long double value = (long double)src->bits[0] + (long double)src->bits[1] * pow(2, 32) + (long double)src->bits[2] * pow(2, 64);
  value /= pow(10, s21_get_scale(src));
  value *= s21_get_sign(src) ? -1 : 1;
  return value;
}

int s21_big_decimal_div_by10(uint64_t *d) {
  uint64_t rem = 0;
  for (int i = 5; i >= 0; --i) {
    uint64_t cur = (rem << 32) | d[i];
    d[i] = (uint32_t)(cur / 10);
    rem = cur % 10;
  }
  return rem;
} 

void s21_mul_temp_by_10(uint64_t *temp) { // умножение на 10 
  uint32_t carry = 0;

  for (int i = 0; i < 6; i++) {
    uint64_t res = (uint64_t)temp[i] * 10 + carry;
    carry = (uint32_t)(res >> 32);
    temp[i] = (uint32_t)res;
  }
} 

int s21_normalize_temps(uint64_t *temp_1, uint64_t *temp_2, int scale_1, int scale_2) { // возвращает скейл
  int result = scale_1;
  int scale = scale_1 - scale_2;

  if (scale > 0) {
    for (int t = 0; t < abs(scale); t++) s21_mul_temp_by_10(temp_2);
    result = scale_2 + abs(scale);
  } else {
    for (int t = 0; t < abs(scale); t++) s21_mul_temp_by_10(temp_1);
    result = scale_1 + abs(scale);
  }

  return result;
}



void add_result(uint64_t *temp, int *scale, int *error_code, s21_decimal *result, int sign1) {
  for (int i = 0; i < 5; i++) {
    temp[i + 1] += temp[i] >> 32;
    temp[i] &= 0xFFFFFFFF;
  }
  double flag_for_ostatok = 0;
  double ostatok = 0;
  while ((temp[3] != 0 || temp[4] != 0 || temp[5] != 0) && *scale > 0) { // !!
    ostatok = (double)s21_big_decimal_div_by10(temp);
    *scale -= 1;
    if (*scale != 0 && ostatok != 0.0) {
      flag_for_ostatok = 0.01;
    }
  }

  if (temp[3] != 0 || temp[4] != 0 || temp[5] != 0) {
    *error_code = sign1 ? 2 : 1;  // переполнение
  } else {
    for (int i = 0; i < 3; i++) {
      result->bits[i] = (uint32_t)temp[i];
    }
    result->bits[3] = (sign1 << 31) | (*scale << 16);
  }

  // если число максимальное лежит в результате и нужно сделать банковское округление
  int flag_max_decimal = (result->bits[0] == MAX_UINT32_T) && (result->bits[1] == MAX_UINT32_T) && (result->bits[2] == MAX_UINT32_T);

  if (ostatok/10 + flag_for_ostatok > 0.5 + DBL_EPSILON) {
    if (flag_max_decimal) {
      *error_code = sign1 ? 2 : 1; 
      // ошибка переполнения, возможно нужно обнулить результат
    } else 
      result->bits[0] += 1;
  } else if (ostatok/10 + flag_for_ostatok >= 0.5 - DBL_EPSILON) {
    if (flag_max_decimal) {
      *error_code = sign1 ? 2 : 1; 
    } else {
      int is_odd = result->bits[0] & 1;
      result->bits[0] += is_odd;
    }
  } 

}

int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  int error_code = 0;

  // инициализируем временный переменные
  uint64_t temp_1[6] = {(uint64_t)value_1.bits[0], (uint64_t)value_1.bits[1], (uint64_t)value_1.bits[2], 0, 0, 0};
  uint64_t temp_2[6] = {(uint64_t)value_2.bits[0], (uint64_t)value_2.bits[1], (uint64_t)value_2.bits[2], 0, 0, 0};

  int scale = s21_normalize_temps(temp_1, temp_2, s21_get_scale(&value_1), s21_get_scale(&value_2));  // Приводим к одной степени

  int sign1 = s21_get_sign(&value_1);
  int sign2 = s21_get_sign(&value_2);
  
  s21_set_null(result);

  if (sign1 == sign2) {
    uint64_t temp[6] = {0};

    for (int i = 0; i < 6; i++) {
      uint64_t sum = (uint64_t)temp_1[i] + (uint64_t)temp_2[i];
      temp[i] = (uint64_t)sum;
    }

    add_result(temp, &scale, &error_code, result, sign1);
    
    result->bits[3] = (sign1 << 31) | (scale << 16);

  } else if (sign1 && !sign2) {
    s21_set_sign(&value_1, 0);
    error_code = s21_sub(value_2, value_1, result);
  } else if (!sign1 && sign2) {
    s21_set_sign(&value_2, 0);
    error_code = s21_sub(value_1, value_2, result);
  }

  return error_code;
}


int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  int error_code = 0;
  s21_normalize(&value_1, &value_2);

  int sign1 = s21_get_sign(&value_1), sign2 = s21_get_sign(&value_2);
  int scale = s21_get_scale(&value_1);

  uint64_t sub = 0;
  uint32_t borrow = 0;
  s21_set_null(result);

  if (sign1 == sign2) {
    if (!s21_is_equal(value_1, value_2)) {
      s21_set_sign(&value_1, 0);
      s21_set_sign(&value_2, 0);
      if (s21_is_less(value_1, value_2)) {
        error_code = s21_sub(value_2, value_1, result);
        s21_set_sign(result, !sign1);
      } else {
        for (int i = 0; i < 3; i++) {
          sub = (uint64_t)value_1.bits[i] - (uint64_t)value_2.bits[i] - borrow;
          result->bits[i] = (uint32_t)(sub & 0xFFFFFFFF);
          borrow = (sub >> 32) & 1;
        }
        result->bits[3] = scale << 16;
        s21_set_sign(result, sign1);
      }
    }
  } else if (sign1 != sign2) {
    s21_set_sign(&value_2, !sign2);
    error_code = s21_add(value_1, value_2, result);
  }
  return error_code;
}

int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  int error_code = 0;
  int sign1 = s21_get_sign(&value_1), sign2 = s21_get_sign(&value_2);
  int result_sign = sign1 ^ sign2;

  int scale1 = s21_get_scale(&value_1);
  int scale2 = s21_get_scale(&value_2);
  int result_scale =
      (value_1.bits[0] == 0 || value_2.bits[0] == 0) ? 0 : scale1 + scale2;

  uint64_t mul;
  uint64_t temp[6] = {0};
  s21_set_null(result);

  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      mul = (uint64_t)value_1.bits[i] * (uint64_t)value_2.bits[j];
      temp[i + j] += mul & 0xFFFFFFFF;
      temp[i + j + 1] += mul >> 32;
    }
  }

  for (int i = 0; i < 5; i++) {
    temp[i + 1] += temp[i] >> 32;
    temp[i] &= 0xFFFFFFFF;
  }

  if (temp[3] != 0 || temp[4] != 0 || temp[5] != 0) {
    error_code = result_sign ? 2 : 1;
  } else {
    for (int i = 0; i < 3; i++) {
      result->bits[i] = (uint32_t)temp[i];
    }
    result->bits[3] = (result_sign << 31) | (result_scale << 16);
  }

  return error_code;
}

int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  int error_code = 0;
  s21_set_null(result);
  if (s21_checking_zeros(value_2))
    error_code = 3;
  else {
    int sign1 = s21_get_sign(&value_1), sign2 = s21_get_sign(&value_2);
    int result_sign = sign1 ^ sign2;

    int scale1 = s21_get_scale(&value_1);
    int scale2 = s21_get_scale(&value_2);
    int scale_diff = scale1 - scale2;

    s21_decimal dividend = value_1, divisor = value_2;
    s21_set_scale(&dividend, 0);
    s21_set_scale(&divisor, 0);
    if (s21_is_equal(dividend, divisor)) {
      result->bits[0] = 1;
      s21_set_scale(result, 0);
      s21_set_sign(result, result_sign);
    } else {
      s21_long_div(dividend, divisor, result, scale1, scale2, &scale_diff);
      if (scale_diff < 0) {
        for (int i = 0; i < -scale_diff; i++) {
          s21_mul_by10(result);
        }
        scale_diff = 0;
      }

      s21_set_scale(result, scale_diff);
      s21_set_sign(result, result_sign);
    }
  }
  return error_code;
}

void s21_long_div(s21_decimal dividend, s21_decimal divisor,
                  s21_decimal *result, int scale1, int scale2,
                  int *scale_diff) {
  if (dividend.bits[1] == 0 && dividend.bits[2] == 0 && divisor.bits[1] == 0 &&
      divisor.bits[2] == 0) {
    uint64_t num = dividend.bits[0];
    uint64_t den = divisor.bits[0];
    uint64_t quot = num / den;
    uint64_t rem = num % den;
    if (quot <= 0xFFFFFFFF) {
      result->bits[0] = (uint32_t)quot;

      if (rem != 0 && *scale_diff < 28) {
        s21_decimal temp = {0};
        temp.bits[0] = (uint32_t)rem;
        s21_set_scale(&temp, 0);

        for (int i = 0; rem != 0 && i < 28 - (scale1 - scale2); i++) {
          s21_mul_by10(&temp);
          s21_mul_by10(result);
          (*scale_diff)++;
          uint64_t new_num = temp.bits[0];
          uint64_t new_quot = new_num / den;
          rem = new_num % den;

          result->bits[0] += (uint32_t)new_quot;
          temp.bits[0] = (uint32_t)rem;
        }
      }
    }
  } else {
    s21_decimal quotient = {0}, remainder = {0};

    for (int i = 95; i >= 0; i--) {
      s21_left_shift(&remainder);
      remainder.bits[0] |= (dividend.bits[i / 32] >> (i % 32)) & 1;

      if (s21_is_greater_or_equal(remainder, divisor)) {
        s21_sub(remainder, divisor, &remainder);
        quotient.bits[i / 32] |= 1 << (i % 32);
      }
    }
    *result = quotient;
  }
}