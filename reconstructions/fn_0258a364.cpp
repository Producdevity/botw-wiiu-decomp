#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048bba0, data_1048bba4, data_100e6540,
                            Pointer, data_1048bb98, data_1048bb9c, data_100e6530,
                            Pointer, data_10485ed8, data_10486e88, data_100e6520,
                            Pointer, data_10485ed0, data_10486d38, data_100e6510);

extern "C" bool fn_0258a364(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
