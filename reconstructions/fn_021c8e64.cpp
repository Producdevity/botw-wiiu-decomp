#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104885c8, data_104885cc, data_100446b0,
                            Pointer, data_104885c0, data_104885c4, data_100446a0,
                            Pointer, data_10485ed4, data_10486d3c, data_10044690,
                            Pointer, data_10485ed0, data_10486d38, data_10044680);

extern "C" bool fn_021c8e64(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
