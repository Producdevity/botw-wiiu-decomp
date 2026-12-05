#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0223e5b0(void* p) { return (char*)p + 16; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_021ead54(void*, const void*);

extern "C" unsigned char data_1005f520[];

extern "C" void* fn_0223e5b8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(48);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_021ead54(storage, a);
    *(const void**)((char*)storage + 12) = data_1005f520;
    *(unsigned*)((char*)storage + 40) = 0;
    *(unsigned*)((char*)storage + 44) = 0;
    return storage;
}

extern "C" void fn_021eadec(void* object, unsigned flags);

extern "C" void fn_0223e628(void* object, unsigned flags) {
    teardown::destroy<fn_021eadec, 0, 0>(object, flags);
}

extern "C" unsigned char data_1005f470[];

extern "C" unsigned char data_1005f480[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_021eb0e8(void*);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" void fn_030ea164(void*, void*, void*);

extern "C" void fn_0223e68c(void* self) {
    SafeString key;
    if (true) {
        fn_021eb0e8(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1005f470;
        fn_030e9d18(self, (char*)self + 40, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1005f480;
    }
    fn_030ea164(self, (char*)self + 44, &key);
}

extern "C" unsigned data_104aeaa0;

extern "C" float data_104aeaa4;

extern "C" float data_104aeaa8;

extern "C" unsigned data_104aeaac;

extern "C" const float data_1005f518;

extern "C" const float data_1005f51c;

extern "C" void fn_0223e7dc() {
    data_104aeaa0 = 0;
    data_104aeaa4 = data_1005f518;
    data_104aeaa8 = data_1005f51c;
    data_104aeaac = 0x8004efu;
}

extern "C" bool fn_0223e81c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0223e828(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0223e834(void*) { return false; }

extern "C" bool fn_0223e83c(void*) { return false; }

extern "C" bool fn_0223e844(void* p) { return true; }

extern "C" bool fn_0223e84c(void* p) { return false; }

extern "C" bool fn_0223e854(void* p) { return false; }

extern "C" bool fn_0223e85c(void*) { return true; }

extern "C" void fn_0223e864(void*) {}

extern "C" void* fn_0223e868(void*, void*) { return 0; }

extern "C" int fn_0223e870(const void*) { return 0; }

extern "C" bool fn_0223e878(void*, void*, void*) { return true; }

extern "C" void* fn_0223e880(const void*) { return 0; }

extern "C" bool fn_0223e888(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0223e89c(void*) {}

extern "C" void* fn_0223e8a0(const void*, unsigned int) { return 0; }

extern "C" bool fn_0223e8a8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488f80, data_10488f84, data_1005f460, Pointer,
                            data_1048888c, data_10488890, data_1005f450, Pointer, data_10485ed4,
                            data_10486d3c, data_1005f440, Pointer, data_10485ed0, data_10486d38,
                            data_1005f430);

extern "C" bool fn_0223e8b0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
