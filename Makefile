all:
	gcc -ggdb -Werror -pg -Wextra -std=gnu11 -Wno-unused-result -mglibc -Wuninitialized -march=x86-64 -Wpedantic -Wall -o mikael_matias_ascii_unicode mikael_matias_ascii_unicode.c

clean:
	rm -vf mikael_matias_ascii_unicode

run:
	./mikael_matias_ascii_unicode teste.txt
