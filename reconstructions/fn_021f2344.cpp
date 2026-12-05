#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488954, data_10488950, data_1004e65c,
                            Pointer, data_1048894c, data_10488948, data_1004e64c,
                            Pointer, data_10485ed4, data_10486d3c, data_1004e63c,
                            Pointer, data_10485ed0, data_10486d38, data_1004e62c);

extern "C" bool fn_021f2344(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
