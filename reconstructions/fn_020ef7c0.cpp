#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487724, data_10487728, data_1001def4,
                            Pointer, data_10487708, data_1048770c, data_1001dee4,
                            Pointer, data_10485ed4, data_10486d3c, data_1001ded4,
                            Pointer, data_10485ed0, data_10486d38, data_1001dec4);

extern "C" bool fn_020ef7c0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
