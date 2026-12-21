base:
	cc -Wall -Wextra -o ex pinax.c example.c arithmos.c && ./ex
clangich:
	clang -Wall -Wextra -o ex pinax.c example.c && ./ex		
pedantic:
	cc -g -fsanitize=address,undefined -Wunreachable-code -Wall -Wextra -o ex pinax.c example.c && ./ex

test:
	cc -Wall -Wextra -o t test.c arithmos.c pinax.c poikilma.c && ./t

.PHONY: clean
clean:
	-rm -f *.ppm ex *.txt t



