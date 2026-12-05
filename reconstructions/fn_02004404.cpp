#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10486468, data_1048646c, data_100011e0,
                            Pointer, data_10485ce0, data_10485ce4, data_100011d0,
                            Pointer, data_10485cd8, data_10485cdc, data_100011c0,
                            Pointer, data_10485cd0, data_10485cd4, data_100011b0);

extern "C" bool fn_02004404(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
