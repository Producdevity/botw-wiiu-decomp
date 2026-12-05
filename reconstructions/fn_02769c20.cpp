#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048cc9c, data_1048cca0, data_10128c84,
                            Pointer, data_1048c218, data_1048c21c, data_10128c44,
                            Pointer, data_10485ed8, data_10486e88, data_10128c34,
                            Pointer, data_10485ed0, data_10486d38, data_10128c24);

extern "C" bool fn_02769c20(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
