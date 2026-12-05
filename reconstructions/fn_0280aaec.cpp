#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d1d0, data_1048d1cc, data_1013ad54,
                            Pointer, data_1048d0d8, data_1048d0dc, data_1013ad44,
                            Pointer, data_10485ed8, data_10486e88, data_1013ad34,
                            Pointer, data_10485ed0, data_10486d38, data_1013ad24);

extern "C" bool fn_0280aaec(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
