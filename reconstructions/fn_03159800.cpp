#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104901a8, data_10492670, data_10287b6c,
                            Pointer, data_1048b1e4, data_1048b1e8, data_10287b5c,
                            Pointer, data_10485ed8, data_10486e88, data_10287b4c,
                            Pointer, data_10485ed0, data_10486d38, data_10287b3c);

extern "C" bool fn_03159800(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
