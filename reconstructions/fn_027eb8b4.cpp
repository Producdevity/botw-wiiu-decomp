#include "botw/runtime_type_chain.h"

DECLARE_RUNTIME_TYPE_CHAIN3(Chain,
                            Token, data_1048d068, data_1048d06c, data_10137a2c,
                            Token, data_10485ed8, data_10486e88, data_10137a1c,
                            Token, data_10485ed0, data_10486d38, data_10137a0c);

extern "C" bool fn_027eb8b4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
