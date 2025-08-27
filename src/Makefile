CC = gcc
CFFLAGS = -Wall -Werror -Wextra -std=c11
OS = $(shell uname -s)
NAME_TEST_CONVERTERS = converters
NAME_TEST_ARITHMETIC = arithmetic
NAME_TEST_COMPARISON = comparison
NAME_TEST_OTHER_FUNCTIONS = other_functions

ifeq ($(OS), Linux)
	FLAGS_TEST=-lcheck -lm -lsubunit
endif
ifeq ($(OS), Darwin)
	FLAGS_TEST=-lcheck -lm
endif

all: s21_decimal.a


s21_decimal.a:
	$(CC) $(CFFLAGS) -c s21_$(NAME_TEST_CONVERTERS).c -o s21_decimal_$(NAME_TEST_CONVERTERS).o
	$(CC) $(CFFLAGS) -c s21_$(NAME_TEST_ARITHMETIC).c -o s21_decimal_$(NAME_TEST_ARITHMETIC).o
	$(CC) $(CFFLAGS) -c s21_$(NAME_TEST_COMPARISON).c -o s21_decimal_$(NAME_TEST_COMPARISON).o
	$(CC) $(CFFLAGS) -c s21_$(NAME_TEST_OTHER_FUNCTIONS).c -o s21_decimal_$(NAME_TEST_OTHER_FUNCTIONS).o
	$(CC) $(CFFLAGS) -c s21_help_functions.c -o s21_decimal_help_functions.o
	ar rcs s21_decimal.a s21_decimal_$(NAME_TEST_CONVERTERS).o s21_decimal_$(NAME_TEST_ARITHMETIC).o s21_decimal_$(NAME_TEST_COMPARISON).o s21_decimal_$(NAME_TEST_OTHER_FUNCTIONS).o s21_decimal_help_functions.o

