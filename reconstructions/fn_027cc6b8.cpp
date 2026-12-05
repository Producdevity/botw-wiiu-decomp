#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048cee8, data_1048ceec, data_10132a34,
                            Pointer, data_1048b304, data_1048b308, data_10132a24,
                            Pointer, data_10485ed8, data_10486e88, data_10132a14,
                            Pointer, data_10485ed0, data_10486d38, data_10132a04);

extern "C" bool fn_027cc6b8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
