#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b838, data_1048b83c, data_100db060,
                            Pointer, data_104892c8, data_1048b1fc, data_100db018,
                            Pointer, data_10485ed8, data_10486e88, data_100db008,
                            Pointer, data_10485ed0, data_10486d38, data_100daff8);

extern "C" bool fn_02545964(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
