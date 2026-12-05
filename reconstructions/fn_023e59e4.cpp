#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048a820, data_1048a824, data_100a6198,
                            Pointer, data_1048a7cc, data_1048a7c8, data_100a6188,
                            Pointer, data_10485ed4, data_10486d3c, data_100a6178,
                            Pointer, data_10485ed0, data_10486d38, data_100a6168);

extern "C" bool fn_023e59e4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
