#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10487ec8, data_10487ecc, data_100319b0,
                            Pointer, data_1048710c, data_10487110, data_100319a0,
                            Pointer, data_10487104, data_10487108, data_10031990,
                            Token, data_10485ed4, data_10486d3c, data_10031980,
                            Token, data_10485ed0, data_10486d38, data_10031970);

extern "C" bool fn_0215fbc4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
