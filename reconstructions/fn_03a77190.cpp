#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10486378, data_104973b0, data_10362528,
                            Token, data_10485d5c, data_10492388, data_10362518,
                            Token, data_10485d58, data_10492368, data_103624e8);

extern "C" bool fn_03a77190(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
