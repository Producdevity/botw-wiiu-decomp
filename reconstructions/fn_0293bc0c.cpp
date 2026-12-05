#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048e0a0, data_1048e0a4, data_1016b35c,
                            Pointer, data_1048e09c, data_1048e098, data_1016b324,
                            Pointer, data_10485ed8, data_10486e88, data_1016b314,
                            Pointer, data_10485ed0, data_10486d38, data_1016b304);

extern "C" bool fn_0293bc0c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
