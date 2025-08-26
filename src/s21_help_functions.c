#include "s21_decimal.h"

// Установка переменной к 0
void s21_set_null(s21_decimal *d) {
  d->bits[0] = 0;
  d->bits[1] = 0;
  d->bits[2] = 0;
  d->bits[3] = 0;
}

// Установка значения Decimal
void s21_set_decimal(s21_decimal *d, uint32_t low, uint32_t mid, uint32_t high,
                     int scale, int sign) {
  d->bits[0] = low;   // Младшие 32 бита
  d->bits[1] = mid;   // Средние 32 бита
  d->bits[2] = high;  // Старшие 32 бита
  d->bits[3] = (scale << 16) | (sign << 31);
}

// Установка знака
void s21_set_sign(s21_decimal *d, const int sign) {
  if (sign != 0 && sign != 1) return;

  d->bits[3] &= ~(1 << 31);  // Обнуляем знак
  d->bits[3] |= sign << 31;
}

// Установка степени
void s21_set_scale(s21_decimal *d, int scale) {
  d->bits[3] = scale << 16 | s21_get_sign(d) << 31;
}

// Получение знака (0 = положительный, 1 = отрицательный)
int s21_get_sign(s21_decimal *d) { return (d->bits[3] >> 31) & 1; }

// Получение масштаба (степень 10, от 0 до 28)
int s21_get_scale(s21_decimal *d) { return (d->bits[3] >> 16) & 0xFF; }

// Печать Decimal в двоичном виде
void s21_print_binary(s21_decimal *d) {
  for (int i = 0; i < 4; i++) {
    printf("bits[%d]: ", i);
    for (int j = 31; j >= 0; j--) {
      printf("%d", (d->bits[i] >> j) & 1);
      if (j % 8 == 0) printf(" ");  // Разделение на байты
    }
    printf("\n");
  }
}

// Печать Decimal в читаемом виде
void s21_print_decimal(s21_decimal *d) {
  printf("_________________________________\nDecimal: %s \n",
         s21_get_sign(d) ? "-" : "+");
  printf("Mantissa: %u %u %u \n", (int)d->bits[2], (int)d->bits[1],
         (int)d->bits[0]);
  printf("Scale: 10^%d__________________\n", s21_get_scale(d));
}

// проверка на то, что все значения 0 у s21_decimal
int s21_checking_zeros(s21_decimal value) {
  int result = 1;
  for (int i = 2; i >= 0 && result; i--) {
    if (value.bits[i] != 0) {
      result = 0;
    }
  }
  return result;
}

void s21_normalize(s21_decimal *valuе_1, s21_decimal *valuе_2) {
  int slace1 = s21_get_scale(valuе_1);  // степень
  int slace2 = s21_get_scale(valuе_2);  // степень

  // если степень превышает 28, то уменьшаем ее до 28
  if (slace1 > 28) {
    for (int t = 0; t < slace1 - 28; t++)
      slace1 = s21_decimal_div_by10(valuе_1);
  } else if (slace2 > 28) {
    for (int t = 0; t < slace2 - 28; t++)
      slace2 = s21_decimal_div_by10(valuе_2);
  }
  int slace = slace1 - slace2;
  if (slace > 0) {
    // printf("1\n");
    // увеличиваем степень valuе_2 чтобы уравнять
    for (int t = 0; t < abs(slace); t++) s21_mul_by10(valuе_2);
    s21_set_scale(valuе_2, (s21_get_scale(valuе_2) + abs(slace)));
  } else {
    // printf("2\n");
    // увеличиваем степень valuе_1 чтобы уравнять
    for (int t = 0; t < abs(slace); t++) s21_mul_by10(valuе_1);
    s21_set_scale(valuе_1, (s21_get_scale(valuе_1) + abs(slace)));
  }
}
// деление на 10
int s21_decimal_div_by10(s21_decimal *d) {
  uint64_t rem = 0;
  for (int i = 2; i >= 0; --i) {
    uint64_t cur = (rem << 32) | d->bits[i];
    d->bits[i] = (uint32_t)(cur / 10);
    rem = cur % 10;
  }
  return s21_get_scale(d);
}

// умножение на 10
int s21_mul_by10(s21_decimal *d) {
  uint32_t carry = 0;

  for (int i = 0; i < 3; i++) {
    uint64_t temp = (uint64_t)d->bits[i] * 10 + carry;
    carry = (uint32_t)(temp >> 32);
    d->bits[i] = (uint32_t)temp;
  }

  return carry > 0;
}

// банковское округление
uint32_t s21_double_banker_round(double d) {
  uint32_t rounded = 0;

  double whole = floor(d);
  double fraction = d - whole;

  rounded = (uint32_t)whole;
  if (fraction > 0.5 + DBL_EPSILON) {
    rounded++;
  } else if (fraction >= 0.5 - DBL_EPSILON) {
    int is_odd = rounded & 1;
    rounded += is_odd;
  }

  return rounded;
}

