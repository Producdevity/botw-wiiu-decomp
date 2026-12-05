#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048824c, data_10488250, data_1003af90,
                            Pointer, data_10488244, data_10488248, data_1003af80,
                            Pointer, data_104879f8, data_104879fc, data_1003af70,
                            Token, data_10485ed4, data_10486d3c, data_1003af50,
                            Token, data_10485ed0, data_10486d38, data_1003aed8);

extern "C" bool fn_02191188(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
