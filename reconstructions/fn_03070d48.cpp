#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104915f4, data_104915f8, data_1025c8dc,
                            Pointer, data_104867c8, data_1049160c, data_1025c8cc,
                            Pointer, data_10485eec, data_104868ec, data_1025c89c,
                            Pointer, data_10485ee8, data_10486a8c, data_1025c88c);

extern "C" bool fn_03070d48(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
