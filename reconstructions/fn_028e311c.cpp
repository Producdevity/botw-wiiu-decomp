#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048db90, data_1048db94, data_1015af14,
                            Pointer, data_1048d350, data_1048d354, data_1015af04,
                            Pointer, data_10485ed8, data_10486e88, data_1015aef4,
                            Pointer, data_10485ed0, data_10486d38, data_1015aee4);

extern "C" bool fn_028e311c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
