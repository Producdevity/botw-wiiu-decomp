#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048a208, data_1048a20c, data_10092174,
                            Pointer, data_1048a1f8, data_1048a1fc, data_10092164,
                            Pointer, data_1048a1f0, data_1048a1f4, data_10092154,
                            Token, data_10485ed4, data_10486d3c, data_10092134,
                            Token, data_10485ed0, data_10486d38, data_10092124);

extern "C" bool fn_0237182c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
