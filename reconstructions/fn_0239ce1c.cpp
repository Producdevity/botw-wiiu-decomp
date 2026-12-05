#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048a454, data_1048a458, data_10099420,
                            Pointer, data_1048a41c, data_1048a420, data_10099410,
                            Pointer, data_10485ed4, data_10486d3c, data_10099400,
                            Pointer, data_10485ed0, data_10486d38, data_100993f0);

extern "C" bool fn_0239ce1c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
