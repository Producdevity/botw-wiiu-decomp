#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048bab0, data_1048bab4, data_100e26a4,
                            Pointer, data_1048baa8, data_1048baac, data_100e2694,
                            Pointer, data_1048b8dc, data_1048b8d8, data_100e2674,
                            Token, data_10485ed8, data_10486e88, data_100e2664,
                            Token, data_10485ed0, data_10486d38, data_100e2654);

extern "C" bool fn_0256dd04(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
