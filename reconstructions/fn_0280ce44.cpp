#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d2bc, data_1048d2b8, data_1013b9e8,
                            Pointer, data_1048b530, data_1048b534, data_1013b9d8,
                            Pointer, data_10485ed8, data_10486e88, data_1013b9c8,
                            Pointer, data_10485ed0, data_10486d38, data_1013b9b8);

extern "C" bool fn_0280ce44(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
