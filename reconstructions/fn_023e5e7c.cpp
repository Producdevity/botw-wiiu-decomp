#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048a828, data_1048a82c, data_100a6300,
                            Pointer, data_10489938, data_10489934, data_100a62f0,
                            Pointer, data_10485ed4, data_10486d3c, data_100a62e0,
                            Pointer, data_10485ed0, data_10486d38, data_100a62d0);

extern "C" bool fn_023e5e7c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
