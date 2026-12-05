#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b798, data_1048b79c, data_100d95a0,
                            Pointer, data_104892c8, data_1048b1fc, data_100d9590,
                            Pointer, data_10485ed8, data_10486e88, data_100d9580,
                            Pointer, data_10485ed0, data_10486d38, data_100d9570);

extern "C" bool fn_0253ccfc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
