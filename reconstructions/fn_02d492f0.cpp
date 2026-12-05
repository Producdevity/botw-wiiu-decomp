#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_10487000, data_10487e94, data_101e4470,
                            Token, data_104867b0, data_104868dc, data_101e4460,
                            Token, data_104867ac, data_104868d8, data_101e43d8);

extern "C" bool fn_02d492f0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
