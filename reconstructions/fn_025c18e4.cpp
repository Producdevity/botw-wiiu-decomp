#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048bd70, data_1048bd6c, data_100ed1cc,
                            Token, data_10485ed8, data_10486e88, data_100ed1bc,
                            Token, data_10485ed0, data_10486d38, data_100ed1ac);

extern "C" bool fn_025c18e4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
