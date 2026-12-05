#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d4a4, data_1048d4a8, data_10140cf4,
                            Pointer, data_10486fb0, data_1048d4a0, data_10140bf4,
                            Pointer, data_10485ed8, data_10486e88, data_10140be4,
                            Pointer, data_10485ed0, data_10486d38, data_10140bd4);

extern "C" bool fn_02831da8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
