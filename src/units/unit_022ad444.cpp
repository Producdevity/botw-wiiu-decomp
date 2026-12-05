#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/flag_byte.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022acf6c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_022acfc0(void* p) { return true; }

extern "C" bool fn_022ad66c(const unsigned char* object) { return flag_byte::is_set<2>(object); }

extern "C" bool fn_022ad678(const unsigned char* object) { return flag_byte::is_set<1>(object); }

extern "C" bool fn_022ad684(const unsigned char* object) { return flag_byte::is_set<4>(object); }

extern "C" bool fn_022ad690(void* p) { return false; }

extern "C" bool fn_022ad698(void* p) { return false; }

extern "C" bool fn_022ad6a0(void* p) { return true; }

extern "C" bool fn_022ad6a8(void* p) { return false; }

extern "C" bool fn_022ad6b0(void* p) { return false; }

extern "C" bool fn_022ad6b8(void* p) { return true; }

extern "C" void* fn_022ad6c4(void*, void*) { return 0; }

extern "C" int fn_022ad6cc(const void*) { return 0; }

extern "C" bool fn_022ad6d4(void* p) { return true; }

extern "C" void* fn_022ad6dc(const void*) { return 0; }

extern "C" bool fn_022ad6e4(void* receiver, void* input, void*) {
    return virtual_callback_forwarding::forward_to_dispatch(receiver, input);
}

extern "C" void fn_022ad6f8(void*) {}

extern "C" void* fn_022ad6fc(const void*, unsigned int) { return 0; }

extern "C" bool fn_022ad704(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104896d0, data_104896d4, data_100728fc, Token,
                            data_10485ed4, data_10486d3c, data_100728ec, Token, data_10485ed0,
                            data_10486d38, data_100728dc);

extern "C" bool fn_022ad70c(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
