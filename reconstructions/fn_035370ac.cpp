#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10486c84, data_104941e4, data_102da464,
                            Token, data_10486c80, data_104912b4, data_102da454,
                            Token, data_10486c7c, data_104912b0, data_102da3cc);

extern "C" bool fn_035370ac(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
