#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048dda4, data_1048dda8, data_101634ac,
                            Pointer, data_1048dd74, data_1048dd78, data_1016349c,
                            Pointer, data_10485ed8, data_10486e88, data_1016348c,
                            Pointer, data_10485ed0, data_10486d38, data_1016347c);

extern "C" bool fn_02914c0c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
