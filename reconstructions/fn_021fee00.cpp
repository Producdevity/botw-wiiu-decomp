#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488a5c, data_10488a60, data_100510e4,
                            Pointer, data_1048888c, data_10488890, data_100510d4,
                            Pointer, data_10485ed4, data_10486d3c, data_100510c4,
                            Pointer, data_10485ed0, data_10486d38, data_100510b4);

extern "C" bool fn_021fee00(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
