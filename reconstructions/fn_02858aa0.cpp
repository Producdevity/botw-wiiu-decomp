#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d6f8, data_1048d6fc, data_10147598,
                            Pointer, data_1048d6f0, data_1048d6f4, data_10147588,
                            Pointer, data_10485ed8, data_10486e88, data_10147578,
                            Pointer, data_10485ed0, data_10486d38, data_10147568);

extern "C" bool fn_02858aa0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
