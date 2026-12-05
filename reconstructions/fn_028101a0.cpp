#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d2f0, data_1048d2f4, data_1013c44c,
                            Pointer, data_1048b6bc, data_1048b6c0, data_1013c43c,
                            Pointer, data_10485ed8, data_10486e88, data_1013c42c,
                            Pointer, data_10485ed0, data_10486d38, data_1013c41c);

extern "C" bool fn_028101a0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
