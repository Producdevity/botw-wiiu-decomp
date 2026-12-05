#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048736c, data_10487370, data_1001677c,
                            Pointer, data_10487364, data_10487368, data_1001672c,
                            Pointer, data_1048735c, data_10487360, data_1001671c,
                            Token, data_10485ed4, data_10486d3c, data_1001670c,
                            Token, data_10485ed0, data_10486d38, data_100166fc);

extern "C" bool fn_020bf4ec(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
