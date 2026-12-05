#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d680, data_1048d684, data_101462c4,
                            Pointer, data_1048b248, data_1048b244, data_101462b4,
                            Pointer, data_10485ed8, data_10486e88, data_101462a4,
                            Pointer, data_10485ed0, data_10486d38, data_10146294);

extern "C" bool fn_028519bc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
