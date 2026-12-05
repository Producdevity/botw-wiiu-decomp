#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10489068, data_1048906c, data_10062728,
                            Pointer, data_10489048, data_1048904c, data_10062718,
                            Pointer, data_10485ed4, data_10486d3c, data_10062708,
                            Pointer, data_10485ed0, data_10486d38, data_100626f8);

extern "C" bool fn_02253bd0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
