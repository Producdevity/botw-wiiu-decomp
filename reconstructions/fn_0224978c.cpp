#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488fcc, data_10488fd0, data_10060864,
                            Pointer, data_10488fc0, data_10488fc4, data_10060854,
                            Pointer, data_10485ed4, data_10486d3c, data_10060844,
                            Pointer, data_10485ed0, data_10486d38, data_10060834);

extern "C" bool fn_0224978c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
