#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

typedef int s32;

extern "C" int fn_02da25a8(void*, void*);

namespace {
struct Owner {
    char padding_0[0x914];
    void* key;
    char padding_918[0x19B8 - 0x918];
    s32 expected;
};
struct Holder {
    Owner* owner;
};
} // namespace

extern "C" s32 fn_02c722ec(void** holder) {
    Owner* owner;

    owner = ((Holder*)holder)->owner;
    return (owner->expected ^ fn_02da25a8(owner, owner->key)) == 0;
}

extern "C" bool fn_02c7392c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02c73938(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02c73944(void* p) { return false; }

extern "C" bool fn_02c7394c(void* p) { return false; }

extern "C" bool fn_02c73954(void* p) { return true; }

extern "C" bool fn_02c7395c(void* p) { return true; }

extern "C" bool fn_02c73964(void* p) { return false; }

extern "C" bool fn_02c7396c(void* p) { return false; }

extern "C" bool fn_02c73974(void* p) { return true; }

extern "C" void* fn_02c73980(void*, void*) { return 0; }

extern "C" int fn_02c73988(const void*) { return 0; }

extern "C" bool fn_02c73990(void* p) { return true; }

extern "C" void* fn_02c73998(const void*) { return 0; }

extern "C" bool fn_02c739a0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02c739b4(void*) {}

extern "C" void* fn_02c739b8(const void*, unsigned int) { return 0; }

extern "C" bool fn_02c739c0(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_1048fea0, data_10490f1c, data_101cadf0, Pointer,
                            data_1048999c, data_104899a0, data_101cade0, Pointer, data_10487130,
                            data_10487158, data_101cadd0, Token, data_10485ed4, data_10486d3c,
                            data_101cadc0, Token, data_10485ed0, data_10486d38, data_101cadb0);

extern "C" bool fn_02c739c8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
