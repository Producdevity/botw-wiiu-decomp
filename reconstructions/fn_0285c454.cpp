#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048d720, data_1048d724, data_10147ddc,
                            Pointer, data_1048d718, data_1048d71c, data_10147dcc,
                            Pointer, data_10485ed8, data_10486e88, data_10147dbc,
                            Pointer, data_10485ed0, data_10486d38, data_10147dac);

extern "C" bool fn_0285c454(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
