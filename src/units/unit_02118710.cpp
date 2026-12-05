#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_10025d38[];

extern "C" void* fn_0211854c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_10025d38;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021185b8(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0211860c(void*, void*) { return true; }

extern "C" void fn_021186cc(void*) {}

extern "C" void fn_030ea284(void*, void*, void*);

extern "C" unsigned char data_10025d20[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_021186d0(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_10025d20;
    }
    fn_030ea284(self, (char*)self + 16, &key);
}

extern "C" unsigned data_1049fb50;

extern "C" float data_1049fb54;

extern "C" float data_1049fb58;

extern "C" unsigned data_1049fb5c;

extern "C" const float data_10025d30;

extern "C" const float data_10025d34;

extern "C" void fn_02118710() {
    data_1049fb50 = 0;
    data_1049fb54 = data_10025d30;
    data_1049fb58 = data_10025d34;
    data_1049fb5c = 0x8004efu;
}

extern "C" bool fn_02118750(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0211875c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02118768(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02118774(void*) { return false; }

extern "C" bool fn_0211877c(void*) { return false; }

extern "C" bool fn_02118784(void* p) { return true; }

extern "C" bool fn_0211878c(void* p) { return false; }

extern "C" bool fn_02118794(void* p) { return false; }

extern "C" bool fn_0211879c(void*) { return true; }

extern "C" void fn_021187a4(void*) {}

extern "C" void* fn_021187a8(void*, void*) { return 0; }

extern "C" int fn_021187b0(const void*) { return 0; }

extern "C" bool fn_021187b8(void*, void*, void*) { return true; }

extern "C" void* fn_021187c0(const void*) { return 0; }

extern "C" bool fn_021187c8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021187dc(void*) {}

extern "C" void* fn_021187e0(const void*, unsigned int) { return 0; }

extern "C" bool fn_021187e8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10487a18, data_10487a1c, data_10025d00, Token,
                            data_10485ed4, data_10486d3c, data_10025cf0, Token, data_10485ed0,
                            data_10486d38, data_10025ce0);

extern "C" bool fn_021187f0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
