#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b870, data_1048b874, data_100dbd90,
                            Pointer, data_1048b854, data_1048b850, data_100dbd80,
                            Pointer, data_10485ed8, data_10486e88, data_100dbd70,
                            Pointer, data_10485ed0, data_10486d38, data_100dbd60);

extern "C" bool fn_02549b50(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
