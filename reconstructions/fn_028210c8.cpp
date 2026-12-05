#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d378, data_1048d37c, data_1013ec40,
                            Pointer, data_1048b1d4, data_1048b1d8, data_1013ec30,
                            Pointer, data_10485ed8, data_10486e88, data_1013ec20,
                            Pointer, data_10485ed0, data_10486d38, data_1013ec10);

extern "C" bool fn_028210c8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
