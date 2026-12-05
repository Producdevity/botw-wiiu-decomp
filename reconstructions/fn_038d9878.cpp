#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10493ce8, data_10493ce4, data_10333274,
                            Token, data_10485eec, data_104868ec, data_10333264,
                            Token, data_10485ee8, data_10486a8c, data_10333254);

extern "C" bool fn_038d9878(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
