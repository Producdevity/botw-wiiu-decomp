#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d9b8, data_1048d9bc, data_10150f50,
                            Pointer, data_1048d918, data_1048d91c, data_10150f40,
                            Pointer, data_10485ed8, data_10486e88, data_10150f30,
                            Pointer, data_10485ed0, data_10486d38, data_10150f20);

extern "C" bool fn_0289730c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
