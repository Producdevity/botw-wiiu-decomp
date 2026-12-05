#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048a4e4, data_1048a4e8, data_1009b1dc,
                            Pointer, data_1048a4cc, data_1048a4d0, data_1009b1cc,
                            Pointer, data_10485ed4, data_10486d3c, data_1009b1bc,
                            Pointer, data_10485ed0, data_10486d38, data_1009b1ac);

extern "C" bool fn_023a5f84(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
