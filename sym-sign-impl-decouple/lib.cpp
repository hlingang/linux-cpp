
#include <iostream>
#include <lib.h>
void AC( __internal, api )()
{
    std::cout << "internal implement" << std::endl;
}
DC( __internal, export, api );
