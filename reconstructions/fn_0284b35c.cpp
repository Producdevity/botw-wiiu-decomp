#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d610, data_1048d614, data_10144b6c,
                            Pointer, data_1048a240, data_1048b98c, data_10144b5c,
                            Pointer, data_10485ed8, data_10486e88, data_10144b4c,
                            Pointer, data_10485ed0, data_10486d38, data_10144b3c);

extern "C" bool fn_0284b35c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
