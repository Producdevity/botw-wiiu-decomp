#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10495c8c, data_10496c38, data_1033ecac,
                            Token, data_10486550, data_104927ec, data_1033ec9c,
                            Token, data_10486548, data_104927e4, data_1033ec8c);

extern "C" bool fn_0393fdc8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
