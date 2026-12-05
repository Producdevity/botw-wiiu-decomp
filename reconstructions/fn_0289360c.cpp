#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d968, data_1048d96c, data_10150288,
                            Pointer, data_1048d958, data_1048d95c, data_10150278,
                            Pointer, data_10485ed8, data_10486e88, data_10150268,
                            Pointer, data_10485ed0, data_10486d38, data_10150258);

extern "C" bool fn_0289360c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
