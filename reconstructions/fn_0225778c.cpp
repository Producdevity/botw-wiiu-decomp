#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104890b0, data_104890b4, data_100632a8,
                            Pointer, data_10489048, data_1048904c, data_10063298,
                            Pointer, data_10485ed4, data_10486d3c, data_10063288,
                            Pointer, data_10485ed0, data_10486d38, data_10063278);

extern "C" bool fn_0225778c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
