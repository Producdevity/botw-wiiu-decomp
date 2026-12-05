#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_10487f40, data_10487f44, data_10032f28,
                            Pointer, data_10487f38, data_10487f3c, data_10032f18,
                            Pointer, data_10485ed4, data_10486d3c, data_10032ee0,
                            Pointer, data_10485ed0, data_10486d38, data_10032ed0);

extern "C" bool fn_021648a8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
