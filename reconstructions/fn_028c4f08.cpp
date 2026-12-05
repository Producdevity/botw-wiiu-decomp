#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048daa8, data_1048daac, data_10157d54,
                            Pointer, data_1048daa0, data_1048daa4, data_10157cf4,
                            Pointer, data_10485ed8, data_10486e88, data_10157ce4,
                            Pointer, data_10485ed0, data_10486d38, data_10157cd4);

extern "C" bool fn_028c4f08(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
