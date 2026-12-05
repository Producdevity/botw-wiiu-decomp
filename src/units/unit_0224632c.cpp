#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022460b0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" bool fn_0224610c(void* p) { return true; }

extern "C" void fn_022c53a0(void*);

extern "C" void fn_030ea2cc(void*);

extern "C" int fn_03794838(void*, void*, void*);

extern "C" void fn_02246260(void* object) {
    fn_022c53a0(object);
    if (fn_03794838(object, 0, 0) != 0) {
        fn_030ea2cc(object);
    }
}

extern "C" unsigned char data_100602a4[];

extern "C" unsigned char data_100602ac[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_022c4d7c(void*);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_022462b0(void* self) {
    SafeString key;
    if (true) {
        fn_022c4d7c(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100602a4;
        fn_030e9aa8(self, (char*)self + 92, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100602ac;
    }
    fn_030e9aa8(self, (char*)self + 100, &key);
}

extern "C" bool fn_02246554(void* p) { return (*(unsigned char*)((char*)p + 11) >> 1) & 1; }

extern "C" bool fn_02246560(void* p) { return false; }

extern "C" bool fn_02246568(void* p) { return false; }

extern "C" bool fn_02246570(void* p) { return true; }

extern "C" bool fn_02246578(void* p) { return false; }

extern "C" bool fn_02246580(void* p) { return false; }

extern "C" bool fn_02246588(void* p) { return true; }

extern "C" void* fn_02246594(void*, void*) { return 0; }

extern "C" int fn_0224659c(const void*) { return 0; }

extern "C" bool fn_022465a4(void* p) { return true; }

extern "C" void* fn_022465ac(const void*) { return 0; }

extern "C" bool fn_022465b4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022465c8(void*) {}

extern "C" void* fn_022465cc(const void*, unsigned int) { return 0; }

extern "C" bool fn_022465d4(void*, const void*) { return true; }

extern "C" bool fn_022465e0(void* p) { return true; }

extern "C" bool fn_022465f4(void* p) { return true; }
