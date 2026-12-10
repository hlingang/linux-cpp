#include <iostream>
#include <memory>
#include <map>
#include <sstream>
#include <fstream>

using namespace std;
extern "C" {
void __f()
{
    cout << "function __f call()" << endl;
}

extern __typeof__( __f ) weak_f1 __attribute__( ( weak, alias( "__f" ) ) );
extern __typeof__( __f ) weak_f2 __attribute__( ( weak, alias( "__f" ) ) );
extern __typeof__( __f ) strong_f3 __attribute__( ( alias( "__f" ) ) );
}

int main()
{
    __f();
    weak_f1();
    weak_f2();
    strong_f3();
    return 0;
}