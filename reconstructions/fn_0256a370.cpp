#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048ba74, data_1048ba70, data_100e1b18,
                            Pointer, data_1048b1a4, data_1048b1a8, data_100e1af8,
                            Pointer, data_10485ed8, data_10486e88, data_100e1ae8,
                            Pointer, data_10485ed0, data_10486d38, data_100e1ad8);

extern "C" bool fn_0256a370(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
