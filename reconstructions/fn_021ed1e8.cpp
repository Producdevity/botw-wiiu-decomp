#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104888c4, data_104888c8, data_1004d758,
                            Pointer, data_104888b4, data_104888b8, data_1004d748,
                            Pointer, data_10485ed4, data_10486d3c, data_1004d738,
                            Pointer, data_10485ed0, data_10486d38, data_1004d728);

extern "C" bool fn_021ed1e8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
