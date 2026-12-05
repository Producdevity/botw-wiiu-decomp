#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_020ca270(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_020ca2c4(void* p) { return true; }

extern "C" bool fn_020cb244(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<1>(owner, output, key);
}

extern "C" bool fn_020cb288(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_020cb2cc(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_020cb310(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_020cb31c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_020cb328(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_020cb334(void* p) { return false; }

extern "C" bool fn_020cb33c(void* p) { return false; }

extern "C" bool fn_020cb344(void* p) { return true; }

extern "C" bool fn_020cb34c(void* p) { return false; }

extern "C" bool fn_020cb354(void* p) { return false; }

extern "C" bool fn_020cb35c(void* p) { return true; }

extern "C" void* fn_020cb368(void*, void*) { return 0; }

extern "C" int fn_020cb370(const void*) { return 0; }

extern "C" bool fn_020cb378(void* p) { return true; }

extern "C" void* fn_020cb380(const void*) { return 0; }

extern "C" bool fn_020cb388(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_020cb39c(void*) {}

extern "C" void* fn_020cb3a0(const void*, unsigned int) { return 0; }

extern "C" bool fn_020cba08(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104874f8, data_104874fc, data_100187b8, Token,
                            data_10485ed4, data_10486d3c, data_100187a8, Token, data_10485ed0,
                            data_10486d38, data_10018798);

extern "C" bool fn_020cba20(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
