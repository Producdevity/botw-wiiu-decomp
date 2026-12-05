#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048fbd4, data_10492900, data_102999bc,
                            Pointer, data_1048fbc0, data_104928f8, data_102999ac,
                            Pointer, data_10485ed4, data_10486d3c, data_1029999c,
                            Pointer, data_10485ed0, data_10486d38, data_1029998c);

extern "C" bool fn_03261004(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
