#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10487eb0, data_10487eb4, data_10031688,
                            Token, data_10485ed4, data_10486d3c, data_10031678,
                            Token, data_10485ed0, data_10486d38, data_10031668);

extern "C" bool fn_0215f220(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
