#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_02160644(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    __schedule_barrier();
    if (object) {
        if (unsigned char* receiver = static_cast<unsigned char*>(object))
            fn_030eb73c(receiver + 4, 2);
        if (release_flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void fn_022c53a0(void*);

extern "C" void fn_030ea2cc(void*);

extern "C" int fn_03794838(void*, void*, void*);

extern "C" void fn_02160794(void* object) {
    fn_022c53a0(object);
    if (fn_03794838(object, 0, 0) != 0) {
        fn_030ea2cc(object);
    }
}

extern "C" unsigned char data_10031e64[];

extern "C" unsigned char data_10031e78[];

extern "C" unsigned char data_10031e5c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_022c4d7c(void*);

extern "C" bool fn_030e9be0(const void*, void*, const void*);

extern "C" bool fn_030e9d18(const void*, void*, const void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" void fn_021607e4(void* self) {
    SafeString key;
    if (true) {
        if (true) {
            fn_022c4d7c(self);
            key.vtable = &data_10263910;
            key.string = (const char*)data_10031e64;
            fn_030e9be0(self, (char*)self + 92, &key);
            key.vtable = &data_10263910;
            key.string = (const char*)data_10031e78;
        }
        fn_030e9d18(self, (char*)self + 96, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10031e64;
        key.string = (const char*)data_10031e5c;
    }
    fn_030e9aa8(self, (char*)self + 100, &key);
}

extern "C" bool fn_021608d4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_021608e0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_021608ec(void* p) { return false; }

extern "C" bool fn_021608f4(void* p) { return false; }

extern "C" bool fn_021608fc(void* p) { return true; }

extern "C" bool fn_02160904(void* p) { return true; }

extern "C" bool fn_0216090c(void* p) { return false; }

extern "C" bool fn_02160914(void* p) { return false; }

extern "C" bool fn_0216091c(void* p) { return true; }

extern "C" void* fn_02160928(void*, void*) { return 0; }

extern "C" int fn_02160930(const void*) { return 0; }

extern "C" bool fn_02160938(void* p) { return true; }

extern "C" void* fn_02160940(const void*) { return 0; }

extern "C" bool fn_02160948(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0216095c(void*) {}

extern "C" void* fn_02160960(const void*, unsigned int) { return 0; }

extern "C" bool fn_02160968(void*, const void*) { return true; }

extern "C" bool fn_02160980(const unsigned char*) { return true; }
