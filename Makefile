all: tema1
		touch tema1.out;
build: tema1.c
		gcc -o tema1 tema1.c
run:
		./tema1
clean:
		rm tema1