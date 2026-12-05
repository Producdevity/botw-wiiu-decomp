#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10488fd4, data_10488fd8, data_10060c18,
                            Token, data_10485ed4, data_10486d3c, data_10060bf8,
                            Token, data_10485ed0, data_10486d38, data_10060be8);

extern "C" bool fn_0224b768(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
