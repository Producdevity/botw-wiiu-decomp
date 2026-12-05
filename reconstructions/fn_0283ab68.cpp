#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048d4f0, data_1048d4f4, data_101422f4,
                            Pointer, data_1048d4c4, data_1048d4c8, data_101422b4,
                            Pointer, data_10486fb0, data_1048d4a0, data_101422a4,
                            Token, data_10485ed8, data_10486e88, data_10142294,
                            Token, data_10485ed0, data_10486d38, data_10142284);

extern "C" bool fn_0283ab68(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
