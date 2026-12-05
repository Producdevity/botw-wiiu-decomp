#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104892c0, data_104892c4, data_10068adc,
                            Pointer, data_10489260, data_1048925c, data_10068acc,
                            Pointer, data_10485ed4, data_10486d3c, data_10068abc,
                            Pointer, data_10485ed0, data_10486d38, data_10068aac);

extern "C" bool fn_02271044(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
