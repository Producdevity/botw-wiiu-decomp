#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488fdc, data_10488fe0, data_10060a64,
                            Pointer, data_10488fd4, data_10488fd8, data_10060a54,
                            Pointer, data_10485ed4, data_10486d3c, data_10060a34,
                            Pointer, data_10485ed0, data_10486d38, data_10060a24);

extern "C" bool fn_0224a0a8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
