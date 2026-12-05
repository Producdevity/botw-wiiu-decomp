#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048aca4, data_1048aca8, data_100b2ac0,
                            Pointer, data_1048a114, data_1048a118, data_100b2ab0,
                            Pointer, data_1048a100, data_1048a0fc, data_100b2aa0,
                            Token, data_10485ed4, data_10486d3c, data_100b2a90,
                            Token, data_10485ed0, data_10486d38, data_100b2a80);

extern "C" bool fn_0242b570(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
