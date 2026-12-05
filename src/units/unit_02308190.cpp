#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02307d64(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" int data_10080164;

extern "C" const unsigned char data_10263910;

extern "C" const unsigned char data_10263a00[];

extern "C" void* fn_023066e4(void*, const void*);

extern "C" void* fn_0308e578(unsigned);

extern "C" void* fn_02307db8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(128);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_023066e4(storage, a);
    *(const void**)((char*)storage + 12) = &data_10080164;
    *(int*)((char*)storage + 116) = 0;
    void* field = (char*)storage + 116;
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

extern "C" void fn_02307e58(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" int fn_02307eb4() { return 1; }

extern "C" unsigned char data_10080150[];

extern "C" unsigned char data_10080148[];

extern "C" void fn_02306df8(void*);

extern "C" bool fn_030e9d18(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_02307ebc(void* self) {
    SafeString key;
    if (true) {
        fn_02306df8(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10080150;
        fn_030e9d18(self, (char*)self + 116, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10080148;
    }
    fn_030e9aa8(self, (char*)self + 120, &key);
}

extern "C" bool fn_02307fb0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02307fbc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02307fc8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02307fd4(void* p) { return false; }

extern "C" bool fn_02307fdc(void* p) { return false; }

extern "C" bool fn_02307fe4(void* p) { return true; }

extern "C" bool fn_02307fec(void* p) { return false; }

extern "C" bool fn_02307ff4(void* p) { return false; }

extern "C" bool fn_02307ffc(void* p) { return true; }

extern "C" void* fn_02308008(void*, void*) { return 0; }

extern "C" int fn_02308010(const void*) { return 0; }

extern "C" bool fn_02308018(void* p) { return true; }

extern "C" void* fn_02308020(const void*) { return 0; }

extern "C" bool fn_02308028(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0230803c(void*) {}

extern "C" void* fn_02308040(const void*, unsigned int) { return 0; }

extern "C" bool fn_02308048(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10489bf0, data_10489bf4, data_10080138, Pointer,
                            data_10489128, data_1048912c, data_10080128, Pointer, data_10487130,
                            data_10487158, data_10080118, Token, data_10485ed4, data_10486d3c,
                            data_10080108, Token, data_10485ed0, data_10486d38, data_100800f8);

extern "C" bool fn_02308050(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
