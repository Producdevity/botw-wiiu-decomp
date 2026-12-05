#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048de9c, data_1048dea0, data_10166364,
                            Pointer, data_1048cf60, data_1048cf5c, data_10166354,
                            Pointer, data_10485ed8, data_10486e88, data_10166344,
                            Pointer, data_10485ed0, data_10486d38, data_10166334);

extern "C" bool fn_02921aa4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
