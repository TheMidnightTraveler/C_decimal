#include "s21_decimal.h"

// int main() {
// s21_decimal value_1, value_2;

// s21_set_decimal(&value_1, 9000000, 0, 0, 20, 1);
// s21_set_decimal(&value_2, 9, 0, 0, 2, 1);

// int status = s21_is_greater(value_1, value_2);
// printf("status = %d\n", status);

// return 0;
// }

int s21_is_less(s21_decimal value_1, s21_decimal value_2) {  // <
    int result = 1;

    int sign1 = s21_get_sign(&value_1); // знак +-
    int sign2 = s21_get_sign(&value_2); // знак +-

    int scale1 = s21_get_scale(&value_1);
    int scale2 = s21_get_scale(&value_2);

        if (s21_checking_zeros(value_1) && s21_checking_zeros(value_1)) {
            // если нули, то они равны
            result = 0;
        } else if ((s21_is_equal(value_1, value_2) && sign1 == sign2)) {
            // если числа и знаки(+-) равны
            result = 0;
        } else if (sign1 != sign2 && sign1 == 0) {
            // если первое число положительное
            result = 0;
        }  else if (sign1 != sign2 && sign2 == 0) {
            // если второе число положительное
            result = 1;
        } else if (sign1 == sign2 && sign1 == 0) {
            if (scale1 < scale2) {
                result = 0;
            } else if (scale1 > scale2) {
                result = 1;
            } else if (scale1 == scale2) {
            // если оба числа положительные
            // s21_normalize(&value_1, &value_2);

            // s21_print_decimal(&value_1);
            // s21_print_decimal(&value_2);

            for (int i = 2; i >= 0 && result; i--) {
                if (value_1.bits[i] > value_2.bits[i]) result = 0;
            }
        }
        } else if (sign1 == sign2 && sign1 == 1) {
            // если оба числа отрицательные
            if (scale1 < scale2) {
                result = 1;
            } else if (scale1 > scale2) {
                result = 0;
            } else if (scale1 == scale2) {
            // s21_normalize(&value_1, &value_2);

            // s21_print_decimal(&value_1);
            // s21_print_decimal(&value_2);

                for (int i = 2; i >= 0 && result; i--) {
                    if (value_1.bits[i] < value_2.bits[i]) result = 0;
                }
            }
        }
    return result;
}

int s21_is_less_or_equal(s21_decimal value_1, s21_decimal value_2) { // <=
    return s21_is_equal(value_1, value_2) || s21_is_less(value_1, value_2);
}

int s21_is_greater(s21_decimal value_1, s21_decimal value_2) { // >
    return s21_is_less(value_2, value_1);
}

int s21_is_greater_or_equal(s21_decimal value_1, s21_decimal value_2)  {  // >=
    return s21_is_equal(value_1, value_2) || s21_is_less(value_2, value_1);
}

int s21_is_equal(s21_decimal value_1, s21_decimal value_2) {  // ==
    int result = 1;

    if (s21_checking_zeros(value_1) && s21_checking_zeros(value_1)) {
        result = 1;
    } else {
        s21_normalize(&value_1, &value_2);

        // s21_print_decimal(&value_1);
        // s21_print_decimal(&value_2);
        
        for (int i = 0; i < 4 && result; i++) {
            if (value_1.bits[i] != value_2.bits[i])
                result = 0;
        }

    }
    return result;
}

int s21_is_not_equal(s21_decimal value_1, s21_decimal value_2) {  // !=
    return !s21_is_equal(value_1, value_2);
}
