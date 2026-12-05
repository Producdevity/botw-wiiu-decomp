#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048a074, data_1048a078, data_1008d950,
                            Pointer, data_10487364, data_10487368, data_1008d940,
                            Pointer, data_1048735c, data_10487360, data_1008d930,
                            Token, data_10485ed4, data_10486d3c, data_1008d920,
                            Token, data_10485ed0, data_10486d38, data_1008d910);

extern "C" bool fn_023577b4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
