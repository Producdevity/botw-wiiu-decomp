#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN5(Chain,
                            Pointer, data_104920ec, data_104920f0, data_10240584,
                            Pointer, data_10486708, data_10486fec, data_10240574,
                            Pointer, data_10486700, data_10486f80, data_10240564,
                            Token, data_104866fc, data_10486f7c, data_10240554,
                            Token, data_104866f8, data_10486f78, data_102404ac);

extern "C" bool fn_02faf008(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
