#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_1004c648[];

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0379468c(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_021e8910(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(28);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1004c648;
    void* member = (char*)storage + 16;
    if (!member)
        member = fn_0308e578(8);
    if (member) {
        int offset = 0;
        *(const void**)((char*)member + 4) = &data_10263910;
        *(const void**)((char*)member + offset) = data_10263a00;
    }
    *(unsigned char*)((char*)storage + 24) = 0;
    return storage;
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_021e89ac(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_021e8a00(void* p) { return true; }

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" unsigned char data_1004c634[];

extern "C" void fn_021e8ca0(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1004c634;
    }
    fn_030e9aa8(self, (char*)self + 16, &key);
}

extern "C" unsigned data_104aac44;

extern "C" float data_104aac48;

extern "C" float data_104aac4c;

extern "C" unsigned data_104aac50;

extern "C" const float data_1004c640;

extern "C" const float data_1004c644;

extern "C" void fn_021e8ce0() {
    data_104aac44 = 0;
    data_104aac48 = data_1004c640;
    data_104aac4c = data_1004c644;
    data_104aac50 = 0x8004efu;
}

extern "C" bool fn_021e8d20(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021e8d2c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021e8d38(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_021e8d44(void* p) { return false; }

extern "C" bool fn_021e8d4c(void* p) { return false; }

extern "C" bool fn_021e8d54(void* p) { return true; }

extern "C" bool fn_021e8d5c(void* p) { return false; }

extern "C" bool fn_021e8d64(void* p) { return false; }

extern "C" bool fn_021e8d6c(void* p) { return true; }

extern "C" void* fn_021e8d78(void*, void*) { return 0; }

extern "C" int fn_021e8d80(const void*) { return 0; }

extern "C" bool fn_021e8d88(void* p) { return true; }

extern "C" void* fn_021e8d90(const void*) { return 0; }

extern "C" bool fn_021e8d98(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021e8dac(void*) {}

extern "C" void* fn_021e8db0(const void*, unsigned int) { return 0; }

extern "C" bool fn_021e8db8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10488854, data_10488858, data_1004c61c, Token,
                            data_10485ed4, data_10486d3c, data_1004c60c, Token, data_10485ed0,
                            data_10486d38, data_1004c5fc);

extern "C" bool fn_021e8dd0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
