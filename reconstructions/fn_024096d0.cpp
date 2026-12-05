#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048aa50, data_1048aa54, data_100abd60,
                            Pointer, data_1048aa48, data_1048aa4c, data_100abd50,
                            Pointer, data_104879ac, data_104879a8, data_100abd40,
                            Token, data_10485ed4, data_10486d3c, data_100abd30,
                            Token, data_10485ed0, data_10486d38, data_100abd20);

extern "C" bool fn_024096d0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
