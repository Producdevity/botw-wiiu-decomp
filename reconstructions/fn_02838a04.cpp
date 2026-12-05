#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048d4e0, data_1048d4e4, data_101420c0,
                            Pointer, data_1048d4c4, data_1048d4c8, data_101420a0,
                            Pointer, data_10486fb0, data_1048d4a0, data_10142090,
                            Token, data_10485ed8, data_10486e88, data_10142080,
                            Token, data_10485ed0, data_10486d38, data_10142070);

extern "C" bool fn_02838a04(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
