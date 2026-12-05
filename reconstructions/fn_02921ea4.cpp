#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048dea8, data_1048dea4, data_101664cc,
                            Pointer, data_1048cba8, data_1048cbac, data_101664bc,
                            Pointer, data_10485ed8, data_10486e88, data_101664ac,
                            Pointer, data_10485ed0, data_10486d38, data_1016649c);

extern "C" bool fn_02921ea4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
