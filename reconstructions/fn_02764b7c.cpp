#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048cc58, data_1048cc5c, data_10127aa8,
                            Pointer, data_1048b8a4, data_1048b8a0, data_10127a70,
                            Pointer, data_10485ed8, data_10486e88, data_10127a60,
                            Pointer, data_10485ed0, data_10486d38, data_10127a50);

extern "C" bool fn_02764b7c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
