#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048e2e8, data_1048e2ec, data_10173a78,
                            Pointer, data_1048b878, data_1048b87c, data_10173a68,
                            Pointer, data_1048b854, data_1048b850, data_10173a58,
                            Token, data_10485ed8, data_10486e88, data_10173a48,
                            Token, data_10485ed0, data_10486d38, data_10173a38);

extern "C" bool fn_02980398(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
