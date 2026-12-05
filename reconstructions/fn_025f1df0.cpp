#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048be38, data_1048be34, data_100f1e6c,
                            Pointer, data_1048b788, data_1048b78c, data_100f1e5c,
                            Pointer, data_1048b5e0, data_1048b5e4, data_100f1e3c,
                            Token, data_10485ed8, data_10486e88, data_100f1e2c,
                            Token, data_10485ed0, data_10486d38, data_100f1e1c);

extern "C" bool fn_025f1df0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
