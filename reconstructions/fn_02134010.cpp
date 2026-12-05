#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487b68, data_10487b6c, data_100295f8,
                            Pointer, data_10487b60, data_10487b64, data_100295e8,
                            Pointer, data_10485ed4, data_10486d3c, data_100295d8,
                            Pointer, data_10485ed0, data_10486d38, data_100295c8);

extern "C" bool fn_02134010(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
