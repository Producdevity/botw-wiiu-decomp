#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d4b4, data_1048d4b8, data_101410fc,
                            Pointer, data_1048d0d8, data_1048d0dc, data_101410ec,
                            Pointer, data_10485ed8, data_10486e88, data_101410dc,
                            Pointer, data_10485ed0, data_10486d38, data_101410cc);

extern "C" bool fn_028331b8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
