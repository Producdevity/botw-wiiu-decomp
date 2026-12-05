#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d9c0, data_1048d9c4, data_101512c0,
                            Pointer, data_1048b1b4, data_1048b1b8, data_101512b0,
                            Pointer, data_10485ed8, data_10486e88, data_101512a0,
                            Pointer, data_10485ed0, data_10486d38, data_10151290);

extern "C" bool fn_02898314(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
