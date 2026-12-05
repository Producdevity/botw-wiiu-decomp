#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02270554(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" int data_1006896c;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_0210e57c(void* storage, const void* arg);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02270560(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(132);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0210e57c(storage, a);
    *(const void**)((char*)storage + 12) = &data_1006896c;
    *(int*)((char*)storage + 120) = 0;
    void* field = (char*)storage + 120;
    void* member = (char*)field + 4;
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

extern "C" void fn_020f4538(void* object, unsigned flags);

extern "C" void fn_02270600(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_020f4538, 0, 0>(object, release_flags);
}

extern "C" void fn_0210e5e4(void* context);

extern "C" void fn_02270654(void* context);

extern "C" void fn_02270744(void* context) {
    __schedule_barrier();
    fn_0210e5e4(context);
    fn_02270654(context);
}

extern "C" unsigned char data_10068954[];

extern "C" unsigned char data_1006895c[];

extern "C" void fn_0210e63c(void*);

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_02270778(void* self) {
    SafeString key;
    if (true) {
        fn_0210e63c(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10068954;
        fn_030e9b44(self, (char*)self + 120, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1006895c;
    }
    fn_030e9aa8(self, (char*)self + 124, &key);
}

extern "C" unsigned data_104b1854;

extern "C" float data_104b1858;

extern "C" float data_104b185c;

extern "C" unsigned data_104b1860;

extern "C" const float data_10068964;

extern "C" const float data_10068968;

extern "C" void fn_022707f4() {
    data_104b1854 = 0;
    data_104b1858 = data_10068964;
    data_104b185c = data_10068968;
    data_104b1860 = 0x8004efu;
}

extern "C" bool fn_02270834(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02270840(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0227084c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02270858(void* p) { return false; }

extern "C" bool fn_02270860(void* p) { return false; }

extern "C" bool fn_02270868(void* p) { return true; }

extern "C" bool fn_02270870(void* p) { return false; }

extern "C" bool fn_02270878(void* p) { return false; }

extern "C" bool fn_02270880(void* p) { return true; }

extern "C" void* fn_0227088c(void*, void*) { return 0; }

extern "C" int fn_02270894(const void*) { return 0; }

extern "C" bool fn_0227089c(void* p) { return true; }

extern "C" void* fn_022708a4(const void*) { return 0; }

extern "C" bool fn_022708ac(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022708c0(void*) {}

extern "C" void* fn_022708c4(const void*, unsigned int) { return 0; }

extern "C" bool fn_022708cc(void*, const void*) { return true; }

extern "C" float fn_022708d4(void* p) { return *(float*)(*(char**)((char*)p + 20) + 0); }

DECLARE_RUNTIME_TYPE_CHAIN7(RuntimeType_022708e0, Token, data_104892b8, data_104892bc,
                            data_10068934, Token, data_10487914, data_10487918, data_10068924,
                            Pointer, data_104878a8, data_104878a4, data_10068914, Token,
                            data_104877a8, data_104877a4, data_10068904, Token, data_104877a0,
                            data_1048779c, data_100688f4, Pointer, data_10485ed4, data_10486d3c,
                            data_100688e4, Token, data_10485ed0, data_10486d38, data_100688d4);

extern "C" bool fn_022708e0(const void*, const RuntimeTag* other) {
    return RuntimeType_022708e0::isDerivedFrom(other);
}
