#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048cc94, data_1048cc98, data_10128a08,
                            Pointer, data_1048c298, data_1048c29c, data_101289f8,
                            Pointer, data_104892c8, data_1048b1fc, data_101289e8,
                            Token, data_10485ed8, data_10486e88, data_101289d8,
                            Token, data_10485ed0, data_10486d38, data_101289c8);

extern "C" bool fn_02769088(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
