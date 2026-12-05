#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048de7c, data_1048de80, data_10165c2c,
                            Pointer, data_1048cf60, data_1048cf5c, data_10165c1c,
                            Pointer, data_10485ed8, data_10486e88, data_10165c0c,
                            Pointer, data_10485ed0, data_10486d38, data_10165bfc);

extern "C" bool fn_0292071c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
