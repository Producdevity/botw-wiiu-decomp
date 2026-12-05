#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10489f6c, data_10489f70, data_1008a200,
                            Pointer, data_10489f5c, data_10489f60, data_1008a1f0,
                            Pointer, data_10487c80, data_10487c84, data_1008a1e0,
                            Token, data_10485ed4, data_10486d3c, data_1008a1d0,
                            Token, data_10485ed0, data_10486d38, data_1008a1c0);

extern "C" bool fn_023434ec(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
