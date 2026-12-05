#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048dac0, data_1048dac4, data_1015574c,
                            Pointer, data_10488fc8, data_1048c144, data_1015573c,
                            Pointer, data_10485ed8, data_10486e88, data_1015572c,
                            Pointer, data_10485ed0, data_10486d38, data_1015571c);

extern "C" bool fn_028b2810(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