// проверка на корректность степени и знака у s21_decimal
int s21_correct_decimal(s21_decimal *value) {
  int scale = s21_get_scale(value);
  int sign = s21_get_sign(value);
  return scale < 29 && scale >= 0 && (sign == 0 || sign == 1);
}

// возвращает последнюю цифру числа
int s21_decimal_get_last_number(s21_decimal *d) {
  uint64_t rem = 0;
  for (int i = 2; i >= 0; --i) {
    uint64_t cur = (rem << 32) | d->bits[i];
    rem = cur % 10;
  }
  return (int)rem;
}

// битовый сдвиг влево
void s21_left_shift(s21_decimal *d) {
  uint32_t carry = 0;
  for (int i = 0; i < 3; i++) {
    uint32_t carry_1 = (d->bits[i] >> 31) & 1;
    d->bits[i] = (d->bits[i] << 1) | carry;
    carry = carry_1;
  }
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

void s21_big_dec_mul_by_10(uint64_t *temp) {  // умножение на 10
  uint32_t carry = 0;

  for (int i = 0; i < 6; i++) {
    uint64_t res = (uint64_t)temp[i] * 10 + carry;
    carry = (uint32_t)(res >> 32);
    temp[i] = (uint32_t)res;
  }
}

int s21_normalize_temps(uint64_t *temp_1, uint64_t *temp_2, int scale_1,
                        int scale_2) {  // возвращает скейл
  int result = scale_1;
  int scale = scale_1 - scale_2;

  if (scale_1 > 28) {
    for (int t = 0; t < scale_1 - 28; t++)
      s21_big_decimal_div_by10(temp_1);
  } else if (scale_2 > 28) {
    for (int t = 0; t < scale_2 - 28; t++)
      s21_big_decimal_div_by10(temp_2);
  }

  if (scale > 0) {
    for (int t = 0; t < abs(scale); t++) s21_big_dec_mul_by_10(temp_2);
    result = scale_2 + abs(scale);
  } else {
    for (int t = 0; t < abs(scale); t++) s21_big_dec_mul_by_10(temp_1);
    result = scale_1 + abs(scale);
  }

  return result;
}

void add_result(uint64_t *temp, int *scale, int *error_code,
                s21_decimal *result, int sign1) {
  for (int i = 0; i < 5; i++) {
    temp[i + 1] += temp[i] >> 32;
    temp[i] &= 0xFFFFFFFF;
  }
  double flag_for_ostatok = 0;
  double ostatok = 0;
  while ((temp[3] != 0 || temp[4] != 0 || temp[5] != 0) && *scale > 0) {  // !!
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

  // если число максимальное лежит в результате и нужно сделать банковское
  // округление
  int flag_max_decimal = (result->bits[0] == UINT32_MAX) &&
                         (result->bits[1] == UINT32_MAX) &&
                         (result->bits[2] == UINT32_MAX);

  if (ostatok / 10 + flag_for_ostatok > 0.5 + DBL_EPSILON) {
    if (flag_max_decimal) {
      *error_code = sign1 ? 2 : 1;
      // ошибка переполнения, возможно нужно обнулить результат
    } else
      result->bits[0] += 1;
  } else if (ostatok / 10 + flag_for_ostatok >= 0.5 - DBL_EPSILON) {
    if (flag_max_decimal) {
      *error_code = sign1 ? 2 : 1;
    } else {
      int is_odd = result->bits[0] & 1;
      result->bits[0] += is_odd;
    }
  }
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
    uint32_t m = 0;
    for (int i = 95; i >= 0; i--) {
      s21_left_shift(&remainder);
      remainder.bits[0] |= (dividend.bits[i / 32] >> (i % 32)) & 1;

      if (s21_is_greater_or_equal(remainder, divisor)) {
        s21_sub(remainder, divisor, &remainder);
        m = 1 << (i % 32);
        quotient.bits[i / 32] |= m;
      }
    }

    /**
     * Банковское округление
     *
     * После деления `remainder` равен числителю остатка.
     * Например: 5 / 2 = 2.5 или 2.(1/2), где числитель 1 в 1/2 - `remainder`.
     * Из этого следует, что остаток от деления:
     *  = 0.5, если 2*`remainder` == `divisor`
     *  > 0.5, если 2*`remainder` > `divisor`
     *  < 0.5, если 2*`remainder` < `divisor`
     */
    s21_add(remainder, remainder, &remainder);  // 2*`remainder`

    // Увеличиваем результат на 1, если остаток больше 0.5 или
    // остаток равен 0.5 и результат не четное
    if (s21_is_greater(remainder, divisor) ||
        (s21_is_equal(remainder, divisor) && quotient.bits[0] & 1)) {
      s21_decimal one;
      s21_set_decimal(&one, 1, 0, 0, 0, 0);
      s21_add(quotient, one, &quotient);
    }

    *result = quotient;
  }
}
