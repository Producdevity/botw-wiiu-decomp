#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_10486734, data_10488424, data_10242c40,
                            Pointer, data_10486708, data_10486fec, data_10242c30,
                            Pointer, data_10486700, data_10486f80, data_10242c20,
                            Token, data_104866fc, data_10486f7c, data_10242c10,
                            Token, data_104866f8, data_10486f78, data_10242a00);

extern "C" bool fn_02fc6be4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
