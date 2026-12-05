#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048e0c0, data_1048e0c4, data_1016bc68,
                            Pointer, data_1048b3b8, data_1048b3bc, data_1016bc58,
                            Pointer, data_10485ed8, data_10486e88, data_1016bc48,
                            Pointer, data_10485ed0, data_10486d38, data_1016bc38);

extern "C" bool fn_0293f4ac(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
