#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048d510, data_1048d514, data_10142870,
                            Pointer, data_1048d4c4, data_1048d4c8, data_10142820,
                            Pointer, data_10486fb0, data_1048d4a0, data_10142810,
                            Token, data_10485ed8, data_10486e88, data_10142800,
                            Token, data_10485ed0, data_10486d38, data_101427f0);

extern "C" bool fn_0283b884(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
