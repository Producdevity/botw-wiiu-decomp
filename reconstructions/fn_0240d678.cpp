#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048aa6c, data_1048aa70, data_100ac550,
                            Pointer, data_10489698, data_1048969c, data_100ac540,
                            Pointer, data_10485ed4, data_10486d3c, data_100ac530,
                            Pointer, data_10485ed0, data_10486d38, data_100ac520);

extern "C" bool fn_0240d678(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