clean:
	rm -rf *.o 
	rm -rf s21_decimal.a
	rm -rf *.gcno 
	rm -rf *.gcda 
	rm -rf *.out
	rm -rf *.info
	rm -rf report
	rm -rf tests/*.c

test: test_$(NAME_TEST_CONVERTERS)  test_$(NAME_TEST_COMPARISON) test_$(NAME_TEST_OTHER_FUNCTIONS) test_$(NAME_TEST_ARITHMETIC)

test_$(NAME_TEST_CONVERTERS): 
	checkmk clean_mode=1 tests/s21_decimal_$(NAME_TEST_CONVERTERS)_check.check > tests/s21_decimal_$(NAME_TEST_CONVERTERS)_check.c
	$(CC) $(CFFLAGS) tests/s21_decimal_$(NAME_TEST_CONVERTERS)_check.c  s21_$(NAME_TEST_CONVERTERS).c s21_help_functions.c  s21_$(NAME_TEST_ARITHMETIC).c s21_$(NAME_TEST_COMPARISON).c $(FLAGS_TEST) -o s21_decimal_$(NAME_TEST_CONVERTERS)_check.o
	./s21_decimal_$(NAME_TEST_CONVERTERS)_check.o


test_$(NAME_TEST_ARITHMETIC): 
	checkmk clean_mode=1 tests/s21_decimal_$(NAME_TEST_ARITHMETIC)_check.check > tests/s21_decimal_$(NAME_TEST_ARITHMETIC)_check.c
	$(CC) $(CFFLAGS) tests/s21_decimal_$(NAME_TEST_ARITHMETIC)_check.c  s21_$(NAME_TEST_ARITHMETIC).c s21_help_functions.c  s21_$(NAME_TEST_COMPARISON).c $(FLAGS_TEST) -o s21_decimal_$(NAME_TEST_ARITHMETIC)_check.o
	./s21_decimal_$(NAME_TEST_ARITHMETIC)_check.o

test_$(NAME_TEST_COMPARISON): 
	checkmk clean_mode=1 tests/s21_decimal_$(NAME_TEST_COMPARISON)_check.check > tests/s21_decimal_$(NAME_TEST_COMPARISON)_check.c
	$(CC) $(CFFLAGS) tests/s21_decimal_$(NAME_TEST_COMPARISON)_check.c  s21_$(NAME_TEST_COMPARISON).c s21_$(NAME_TEST_ARITHMETIC).c s21_help_functions.c $(FLAGS_TEST) -o s21_decimal_$(NAME_TEST_COMPARISON)_check.o
	./s21_decimal_$(NAME_TEST_COMPARISON)_check.o

test_$(NAME_TEST_OTHER_FUNCTIONS): 
	checkmk clean_mode=1 tests/s21_decimal_$(NAME_TEST_OTHER_FUNCTIONS)_check.check > tests/s21_decimal_$(NAME_TEST_OTHER_FUNCTIONS)_check.c
	$(CC) $(CFFLAGS) tests/s21_decimal_$(NAME_TEST_OTHER_FUNCTIONS)_check.c  s21_$(NAME_TEST_OTHER_FUNCTIONS).c s21_$(NAME_TEST_ARITHMETIC).c s21_help_functions.c s21_$(NAME_TEST_COMPARISON).c $(FLAGS_TEST) -o s21_decimal_$(NAME_TEST_OTHER_FUNCTIONS)_check.o
	./s21_decimal_$(NAME_TEST_OTHER_FUNCTIONS)_check.o

gcov_report: gcov_report_$(NAME_TEST_ARITHMETIC) gcov_report_$(NAME_TEST_CONVERTERS) gcov_report_$(NAME_TEST_OTHER_FUNCTIONS) gcov_report_$(NAME_TEST_COMPARISON)
	lcov -a $(NAME_TEST_CONVERTERS).info -a $(NAME_TEST_ARITHMETIC).info -a $(NAME_TEST_COMPARISON).info -a $(NAME_TEST_OTHER_FUNCTIONS).info -o total.info
	genhtml -o report/ total.info
	open report/index.html

gcov_report_$(NAME_TEST_CONVERTERS):
	checkmk clean_mode=1 tests/s21_decimal_$(NAME_TEST_CONVERTERS)_check.check > tests/s21_decimal_$(NAME_TEST_CONVERTERS)_check.c
	$(CC) $(CFFLAGS) --coverage tests/s21_decimal_$(NAME_TEST_CONVERTERS)_check.c  s21_$(NAME_TEST_CONVERTERS).c s21_$(NAME_TEST_COMPARISON).c  s21_$(NAME_TEST_ARITHMETIC).c s21_help_functions.c $(FLAGS_TEST) -o ./s21_decimal_$(NAME_TEST_CONVERTERS)_check.out
	./s21_decimal_$(NAME_TEST_CONVERTERS)_check.out
	lcov -t "$(NAME_TEST_CONVERTERS)" -o ./$(NAME_TEST_CONVERTERS).info -c -d .

gcov_report_$(NAME_TEST_ARITHMETIC):
	checkmk clean_mode=1 tests/s21_decimal_$(NAME_TEST_ARITHMETIC)_check.check > tests/s21_decimal_$(NAME_TEST_ARITHMETIC)_check.c
	$(CC) $(CFFLAGS) --coverage tests/s21_decimal_$(NAME_TEST_ARITHMETIC)_check.c  s21_$(NAME_TEST_ARITHMETIC).c s21_$(NAME_TEST_COMPARISON).c  s21_help_functions.c $(FLAGS_TEST) -o ./s21_decimal_$(NAME_TEST_ARITHMETIC)_check.out
	./s21_decimal_$(NAME_TEST_ARITHMETIC)_check.out
	lcov -t "$(NAME_TEST_ARITHMETIC)" -o ./$(NAME_TEST_ARITHMETIC).info -c -d .

gcov_report_$(NAME_TEST_COMPARISON):
	checkmk clean_mode=1 tests/s21_decimal_$(NAME_TEST_COMPARISON)_check.check > tests/s21_decimal_$(NAME_TEST_COMPARISON)_check.c
	$(CC) $(CFFLAGS) --coverage tests/s21_decimal_$(NAME_TEST_COMPARISON)_check.c  s21_$(NAME_TEST_COMPARISON).c s21_$(NAME_TEST_ARITHMETIC).c s21_help_functions.c $(FLAGS_TEST) -o ./s21_decimal_$(NAME_TEST_COMPARISON)_check.out
	./s21_decimal_$(NAME_TEST_COMPARISON)_check.out
	lcov -t "$(NAME_TEST_COMPARISON)" -o ./$(NAME_TEST_COMPARISON).info -c -d .

gcov_report_$(NAME_TEST_OTHER_FUNCTIONS): 
	checkmk clean_mode=1 tests/s21_decimal_$(NAME_TEST_OTHER_FUNCTIONS)_check.check > tests/s21_decimal_$(NAME_TEST_OTHER_FUNCTIONS)_check.c
	$(CC) $(CFFLAGS) --coverage tests/s21_decimal_$(NAME_TEST_OTHER_FUNCTIONS)_check.c  s21_$(NAME_TEST_OTHER_FUNCTIONS).c s21_$(NAME_TEST_ARITHMETIC).c s21_help_functions.c  s21_$(NAME_TEST_COMPARISON).c $(FLAGS_TEST) -o ./s21_decimal_$(NAME_TEST_OTHER_FUNCTIONS)_check.out
	./s21_decimal_$(NAME_TEST_OTHER_FUNCTIONS)_check.out
	lcov -t "$(NAME_TEST_OTHER_FUNCTIONS)" -o ./$(NAME_TEST_OTHER_FUNCTIONS).info -c -d .

valgrind:
	checkmk clean_mode=1 tests/s21_decimal_$(NAME_TEST_CONVERTERS)_check.check > tests/s21_decimal_$(NAME_TEST_CONVERTERS)_check.c
	$(CC) $(CFFLAGS) tests/s21_decimal_$(NAME_TEST_CONVERTERS)_check.c  s21_$(NAME_TEST_CONVERTERS).c s21_help_functions.c  s21_$(NAME_TEST_ARITHMETIC).c s21_$(NAME_TEST_COMPARISON).c $(FLAGS_TEST) -o s21_decimal_$(NAME_TEST_CONVERTERS)_check.o
	valgrind --trace-children=yes --track-fds=yes --leak-check=full --show-leak-kinds=all --track-origins=yes ./s21_decimal_$(NAME_TEST_CONVERTERS)_check.o
	checkmk clean_mode=1 tests/s21_decimal_$(NAME_TEST_ARITHMETIC)_check.check > tests/s21_decimal_$(NAME_TEST_ARITHMETIC)_check.c
	$(CC) $(CFFLAGS) tests/s21_decimal_$(NAME_TEST_ARITHMETIC)_check.c  s21_$(NAME_TEST_ARITHMETIC).c s21_help_functions.c  s21_$(NAME_TEST_COMPARISON).c $(FLAGS_TEST) -o s21_decimal_$(NAME_TEST_ARITHMETIC)_check.o
	valgrind --trace-children=yes --track-fds=yes --leak-check=full --show-leak-kinds=all --track-origins=yes ./s21_decimal_$(NAME_TEST_CONVERTERS)_check.o
	checkmk clean_mode=1 tests/s21_decimal_$(NAME_TEST_COMPARISON)_check.check > tests/s21_decimal_$(NAME_TEST_COMPARISON)_check.c
	$(CC) $(CFFLAGS) tests/s21_decimal_$(NAME_TEST_COMPARISON)_check.c  s21_$(NAME_TEST_COMPARISON).c s21_$(NAME_TEST_ARITHMETIC).c s21_help_functions.c $(FLAGS_TEST) -o s21_decimal_$(NAME_TEST_COMPARISON)_check.o
	valgrind --trace-children=yes --track-fds=yes --leak-check=full --show-leak-kinds=all --track-origins=yes ./s21_decimal_$(NAME_TEST_COMPARISON)_check.o
	checkmk clean_mode=1 tests/s21_decimal_$(NAME_TEST_OTHER_FUNCTIONS)_check.check > tests/s21_decimal_$(NAME_TEST_OTHER_FUNCTIONS)_check.c
	$(CC) $(CFFLAGS) tests/s21_decimal_$(NAME_TEST_OTHER_FUNCTIONS)_check.c  s21_$(NAME_TEST_OTHER_FUNCTIONS).c s21_$(NAME_TEST_ARITHMETIC).c s21_help_functions.c s21_$(NAME_TEST_COMPARISON).c $(FLAGS_TEST) -o s21_decimal_$(NAME_TEST_OTHER_FUNCTIONS)_check.o
	valgrind --trace-children=yes --track-fds=yes --leak-check=full --show-leak-kinds=all --track-origins=yes ./s21_decimal_$(NAME_TEST_OTHER_FUNCTIONS)_check.o