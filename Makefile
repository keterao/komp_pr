# Makefile для лабораторной работы №4
# Среда: Windows + Dev-Cpp, mingw32-make

CC = C:/dev-cpp/bin/gcc
AR = C:/dev-cpp/bin/ar
CFLAGS = -Wall -O2

.PHONY: all lab1 lab2 lab3 clean

all: lab1 lab2 lab3

lab1: lab1/program1.exe lab1/main2.exe lab1/main3.exe lab1/libarray.a
lab2: lab2/main1.exe lab2/main2.exe lab2/main3.exe lab2/libstr.a
lab3: lab3/main.exe lab3/arraylib.dll lab3/matrixlib.dll

# ---------------- lab1 ----------------

lab1/%.o: lab1/%.c
	$(CC) $(CFLAGS) -c -o $@ $<

lab1/main2.o: lab1/main2.c lab1/io.h lab1/proc2.h
lab1/main3.o: lab1/main3.c lab1/io.h lab1/proc3.h
lab1/io.o: lab1/io.c lab1/io.h
lab1/proc2.o: lab1/proc2.c lab1/proc2.h
lab1/proc3.o: lab1/proc3.c lab1/proc3.h

lab1/program1.exe: lab1/program1.o
	$(CC) -o $@ $^

lab1/libarray.a: lab1/io.o lab1/proc2.o lab1/proc3.o
	$(AR) crs $@ $^

lab1/main2.exe: lab1/main2.o lab1/libarray.a
	$(CC) -o $@ lab1/main2.o lab1/libarray.a

lab1/main3.exe: lab1/main3.o lab1/libarray.a
	$(CC) -o $@ lab1/main3.o lab1/libarray.a

# ---------------- lab2 ----------------

lab2/%.o: lab2/%.c
	$(CC) $(CFLAGS) -c -o $@ $<

lab2/main3.o: lab2/main3.c lab2/str_io.h lab2/str_process.h
lab2/str_io.o: lab2/str_io.c lab2/str_io.h
lab2/str_process.o: lab2/str_process.c lab2/str_process.h

lab2/main1.exe: lab2/main1.o
	$(CC) -o $@ $^

lab2/main2.exe: lab2/main2.o
	$(CC) -o $@ $^

lab2/libstr.a: lab2/str_io.o lab2/str_process.o
	$(AR) crs $@ $^

lab2/main3.exe: lab2/main3.o lab2/libstr.a
	$(CC) -o $@ lab2/main3.o lab2/libstr.a

# ---------------- lab3 ----------------

lab3/%.o: lab3/%.c
	$(CC) $(CFLAGS) -c -o $@ $<

lab3/main.o: lab3/main.c
lab3/arraylib.o: lab3/arraylib.c
lab3/matrixlib.o: lab3/matrixlib.c

lab3/main.exe: lab3/main.o
	$(CC) -o $@ $^

lab3/arraylib.dll: lab3/arraylib.o
	$(CC) -shared -o $@ $^

lab3/matrixlib.dll: lab3/matrixlib.o
	$(CC) -shared -o $@ $^

# ---------------- clean ----------------

clean:
	-del /Q lab1\*.o lab1\*.exe lab1\*.a
	-del /Q lab2\*.o lab2\*.exe lab2\*.a
	-del /Q lab3\*.o lab3\*.exe lab3\*.dll