#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488910, data_1048890c, data_1004dd40,
                            Pointer, data_104888a0, data_1048889c, data_1004dd30,
                            Pointer, data_10485ed4, data_10486d3c, data_1004dd20,
                            Pointer, data_10485ed0, data_10486d38, data_1004dd10);

extern "C" bool fn_021ee444(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
