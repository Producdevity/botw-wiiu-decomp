#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048a3f0, data_1048a3ec, data_10098334,
                            Pointer, data_1048a3e8, data_1048a3e4, data_100982c4,
                            Pointer, data_10489c30, data_10489c34, data_100982b4,
                            Token, data_10485ed4, data_10486d3c, data_100982a4,
                            Token, data_10485ed0, data_10486d38, data_10098294);

extern "C" bool fn_02398a08(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
