#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02231908(void*, const void*);

extern "C" unsigned char data_10090e18[];

extern "C" void* fn_0236a194(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(72);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_02231908(storage, a);
    *(const void**)((char*)storage + 12) = data_10090e18;
    *(unsigned*)((char*)storage + 64) = 0;
    *(unsigned*)((char*)storage + 68) = 0;
    return storage;
}

extern "C" void fn_022319d8(void* object, unsigned flags);

extern "C" void fn_0236a204(void* object, unsigned flags) {
    teardown::destroy<fn_022319d8, 0, 0>(object, flags);
}

extern "C" unsigned char data_10090de4[];

extern "C" unsigned char data_10090df8[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02232514(void*);

extern "C" void fn_030e9c7c(void*, void*, void*);

extern "C" void fn_0236a568(void* self) {
    SafeString key;
    if (true) {
        fn_02232514(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10090de4;
        fn_030e9c7c(self, (char*)self + 64, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10090df8;
    }
    fn_030e9c7c(self, (char*)self + 68, &key);
}

extern "C" bool fn_0236a82c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0236a838(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0236a844(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0236a850(void*) { return false; }

extern "C" bool fn_0236a858(void*) { return false; }

extern "C" bool fn_0236a860(void* p) { return true; }

extern "C" bool fn_0236a868(void* p) { return false; }

extern "C" bool fn_0236a870(void* p) { return false; }

extern "C" bool fn_0236a878(void*) { return true; }

extern "C" void fn_0236a880(void*) {}

extern "C" void* fn_0236a884(void*, void*) { return 0; }

extern "C" int fn_0236a88c(const void*) { return 0; }

extern "C" bool fn_0236a894(void*, void*, void*) { return true; }

extern "C" void* fn_0236a89c(const void*) { return 0; }

extern "C" bool fn_0236a8a4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0236a8b8(void*) {}

extern "C" void* fn_0236a8bc(const void*, unsigned int) { return 0; }

extern "C" bool fn_0236a8c4(void*, const void*) { return true; }
