#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488394, data_10488398, data_1003e284,
                            Pointer, data_1048838c, data_10488390, data_1003e274,
                            Pointer, data_10485ed4, data_10486d3c, data_1003e264,
                            Pointer, data_10485ed0, data_10486d38, data_1003e254);

extern "C" bool fn_021a5c08(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
