#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048cf84, data_1048cf88, data_10135938,
                            Pointer, data_1048cba0, data_1048cba4, data_10135928,
                            Pointer, data_1048b288, data_1048b284, data_10135908,
                            Token, data_10485ed8, data_10486e88, data_101358f8,
                            Token, data_10485ed0, data_10486d38, data_101358e8);

extern "C" bool fn_027e3c00(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
