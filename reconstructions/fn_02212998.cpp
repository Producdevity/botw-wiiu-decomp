#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488c10, data_10488c14, data_10055a98,
                            Pointer, data_10488c08, data_10488c0c, data_10055a88,
                            Pointer, data_10485ed4, data_10486d3c, data_10055a78,
                            Pointer, data_10485ed0, data_10486d38, data_10055a68);

extern "C" bool fn_02212998(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
