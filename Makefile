all:
	gcc -Wall -Wextra -o inventory main.c

run: all
	./inventory

clean:
	rm -f inventory
