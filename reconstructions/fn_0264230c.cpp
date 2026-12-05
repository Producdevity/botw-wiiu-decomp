#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c148, data_1048c14c, data_100fdff0,
                            Pointer, data_1048b490, data_1048b494, data_100fdfe0,
                            Pointer, data_10485ed8, data_10486e88, data_100fdfd0,
                            Pointer, data_10485ed0, data_10486d38, data_100fdfc0);

extern "C" bool fn_0264230c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
