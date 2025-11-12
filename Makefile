compile:program run
program: main.o Proje.o
	gcc -g main.o Proje.o -o program
main.o: main.c
	gcc -g -c main.c
Proje.o: Proje.c Proje.h
	gcc -g -c Proje.c
clean:
	del *.o program.exe
run:
	program.exe ogrenciOku.txt