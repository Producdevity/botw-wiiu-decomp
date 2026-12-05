#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048e3b0, data_1048e3b4, data_10177798,
                            Pointer, data_1048b714, data_1048b718, data_10177788,
                            Pointer, data_10485ed8, data_10486e88, data_10177778,
                            Pointer, data_10485ed0, data_10486d38, data_10177768);

extern "C" bool fn_029a47f4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
