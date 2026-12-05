#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_03348a9c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void fn_03348bf4(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_03348cbc(void* p) { return true; }

extern "C" unsigned data_1054e03c;

extern "C" float data_1054e040;

extern "C" float data_1054e044;

extern "C" unsigned data_1054e048;

extern "C" const float data_102b47c4;

extern "C" const float data_102b47c8;

extern "C" void fn_03349eac() {
    data_1054e03c = 0;
    data_1054e040 = data_102b47c4;
    data_1054e044 = data_102b47c8;
    data_1054e048 = 0x8004efu;
}

extern "C" bool fn_03349eec(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_03349f30(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_03349f74(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_03349f80(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_03349f8c(void* p) { return false; }

extern "C" bool fn_03349f94(void* p) { return false; }

extern "C" bool fn_03349f9c(void* p) { return true; }

extern "C" bool fn_03349fa4(void* p) { return false; }

extern "C" bool fn_03349fac(void* p) { return false; }

extern "C" bool fn_03349fb4(void* p) { return true; }

extern "C" void* fn_03349fc0(void*, void*) { return 0; }

extern "C" int fn_03349fc8(const void*) { return 0; }

extern "C" bool fn_03349fd0(void* p) { return true; }

extern "C" void* fn_03349fd8(const void*) { return 0; }

extern "C" bool fn_03349fe0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_03349ff4(void*) {}

extern "C" void* fn_03349ff8(const void*, unsigned int) { return 0; }

extern "C" bool fn_0334a320(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10490028, data_10493260, data_102b46ac, Token,
                            data_10485ed4, data_10486d3c, data_102b469c, Token, data_10485ed0,
                            data_10486d38, data_102b468c);

extern "C" bool fn_0334a328(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
