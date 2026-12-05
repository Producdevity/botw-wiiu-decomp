#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d368, data_1048d36c, data_1013e524,
                            Pointer, data_1048d0d8, data_1048d0dc, data_1013e4c4,
                            Pointer, data_10485ed8, data_10486e88, data_1013e4b4,
                            Pointer, data_10485ed0, data_10486d38, data_1013e4a4);

extern "C" bool fn_0281e120(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
