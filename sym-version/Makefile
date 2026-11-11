# ============================================================
#  符号版本化演示 Makefile
#  演示 .symver + 版本脚本(add.map) + --version-script 的完整用法
#
#  目标：
#    demo_new —— 新程序，绑定默认版本 add@@MYLIB_1.1 -> x_add(41+1=42)
#    demo_old —— 老程序，绑定兼容版本 add@MYLIB_1.0  -> x_old_add(41+2=43)
# ============================================================

CC       := gcc
CFLAGS   := -Wall -Wextra -fPIC
MAPFILE  := add.map
SONAME   := libmyfunc.so
# 版本脚本通过 --version-script 传给链接器
LDFLAGS  := -Wl,--version-script=$(MAPFILE)

.PHONY: all clean

all: libmyfunc.so demo_new demo_old

# ---- 第一步：先编译共享库 libmyfunc.so ----
#  -fPIC 保证可重定位；--version-script 让 add@1.0/add@@1.1/bar/baz 按 add.map 导出
libmyfunc.so: myfunc.o $(MAPFILE)
	$(CC) -shared $(LDFLAGS) -Wl,-soname,$(SONAME) -o $@ myfunc.o

# ---- 第二步：程序链接共享库（不再直接链 myfunc.o）----
#  -rpath $ORIGIN 让运行时可找到同目录的 libmyfunc.so

# 新程序：普通声明，链接器自动绑定默认版本 @@MYLIB_1.1
demo_new: main.o libmyfunc.so
	$(CC) main.o -L. -lmyfunc -Wl,-rpath,'$$ORIGIN' -o $@

# 老程序：oldmain.c 里 .symver 强制绑定旧版本 @MYLIB_1.0
demo_old: oldmain.o libmyfunc.so
	$(CC) oldmain.o -L. -lmyfunc -Wl,-rpath,'$$ORIGIN' -o $@

# ---- 实现文件：编译出 add 的两个版本符号 ----
myfunc.o: myfunc.c
	$(CC) $(CFLAGS) -c $< -o $@

main.o: main.c
	$(CC) $(CFLAGS) -c $< -o $@

oldmain.o: oldmain.c
	$(CC) $(CFLAGS) -c $< -o $@

# 版本脚本本身没有可生成规则，仅作为依赖触发重链接
$(MAPFILE): ;

clean:
	rm -f *.o libmyfunc.so demo_new demo_old
