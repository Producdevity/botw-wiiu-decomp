#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104880d0, data_104880d4, data_10036d30,
                            Pointer, data_104880c8, data_104880cc, data_10036d20,
                            Pointer, data_104880c0, data_104880c4, data_10036d10,
                            Token, data_10485ed4, data_10486d3c, data_10036d00,
                            Token, data_10485ed0, data_10486d38, data_10036cf0);

extern "C" bool fn_0217b994(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
