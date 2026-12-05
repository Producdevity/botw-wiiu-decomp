#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048dcb4, data_1048dcb8, data_1015f664,
                            Pointer, data_1048c65c, data_1048c660, data_1015f654,
                            Pointer, data_1048b288, data_1048b284, data_1015f644,
                            Token, data_10485ed8, data_10486e88, data_1015f634,
                            Token, data_10485ed0, data_10486d38, data_1015f624);

extern "C" bool fn_02900d54(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
