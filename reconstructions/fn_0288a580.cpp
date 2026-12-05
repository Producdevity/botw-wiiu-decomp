#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d880, data_1048d884, data_1014e138,
                            Pointer, data_104892c8, data_1048b1fc, data_1014e0d0,
                            Pointer, data_10485ed8, data_10486e88, data_1014e0c0,
                            Pointer, data_10485ed0, data_10486d38, data_1014e0b0);

extern "C" bool fn_0288a580(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
