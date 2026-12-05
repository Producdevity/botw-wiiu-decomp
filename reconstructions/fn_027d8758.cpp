#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048cf18, data_1048cf1c, data_10133c2c,
                            Pointer, data_1048c65c, data_1048c660, data_10133c1c,
                            Pointer, data_1048b288, data_1048b284, data_10133bfc,
                            Token, data_10485ed8, data_10486e88, data_10133bec,
                            Token, data_10485ed0, data_10486d38, data_10133bdc);

extern "C" bool fn_027d8758(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
