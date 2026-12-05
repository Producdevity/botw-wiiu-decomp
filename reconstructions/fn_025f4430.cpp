#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048be48, data_1048be44, data_100f2410,
                            Pointer, data_1048bc20, data_1048bc24, data_100f2400,
                            Pointer, data_10485ed8, data_10486e88, data_100f23f0,
                            Pointer, data_10485ed0, data_10486d38, data_100f23e0);

extern "C" bool fn_025f4430(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
