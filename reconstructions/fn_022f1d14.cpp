#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10489a24, data_10489a20, data_1007b6e4,
                            Pointer, data_10487c40, data_10487c44, data_1007b6b4,
                            Pointer, data_10487c38, data_10487c3c, data_1007b6a4,
                            Token, data_10485ed4, data_10486d3c, data_1007b694,
                            Token, data_10485ed0, data_10486d38, data_1007b684);

extern "C" bool fn_022f1d14(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
