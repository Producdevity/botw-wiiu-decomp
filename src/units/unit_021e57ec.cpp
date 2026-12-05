#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" int data_1004b8e0;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_021e5668(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = &data_1004b8e0;
    void* member = (char*)storage + 16;
    if (!member) {
        member = fn_0308e578(8);
        if (!member)
            return storage;
    }
    {
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + 0) = data_10263a00;
    }
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021e56fc(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_021e5750(void* p) { return true; }

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" unsigned char data_1004b8c8[];

extern "C" void fn_021e57ac(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1004b8c8;
    }
    fn_030e9aa8(self, (char*)self + 16, &key);
}

extern "C" unsigned data_104aab9c;

extern "C" float data_104aaba0;

extern "C" float data_104aaba4;

extern "C" unsigned data_104aaba8;

extern "C" const float data_1004b8d8;

extern "C" const float data_1004b8dc;

extern "C" void fn_021e57ec() {
    data_104aab9c = 0;
    data_104aaba0 = data_1004b8d8;
    data_104aaba4 = data_1004b8dc;
    data_104aaba8 = 0x8004efu;
}

extern "C" bool fn_021e582c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021e5838(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021e5844(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021e5850(void* p) { return false; }

extern "C" bool fn_021e5858(void* p) { return false; }

extern "C" bool fn_021e5860(void* p) { return true; }

extern "C" bool fn_021e5868(void* p) { return false; }

extern "C" bool fn_021e5870(void* p) { return false; }

extern "C" bool fn_021e5878(void* p) { return true; }

extern "C" void* fn_021e5884(void*, void*) { return 0; }

extern "C" int fn_021e588c(const void*) { return 0; }

extern "C" bool fn_021e5894(void* p) { return true; }

extern "C" void* fn_021e589c(const void*) { return 0; }

extern "C" bool fn_021e58a4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021e58b8(void*) {}

extern "C" void* fn_021e58bc(const void*, unsigned int) { return 0; }

extern "C" bool fn_021e58c4(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488814, data_10488818, data_1004b8b8, Token,
                            data_10485ed4, data_10486d3c, data_1004b8a8, Token, data_10485ed0,
                            data_10486d38, data_1004b898);

extern "C" bool fn_021e58cc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
