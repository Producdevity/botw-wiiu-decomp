#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048ce5c, data_1048ce58, data_1012efcc,
                            Pointer, data_1048bd18, data_1048bd1c, data_1012ef5c,
                            Pointer, data_10485ed8, data_10486e88, data_1012ef4c,
                            Pointer, data_10485ed0, data_10486d38, data_1012ef3c);

extern "C" bool fn_027a461c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
