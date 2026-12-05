#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b7c0, data_1048b7c4, data_100d9c40,
                            Pointer, data_1048b520, data_1048b524, data_100d9c30,
                            Pointer, data_10485ed8, data_10486e88, data_100d9c20,
                            Pointer, data_10485ed0, data_10486d38, data_100d9c10);

extern "C" bool fn_0253ede0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
