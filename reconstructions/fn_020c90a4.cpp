#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104874e0, data_104874e4, data_10018458,
                            Pointer, data_104874d8, data_104874dc, data_10018448,
                            Pointer, data_10485ed4, data_10486d3c, data_10018438,
                            Pointer, data_10485ed0, data_10486d38, data_10018428);

extern "C" bool fn_020c90a4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
