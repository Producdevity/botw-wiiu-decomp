#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048e114, data_1048e110, data_1016ce58,
                            Pointer, data_1048be28, data_1048be24, data_1016ce48,
                            Pointer, data_1048bc40, data_1048bc44, data_1016ce38,
                            Token, data_10485ed8, data_10486e88, data_1016ce28,
                            Token, data_10485ed0, data_10486d38, data_1016ce18);

extern "C" bool fn_0294ae7c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
