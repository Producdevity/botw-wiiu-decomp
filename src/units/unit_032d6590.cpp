#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_102a9c24[];

extern "C" void* fn_032d62d4(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_102a9c24;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_032d6338(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_032d638c(void*, void*) { return true; }

namespace {
struct OwnerModeContext {
    void* owner;
};
} // namespace

extern "C" void* fn_037966a8(void* context);

extern "C" void fn_0344a898(void*, void*);

extern "C" void fn_032d6394(void* context) {
    void* state = fn_037966a8(static_cast<OwnerModeContext*>(context)->owner);
    if (state) {
        unsigned mode = 3;
        fn_0344a898(state, &mode);
    }
}

extern "C" void fn_032d6588(void*) {}

extern "C" unsigned data_1054d424;

extern "C" float data_1054d428;

extern "C" float data_1054d42c;

extern "C" unsigned data_1054d430;

extern "C" const float data_102a9c1c;

extern "C" const float data_102a9c20;

extern "C" void fn_032d6590() {
    data_1054d424 = 0;
    data_1054d428 = data_102a9c1c;
    data_1054d42c = data_102a9c20;
    data_1054d430 = 0x8004efu;
}

extern "C" bool fn_032d65d0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_032d65dc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_032d65e8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032d65f4(void*) { return false; }

extern "C" bool fn_032d65fc(void*) { return false; }

extern "C" bool fn_032d6604(void* p) { return true; }

extern "C" bool fn_032d660c(void* p) { return false; }

extern "C" bool fn_032d6614(void* p) { return false; }

extern "C" bool fn_032d661c(void*) { return true; }

extern "C" void fn_032d6624(void*) {}

extern "C" void* fn_032d6628(void*, void*) { return 0; }

extern "C" int fn_032d6630(const void*) { return 0; }

extern "C" bool fn_032d6638(void*, void*, void*) { return true; }

extern "C" void* fn_032d6640(const void*) { return 0; }

extern "C" bool fn_032d6648(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_032d665c(void*) {}

extern "C" void* fn_032d6660(const void*, unsigned int) { return 0; }

extern "C" bool fn_032d6668(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_104900e4, data_10492d1c, data_102a9bfc, Token,
                            data_10485ed4, data_10486d3c, data_102a9bec, Token, data_10485ed0,
                            data_10486d38, data_102a9bdc);

extern "C" bool fn_032d6670(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
