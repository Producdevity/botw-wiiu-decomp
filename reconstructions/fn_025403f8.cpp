#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048b7d0, data_1048b7cc, data_100d9e8c,
                            Pointer, data_1048a784, data_1048b7c8, data_100d9e7c,
                            Pointer, data_10485ed8, data_10486e88, data_100d9e6c,
                            Pointer, data_10485ed0, data_10486d38, data_100d9e5c);

extern "C" bool fn_025403f8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
