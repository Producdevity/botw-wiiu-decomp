#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0245c95c(void*, const void*);

extern "C" unsigned char data_100bb708[];

extern "C" void* fn_0245ef94(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(60);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0245c95c(storage, a);
    *(const void**)((char*)storage + 12) = data_100bb708;
    *(unsigned*)((char*)storage + 52) = 0;
    *(unsigned*)((char*)storage + 56) = 0;
    return storage;
}

extern "C" void fn_0245ca10(void*, void*);

extern "C" void fn_0245f008(void* self, void* params) { fn_0245ca10(self, params); }

extern "C" unsigned char data_100bb6dc[];

extern "C" unsigned char data_100bb6ec[];

extern "C" const unsigned char data_10263910;

struct WaterFloatBase;

extern "C" void fn_0245cc9c(WaterFloatBase*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_0245f138(void* self) {
    SafeString key;
    if (true) {
        fn_0245cc9c((WaterFloatBase*)self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100bb6dc;
        fn_030e9be0(self, (char*)self + 52, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100bb6ec;
    }
    fn_030e9be0(self, (char*)self + 56, &key);
}

extern "C" unsigned data_104c8bb8;

extern "C" float data_104c8bbc;

extern "C" float data_104c8bc0;

extern "C" unsigned data_104c8bc4;

extern "C" const float data_100bb700;

extern "C" const float data_100bb704;

extern "C" void fn_0245f1b4() {
    data_104c8bb8 = 0;
    data_104c8bbc = data_100bb700;
    data_104c8bc0 = data_100bb704;
    data_104c8bc4 = 0x8004efu;
}

extern "C" bool fn_0245f1f4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0245f200(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0245f20c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0245f218(void* p) { return false; }

extern "C" bool fn_0245f220(void* p) { return false; }

extern "C" bool fn_0245f228(void* p) { return true; }

extern "C" bool fn_0245f230(void* p) { return false; }

extern "C" bool fn_0245f238(void* p) { return false; }

extern "C" bool fn_0245f240(void* p) { return true; }

extern "C" void* fn_0245f24c(void*, void*) { return 0; }

extern "C" int fn_0245f254(const void*) { return 0; }

extern "C" bool fn_0245f25c(void* p) { return true; }

extern "C" void* fn_0245f264(const void*) { return 0; }

extern "C" bool fn_0245f26c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0245f280(void*) {}

extern "C" void* fn_0245f284(const void*, unsigned int) { return 0; }

extern "C" bool fn_0245f28c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10488744, data_10488748, data_100bb6cc, Pointer,
                            data_104875b8, data_104875bc, data_100bb6bc, Pointer, data_10485ed4,
                            data_10486d3c, data_100bb6ac, Pointer, data_10485ed0, data_10486d38,
                            data_100bb69c);

extern "C" bool fn_0245f294(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
