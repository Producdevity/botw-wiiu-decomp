#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048990c, data_10489910, data_100784f8,
                            Pointer, data_104898f0, data_104898ec, data_100784e8,
                            Pointer, data_10485ed4, data_10486d3c, data_100784d8,
                            Pointer, data_10485ed0, data_10486d38, data_100784c8);

extern "C" bool fn_022ddef0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
