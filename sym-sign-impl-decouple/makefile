LIB := mylib.so 
TARGET := test 
PWD := $(shell "pwd")
all:$(TARGET)
$(LIB): lib.o
	gcc -shared -Wl,--version-script=versions -o $@ $^
$(TARGET): test.o $(LIB)
	g++ -o $@ test.o -I. -L. -l:$(LIB) -Wl,-rpath='$$ORIGIN'
%.o:%.cpp FORCE
	g++ -c -I. -fPIC -o $@ $< 

## 宏定义
## 每条语句都在一个隔离的进程里面执行 ##
define clean_funcion
	rm -rf $(TARGET)
	rm -rf $(LIB)
	rm -rf *.o
endef

.PHONY: all clean FORCE
all:$(TARGET)
clean:
	$(clean_funcion)
