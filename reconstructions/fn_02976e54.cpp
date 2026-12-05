#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048e2ac, data_1048e2b0, data_10172640,
                            Pointer, data_1048e2a8, data_1048e2a4, data_10172630,
                            Pointer, data_10485ed8, data_10486e88, data_10172620,
                            Pointer, data_10485ed0, data_10486d38, data_10172610);

extern "C" bool fn_02976e54(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
