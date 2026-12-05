#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487bc4, data_10487bc8, data_1002a3a0,
                            Pointer, data_10487bbc, data_10487bc0, data_1002a390,
                            Pointer, data_10485ed4, data_10486d3c, data_1002a380,
                            Pointer, data_10485ed0, data_10486d38, data_1002a370);

extern "C" bool fn_02139788(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
