#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048a4dc, data_1048a4e0, data_1009afa8,
                            Pointer, data_1048a4cc, data_1048a4d0, data_1009af98,
                            Pointer, data_10485ed4, data_10486d3c, data_1009af88,
                            Pointer, data_10485ed0, data_10486d38, data_1009af78);

extern "C" bool fn_023a4d60(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
