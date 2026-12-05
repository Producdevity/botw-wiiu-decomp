#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487554, data_10487550, data_100196c8,
                            Pointer, data_10487540, data_10487544, data_100196b8,
                            Pointer, data_10485ed4, data_10486d3c, data_100196a8,
                            Pointer, data_10485ed0, data_10486d38, data_10019698);

extern "C" bool fn_020d094c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
