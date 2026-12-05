#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104881dc, data_104881d8, data_10039f1c,
                            Pointer, data_104881d4, data_104881d0, data_10039ee4,
                            Pointer, data_10485ed4, data_10486d3c, data_10039ed4,
                            Pointer, data_10485ed0, data_10486d38, data_10039ec4);

extern "C" bool fn_0218bb3c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
