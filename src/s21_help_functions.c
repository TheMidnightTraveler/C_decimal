#include "s21_decimal.h"

// Установка переменной к 0
void s21_set_null(s21_decimal *d) {
  d->bits[0] = 0;
  d->bits[1] = 0;
  d->bits[2] = 0;
  d->bits[3] = 0;
}

// Установка значения Decimal
void s21_set_decimal(s21_decimal *d, uint32_t low, uint32_t mid, uint32_t high, int scale, int sign) {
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
int s21_get_sign(s21_decimal *d) {
    return (d->bits[3] >> 31) & 1;
}

// Получение масштаба (степень 10, от 0 до 28)
int s21_get_scale(s21_decimal *d) {
    return (d->bits[3] >> 16) & 0xFF;
}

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
    printf("_________________________________\nDecimal: %s \n", s21_get_sign(d) ? "-" : "+");
    printf("Mantissa: %u %u %u \n", (int)d->bits[2], (int)d->bits[1], (int)d->bits[0]);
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


// выравнивание степеней для сложения и вычитания там просто уменьшить количество знаков после запятой и это делается изменением scale
// void s21_normalize_add_and_sub(s21_decimal *valuе_1, s21_decimal *valuе_2) {
//     int scale1 = s21_get_scale(valuе_1); // степень
//     int scale2 = s21_get_scale(valuе_2); // степень

//     int scale = scale1 - scale2; //
//     if (scale > 0) {
//         s21_set_scale(valuе_1, (s21_get_scale(valuе_1) - abs(scale)));
//     } else {
//         s21_set_scale(valuе_2, (s21_get_scale(valuе_2) - abs(scale)));
//     }
// }

void s21_normalize(s21_decimal *value_1, s21_decimal *value_2) {
  int slace1 = s21_get_scale(value_1);  // степень
  int slace2 = s21_get_scale(value_2);  // степень

  s21_decimal a = *value_1, b = *value_2;
  // если степень превышает 28, то уменьшаем ее до 28
  if (slace1 > 28) {
    for (int t = 0; t < slace1 - 28; t++)
      slace1 = s21_decimal_div_by10(value_1);
  } else if (slace2 > 28) {
    for (int t = 0; t < slace2 - 28; t++)
      slace2 = s21_decimal_div_by10(value_2);
  }
  int slace = slace1 - slace2;
  if (slace > 0) {
    // printf("1\n");
    // увеличиваем степень value_2 чтобы уравнять
    for (int t = 0; t < abs(slace); t++) 
      if(!s21_mul_by10(&a) && !s21_mul_by10(&b))
              s21_mul_by10(value_2);
    s21_set_scale(value_2, (s21_get_scale(value_2) + abs(slace)));
  } else {
    // printf("2\n");
    // увеличиваем степень value_1 чтобы уравнять
    for (int t = 0; t < abs(slace); t++)
      if(!s21_mul_by10(&a) && !s21_mul_by10(&b))
              s21_mul_by10(value_1);
    s21_set_scale(value_1, (s21_get_scale(value_1) + abs(slace)));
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
