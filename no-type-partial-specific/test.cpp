#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <memory>
#include <sstream>
#include <type_traits>
#include <typeinfo>
#include <utility>
#include <vector>
#include <iostream>

using namespace std;

template < typename... Args > struct my_void
{
    using type = void;
};
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

/*
[推倒出来的] 类型模板参数 可以与主模板缺省参数进行偏特化，而不发生冲突。
*/
template < typename Tp, typename = void > struct _S_check
{
    static const bool value = false;
};

template < typename Tp > struct _S_check< Tp, typename my_void< decltype( std::declval< Tp >().get() ) >::type >
{
    static const bool value = true;
};
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/*
[推倒出来的] 非类型模板参数 不能与主模板缺省参数进行偏特化，负责会发生冲突。
换句话说，非类型模板参数只能通过显示确定的值进行偏特化，而不能利用推倒出来的值进行偏特化。
*/
template < typename Tp, bool = false > struct _S_check_no_type
{
    static const bool value = false;
};

template < typename Tp > struct _S_check_no_type< Tp, std::is_array< Tp >::value >
{
    static const bool value = true;
};
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
int main()
{
    std::cout << "int        : " << _S_check_no_type< int >::value << std::endl;
    std::cout << "int[5]     : " << _S_check_no_type< int[ 5 ] >::value << std::endl;
    return 0;
}