#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048df2c, data_1048df30, data_10167f4c,
                            Pointer, data_1048cf60, data_1048cf5c, data_10167f3c,
                            Pointer, data_10485ed8, data_10486e88, data_10167f2c,
                            Pointer, data_10485ed0, data_10486d38, data_10167f1c);

extern "C" bool fn_02929de4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
