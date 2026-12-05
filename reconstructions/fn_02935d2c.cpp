#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048e050, data_1048e054, data_1016a838,
                            Pointer, data_1048c4fc, data_1048c500, data_1016a828,
                            Pointer, data_10485ed8, data_10486e88, data_1016a818,
                            Pointer, data_10485ed0, data_10486d38, data_1016a808);

extern "C" bool fn_02935d2c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
