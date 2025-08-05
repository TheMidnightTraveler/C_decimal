// #include "s21_decimal.h"

// // int main() {
// //     // s21_decimal a = {{101112, 12345, 6789, 0}};
// //     // s21_decimal b = {{101112, 12345, 6789, 0}};
// //     // s21_decimal value_1 = {{0xFF, 1234, 6989, 0}};
// //     // s21_decimal value_2 = {{0xFF, 12345, 6989, 0}};
// //     s21_decimal value_1 = {{9, 0, 0, 2 << 16 | 1 << 31}};
// //     s21_decimal value_2 = {{9, 0, 0, 4 << 16 | 1 << 31}};
// //     printf("Rezult: %d\n",  s21_is_less(value_1, value_2));
// //     return 0;
// // }

// int s21_is_less(s21_decimal value_1, s21_decimal value_2) {  // <
//     int result = 1;

//     int sign1 = s21_get_sign(&value_1); // знак +-
//     int sign2 = s21_get_sign(&value_2); // знак +-

//     if (checking_zeros(value_1) && checking_zeros(value_1)) {
//         // если нули, то они равны
//         result = 0;
//     } else if ((s21_is_equal(value_1, value_2) && sign1 == sign2)) {
//         // если числа и знаки(+-) равны
//         result = 0;
//     } else if (sign1 != sign2 && sign1 == 0) {
//         // если первое число положительное
//         result = 0;
//     }  else if (sign1 != sign2 && sign1 == 0) {
//         // если второе число положительное
//         result = 1;
//     } else if (sign1 == sign2 && sign1 == 0) {
//         // если оба числа положительные
//         normalize(&value_1, &value_2);
//         for (int i = 2; i >= 0 && result; i--) {
//             // printf("i = %d \n%u\n%u\n\n", i, value_1.bits[i], value_2.bits[i]);
//             if (value_1.bits[i] > value_2.bits[i]) {
//                 result = 0;
//             }
//         }
//         // printf("Степени \n%d\n%d\n", s21_get_scale(&value_1), s21_get_scale(&value_2));
//     } else if (sign1 == sign2 && sign1 == 1) {
//         // если оба числа отрицательные
//         normalize(&value_1, &value_2);
//         for (int i = 2; i >= 0 && result; i--) {
//             if (value_1.bits[i] < value_2.bits[i]) {
//                 result = 0;
//             }
//         }
//     }
//     return result;
// }


// int s21_is_less_or_equal(s21_decimal value_1, s21_decimal value_2) { // <=
//     return s21_is_less(value_1, value_2) || s21_is_equal(value_1, value_2);
// }

// int s21_is_greater(s21_decimal value_1, s21_decimal value_2) { // >
//     return !s21_is_less(value_1, value_2);
// }

// int s21_is_greater_or_equal(s21_decimal value_1, s21_decimal value_2)  {  // >=
//     return !s21_is_less(value_1, value_2) || s21_is_equal(value_1, value_2);
// }

// int s21_is_equal(s21_decimal value_1, s21_decimal value_2) {  // ==
//     int result = 1;

//     if (checking_zeros(value_1) && checking_zeros(value_1)) {
//         result = 1;
//     } else {
//         for (int i = 0; i < 4 && result; i++) {
//             int one = value_1.bits[i];
//             int two = value_2.bits[i];
//             if (one != two) {
//                 result = 0;
//             }
//         }
//     }
//     return result;
// }

// int s21_is_not_equal(s21_decimal value_1, s21_decimal value_2) {  // !=
//     return !s21_is_equal(value_1, value_2);
// }
