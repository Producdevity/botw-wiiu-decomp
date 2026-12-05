#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048b224, data_1048b228, data_100de7b8,
                            Pointer, data_1048b21c, data_1048b220, data_100de7a8,
                            Pointer, data_1048b214, data_1048b218, data_100de798,
                            Token, data_10485ed8, data_10486e88, data_100de788,
                            Token, data_10485ed0, data_10486d38, data_100de778);

extern "C" bool fn_0255a818(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
