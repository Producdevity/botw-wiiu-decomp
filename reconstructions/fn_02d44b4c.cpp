#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10486ffc, data_10491288, data_101e3da0,
                            Token, data_1048651c, data_10486520, data_101e3d90,
                            Token, data_104862b8, data_10486534, data_101e3d70);

extern "C" bool fn_02d44b4c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
