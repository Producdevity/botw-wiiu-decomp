#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104896a8, data_104896ac, data_1007242c,
                            Pointer, data_104896a0, data_104896a4, data_1007241c,
                            Pointer, data_10489698, data_1048969c, data_1007240c,
                            Token, data_10485ed4, data_10486d3c, data_100723fc,
                            Token, data_10485ed0, data_10486d38, data_100723ec);

extern "C" bool fn_022ab974(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
