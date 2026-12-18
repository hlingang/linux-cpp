LIB := mylib.so 
TARGET := test 
PWD := $(shell "pwd")
all:$(TARGET)
$(LIB): lib.o
	gcc -shared -Wl,--version-script=versions -o $@ $^
$(TARGET): test.o $(LIB)
	g++ -o $@ test.o -I. -L. -l:$(LIB) -Wl,-rpath='$$ORIGIN'
%.o:%.cpp FORCE
	g++ -c -fPIC -o $@ $< 

.PHONY: all clean FORCE
all:$(TARGET)
clean:
	rm -rf test
	rm -rf *.so
	rm -rf *.o
