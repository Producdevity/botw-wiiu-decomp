#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048c868, data_1048c864, data_1011adc8,
                            Pointer, data_1048bc40, data_1048bc44, data_1011ada8,
                            Pointer, data_10485ed8, data_10486e88, data_1011ad98,
                            Pointer, data_10485ed0, data_10486d38, data_1011ad88);

extern "C" bool fn_02711c08(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
