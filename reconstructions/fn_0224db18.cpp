#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10488f3c, data_10488f40, data_10061040,
                            Token, data_10485ed4, data_10486d3c, data_10060fc8,
                            Token, data_10485ed0, data_10486d38, data_10060fb8);

extern "C" bool fn_0224db18(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
