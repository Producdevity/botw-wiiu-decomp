#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048cbb0, data_1048cbb4, data_10125148,
                            Pointer, data_1048cba8, data_1048cbac, data_10125138,
                            Pointer, data_10485ed8, data_10486e88, data_10125128,
                            Pointer, data_10485ed0, data_10486d38, data_10125118);

extern "C" bool fn_02758844(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
