#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10486b68, data_10486bac, data_100079b4,
                            Token, data_10486b60, data_10486b9c, data_1000798c,
                            Token, data_104868a4, data_10486b30, data_10007954);

extern "C" bool fn_0203be34(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
