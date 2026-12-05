#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048be28, data_1048be24, data_100f1898,
                            Pointer, data_1048bc40, data_1048bc44, data_100f1878,
                            Pointer, data_10485ed8, data_10486e88, data_100f1868,
                            Pointer, data_10485ed0, data_10486d38, data_100f1858);

extern "C" bool fn_025edf44(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
