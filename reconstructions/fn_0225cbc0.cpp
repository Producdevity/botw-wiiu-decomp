#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104890fc, data_104890f8, data_100641f8,
                            Pointer, data_10488d84, data_10488d88, data_100641e8,
                            Pointer, data_10488978, data_1048897c, data_100641d8,
                            Token, data_10485ed4, data_10486d3c, data_100641c8,
                            Token, data_10485ed0, data_10486d38, data_100641b8);

extern "C" bool fn_0225cbc0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
