#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10489f3c, data_10489f40, data_100897d4,
                            Pointer, data_10487130, data_10487158, data_100897c4,
                            Pointer, data_10485ed4, data_10486d3c, data_100897b4,
                            Pointer, data_10485ed0, data_10486d38, data_100897a4);

extern "C" bool fn_02340e60(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
