base:
	cc -Wall -Wextra -o ex pinax.c example.c arithmos.c && ./ex
clangich:
	clang -Wall -Wextra -o ex pinax.c example.c && ./ex		
pedantic:
	cc -g -fsanitize=address,undefined -Wunreachable-code -Wall -Wextra -o ex pinax.c example.c && ./ex

new:
	cc -Wall -Wextra -o m pinax.c main.c arithmos.c && ./m	

test:
	cc -Wall -Wextra -o t test.c arithmos.c pinax.c poikilma.c && ./t

maini:
	cc -Wall -Wextra -o mk main_kinon.c arithmos.c pinax_kinon.c  

.PHONY: clean
clean:
	-rm -f *.ppm ex *.txt t m mk



