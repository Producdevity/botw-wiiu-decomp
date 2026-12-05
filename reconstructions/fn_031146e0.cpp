#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048fd10, data_104925e0, data_10281a20,
                            Pointer, data_1048fd0c, data_104925dc, data_10281a10,
                            Pointer, data_10485ed4, data_10486d3c, data_10281a00,
                            Pointer, data_10485ed0, data_10486d38, data_102819f0);

extern "C" bool fn_031146e0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
