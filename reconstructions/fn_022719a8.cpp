#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104892f0, data_104892f4, data_10068e38,
                            Pointer, data_104892e8, data_104892ec, data_10068e28,
                            Pointer, data_104892e0, data_104892e4, data_10068e18,
                            Token, data_10485ed4, data_10486d3c, data_10068e08,
                            Token, data_10485ed0, data_10486d38, data_10068df8);

extern "C" bool fn_022719a8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
