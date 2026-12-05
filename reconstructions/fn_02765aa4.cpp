#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048cc64, data_1048cc60, data_10127cb8,
                            Pointer, data_1048b5e0, data_1048b5e4, data_10127c98,
                            Pointer, data_10485ed8, data_10486e88, data_10127c88,
                            Pointer, data_10485ed0, data_10486d38, data_10127c78);

extern "C" bool fn_02765aa4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
