#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10488e9c, data_10488ea0, data_1005bf40,
                            Pointer, data_10488e94, data_10488e98, data_1005bf30,
                            Pointer, data_10485ed4, data_10486d3c, data_1005bf20,
                            Pointer, data_10485ed0, data_10486d38, data_1005bf10);

extern "C" bool fn_0222a538(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
