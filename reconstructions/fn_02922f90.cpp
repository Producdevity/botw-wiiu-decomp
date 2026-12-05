#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048deb8, data_1048deb4, data_10166848,
                            Pointer, data_1048b4e0, data_1048b4e4, data_10166838,
                            Pointer, data_10485ed8, data_10486e88, data_10166828,
                            Pointer, data_10485ed0, data_10486d38, data_10166818);

extern "C" bool fn_02922f90(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
