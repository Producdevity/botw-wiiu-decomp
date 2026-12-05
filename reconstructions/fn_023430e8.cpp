#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10489f5c, data_10489f60, data_1008a088,
                            Pointer, data_10487c80, data_10487c84, data_1008a000,
                            Pointer, data_10485ed4, data_10486d3c, data_10089ff0,
                            Pointer, data_10485ed0, data_10486d38, data_10089fe0);

extern "C" bool fn_023430e8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
