#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048a984, data_1048a980, data_100a99d0,
                            Pointer, data_10487130, data_10487158, data_100a99b0,
                            Pointer, data_10485ed4, data_10486d3c, data_100a99a0,
                            Pointer, data_10485ed0, data_10486d38, data_100a9990);

extern "C" bool fn_023fd6c8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
