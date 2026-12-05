#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104895d8, data_104895dc, data_10070378,
                            Pointer, data_104872f4, data_104872f8, data_10070368,
                            Pointer, data_10486f4c, data_10486f50, data_10070358,
                            Token, data_10485ed4, data_10486d3c, data_10070348,
                            Token, data_10485ed0, data_10486d38, data_10070338);

extern "C" bool fn_022a0810(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
