#include "botw/teardown.h"
#include "botw/lookup_payload.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_021c9aa0(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021c9b8c(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_021c9be0(void* p) { return true; }

extern "C" float data_10044d50;

extern "C" void fn_021c9be8(void* object) { *(float*)((char*)object + 28) = data_10044d50; }

extern "C" unsigned data_104a9a54;

extern "C" float data_104a9a58;

extern "C" float data_104a9a5c;

extern "C" unsigned data_104a9a60;

extern "C" const float data_10044d6c;

extern "C" const float data_10044d70;

extern "C" void fn_021ca030() {
    data_104a9a54 = 0;
    data_104a9a58 = data_10044d6c;
    data_104a9a5c = data_10044d70;
    data_104a9a60 = 0x8004efu;
}

extern "C" bool fn_021ca070(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_021ca0b4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021ca0c0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021ca0cc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021ca0d8(void* p) { return false; }

extern "C" bool fn_021ca0e0(void* p) { return false; }

extern "C" bool fn_021ca0e8(void* p) { return true; }

extern "C" bool fn_021ca0f0(void* p) { return false; }

extern "C" bool fn_021ca0f8(void* p) { return false; }

extern "C" bool fn_021ca100(void* p) { return true; }

extern "C" void* fn_021ca10c(void*, void*) { return 0; }

extern "C" int fn_021ca114(const void*) { return 0; }

extern "C" bool fn_021ca11c(void* p) { return true; }

extern "C" void* fn_021ca124(const void*) { return 0; }

extern "C" bool fn_021ca12c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021ca140(void*) {}

extern "C" void* fn_021ca144(const void*, unsigned int) { return 0; }

extern "C" bool fn_021ca48c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104885d8, data_104885dc, data_10044d40, Token,
                            data_10485ed4, data_10486d3c, data_10044d30, Token, data_10485ed0,
                            data_10486d38, data_10044d20);

extern "C" bool fn_021ca494(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
