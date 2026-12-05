#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048db74, data_1048db70, data_101599d8,
                            Pointer, data_1048dae0, data_1048dae4, data_101599c8,
                            Pointer, data_10485ed8, data_10486e88, data_101599b8,
                            Pointer, data_10485ed0, data_10486d38, data_101599a8);

extern "C" bool fn_028d8610(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
