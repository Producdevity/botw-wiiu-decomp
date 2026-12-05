#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10492140, data_10492144, data_1024bed8,
                            Pointer, data_10486708, data_10486fec, data_1024bec8,
                            Pointer, data_10486700, data_10486f80, data_1024beb8,
                            Token, data_104866fc, data_10486f7c, data_1024bea8,
                            Token, data_104866f8, data_10486f78, data_1024bd00);

extern "C" bool fn_02ffdaec(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
