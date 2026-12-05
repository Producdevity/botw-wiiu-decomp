#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d2c8, data_1048d2cc, data_1013bc08,
                            Pointer, data_1048d0d8, data_1048d0dc, data_1013bbb8,
                            Pointer, data_10485ed8, data_10486e88, data_1013bba8,
                            Pointer, data_10485ed0, data_10486d38, data_1013bb98);

extern "C" bool fn_0280e688(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
