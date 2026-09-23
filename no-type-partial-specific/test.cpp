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
template < typename Tp, typename = void > struct _S_check
{
    static const bool value = false;
};

/*
[推倒出来的] 类型模板参数 可以与主模板缺省参数进行偏特化，而不发生冲突。
*/
//****** 此处的 typename my_void< decltype( std::declval< Tp >().get() ) >::type
// 只能作为偏特化模板参数存在(因为它是类型模板参数) ******//
template < typename Tp > struct _S_check< Tp, typename my_void< decltype( std::declval< Tp >().get() ) >::type >
{
    static const bool value = true;
};

template < typename Tp > struct _S_check< Tp, int >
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
//****** 此处的 std::is_array< Tp >::value 只能作为通用模板参数存在(因为它不是类型模板参数) ******//
template < typename Tp > struct _S_check_no_type< Tp, std::is_array< Tp >::value >
{
    static const bool value = true;
};
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
// 这个是通用模板 bool 值需要推导而来，而且只能是通用模板，不能是偏特化，因为 bool 值不是类型模板参数
template < typename Tp, bool = std::is_array< Tp >::value > struct _S_check_no_type_modifyed
{
};

template < typename Tp > struct _S_check_no_type_modifyed< Tp, true >
{
    static const bool value = true;
};
template < typename Tp > struct _S_check_no_type_modifyed< Tp, false >
{
    static const bool value = false;
};
/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
int main()
{
    std::cout << "int        : " << _S_check_no_type< int >::value << std::endl;
    std::cout << "int[5]     : " << _S_check_no_type< int[ 5 ] >::value << std::endl;
    return 0;
}