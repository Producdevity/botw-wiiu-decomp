#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10489368, data_10489364, data_1006a068,
                            Pointer, data_1048926c, data_10489270, data_1006a058,
                            Pointer, data_10485ed4, data_10486d3c, data_1006a048,
                            Pointer, data_10485ed0, data_10486d38, data_1006a038);

extern "C" bool fn_02279030(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
