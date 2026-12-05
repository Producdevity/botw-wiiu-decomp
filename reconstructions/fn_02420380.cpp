#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN4(Chain,
                            Pointer, data_104892e8, data_104892ec, data_100b045c,
                            Pointer, data_104892e0, data_104892e4, data_100b044c,
                            Pointer, data_10485ed4, data_10486d3c, data_100b043c,
                            Pointer, data_10485ed0, data_10486d38, data_100b042c);

extern "C" bool fn_02420380(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
