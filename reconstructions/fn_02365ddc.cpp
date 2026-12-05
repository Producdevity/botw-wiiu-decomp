#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048a150, data_1048a14c, data_1008ffec,
                            Pointer, data_10487144, data_10487148, data_1008ffdc,
                            Pointer, data_10485ed4, data_10486d3c, data_1008ffcc,
                            Pointer, data_10485ed0, data_10486d38, data_1008ffbc);

extern "C" bool fn_02365ddc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
