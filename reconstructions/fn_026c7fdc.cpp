#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_1048c654, data_1048c658, data_1011200c,
                            Pointer, data_1048c64c, data_1048c650, data_10111ffc,
                            Pointer, data_1048b5e0, data_1048b5e4, data_10111fdc,
                            Token, data_10485ed8, data_10486e88, data_10111fcc,
                            Token, data_10485ed0, data_10486d38, data_10111fbc);

extern "C" bool fn_026c7fdc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
