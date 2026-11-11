#include "myfunc.h"
#include <stdio.h>

int x_add (int v) { return v + 1; }
__asm__ (".symver x_add, add@@MYLIB_1.1");       /* 改名 + 默认版本 */
int x_old_add (int v) { return v + 2; }
__asm__ (".symver x_old_add, add@MYLIB_1.0");    /* 兼容版本 */

/* 下面两个函数【不写 .symver】，只靠 add.map 的 global: 列表导出 */
int bar (int v) { return v * 2; }
int baz (int v) { return v * 3; }
