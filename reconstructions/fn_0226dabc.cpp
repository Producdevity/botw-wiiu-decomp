#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_1048927c, data_10489280, data_10067f50,
                            Pointer, data_10489274, data_10489278, data_10067f40,
                            Pointer, data_10485ed4, data_10486d3c, data_10067f30,
                            Pointer, data_10485ed0, data_10486d38, data_10067f20);

extern "C" bool fn_0226dabc(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
