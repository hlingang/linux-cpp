#include <vector>
#include <thread>
#include <unistd.h>
#include <iostream>

using namespace std;

#define _SEL_( a, b ) a b
#define _DEF_( a, b ) a b = 0

#define MAP_1( m, a, b ) m( a, b )
#define MAP_2( m, a, b, ... ) m( a, b ), MAP_1( m, ##__VA_ARGS__ )
#define MAP_3( m, a, b, ... ) m( a, b ), MAP_2( m, ##__VA_ARGS__ )
#define MAP_4( m, a, b, ... ) m( a, b ), MAP_3( m, ##__VA_ARGS__ )

// [宏函数名] 可以作为参数传递，但是需要在调用的时候再展开
static inline void my_func( MAP_4( _SEL_, int, a, int, b, unsigned, c, unsigned, d ) )
{
    cout << "a: " << a << endl;
    cout << "b: " << b << endl;
    cout << "c: " << c << endl;
    cout << "d: " << d << endl;
}

static inline void my_func1( MAP_4( _DEF_, int, a, int, b, unsigned, c, unsigned, d ) )
{
    cout << "a: " << a << endl;
    cout << "b: " << b << endl;
    cout << "c: " << c << endl;
    cout << "d: " << d << endl;
}

int main()
{
    my_func( 1, 2, 3, 4 );
    my_func1();
    return 0;
}
