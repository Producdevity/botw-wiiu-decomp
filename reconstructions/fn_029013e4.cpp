#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048dcbc, data_1048dcc0, data_1015f828,
                            Pointer, data_1048c708, data_1048c70c, data_1015f818,
                            Pointer, data_1048c700, data_1048c704, data_1015f808,
                            Token, data_10485ed8, data_10486e88, data_1015f7f8,
                            Token, data_10485ed0, data_10486d38, data_1015f7e8);

extern "C" bool fn_029013e4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
