#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488f44, data_10488f48, data_1005e644,
                            Pointer, data_10488f3c, data_10488f40, data_1005e624,
                            Pointer, data_10485ed4, data_10486d3c, data_1005e5ac,
                            Pointer, data_10485ed0, data_10486d38, data_1005e59c);

extern "C" bool fn_0223ac58(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
