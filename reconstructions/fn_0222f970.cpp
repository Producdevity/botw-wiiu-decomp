#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104882a8, data_104882a4, data_1005c9b0,
                            Pointer, data_104882a0, data_1048829c, data_1005c9a0,
                            Pointer, data_10485ed4, data_10486d3c, data_1005c990,
                            Pointer, data_10485ed0, data_10486d38, data_1005c980);

extern "C" bool fn_0222f970(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
