
#include <iostream>
#define __hidden extern "C" __attribute__( ( visibility( "hidden" ) ) )
__hidden void __internal_api();
void          __internal_api()
{
    std::cout << "internel implement" << std::endl;
}
extern "C" __typeof__( __internal_api ) export_api __attribute__( ( alias( "__internal_api" ) ) );
extern "C" __typeof__( __internal_api ) export_api_v2 __attribute__( ( alias( "__internal_api" ) ) );