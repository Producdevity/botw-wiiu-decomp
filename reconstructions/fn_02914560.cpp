#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048dd94, data_1048dd98, data_101632b8,
                            Pointer, data_1048dd8c, data_1048dd90, data_101632a8,
                            Pointer, data_1048dd74, data_1048dd78, data_10163298,
                            Token, data_10485ed8, data_10486e88, data_10163288,
                            Token, data_10485ed0, data_10486d38, data_10163278);

extern "C" bool fn_02914560(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
