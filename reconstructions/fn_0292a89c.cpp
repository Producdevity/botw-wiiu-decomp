#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048df3c, data_1048df40, data_1016823c,
                            Pointer, data_1048cf60, data_1048cf5c, data_1016822c,
                            Pointer, data_10485ed8, data_10486e88, data_1016821c,
                            Pointer, data_10485ed0, data_10486d38, data_1016820c);

extern "C" bool fn_0292a89c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
