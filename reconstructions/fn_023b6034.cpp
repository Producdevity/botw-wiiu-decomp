#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048a624, data_1048a628, data_1009e8a8,
                            Pointer, data_10487130, data_10487158, data_1009e898,
                            Pointer, data_10485ed4, data_10486d3c, data_1009e888,
                            Pointer, data_10485ed0, data_10486d38, data_1009e878);

extern "C" bool fn_023b6034(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
