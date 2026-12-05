#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048cadc, data_1048cae0, data_10121fb8,
                            Pointer, data_1048ba50, data_1048ba54, data_10121fa8,
                            Pointer, data_10485ed8, data_10486e88, data_10121f98,
                            Pointer, data_10485ed0, data_10486d38, data_10121f88);

extern "C" bool fn_02742170(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
