#ifndef __LIB_H_
#define __LIB_H_

#define AC( label, body ) label##_##body
#define SC( label, body ) #label "_" #body
#define DC( _inter, _extern, _body ) \
    extern "C" __typeof__( AC( _inter, _body ) ) AC( _extern, _body ) __attribute__( ( alias( SC( _inter, _body ) ) ) );
#define __hidden extern "C" __attribute__( ( visibility( "hidden" ) ) )

///////////////////// internal function declare /////////////////////
__hidden void AC( __internal, api )();
#endif