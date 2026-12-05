#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104870e8, data_104870ec, data_10010ba4,
                            Pointer, data_104870e4, data_104870e0, data_10010b94,
                            Pointer, data_10485ed4, data_10486d3c, data_10010b84,
                            Pointer, data_10485ed0, data_10486d38, data_10010b74);

extern "C" bool fn_02089e58(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
