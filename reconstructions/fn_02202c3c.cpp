#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488a4c, data_10488a50, data_10051f7c,
                            Pointer, data_10487c80, data_10487c84, data_10051f6c,
                            Pointer, data_10485ed4, data_10486d3c, data_10051f5c,
                            Pointer, data_10485ed0, data_10486d38, data_10051f4c);

extern "C" bool fn_02202c3c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
