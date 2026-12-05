#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d79c, data_1048d798, data_10149f24,
                            Pointer, data_1048c358, data_1048c354, data_10149f04,
                            Pointer, data_10485ed8, data_10486e88, data_10149ef4,
                            Pointer, data_10485ed0, data_10486d38, data_10149ee4);

extern "C" bool fn_0286e0f0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
