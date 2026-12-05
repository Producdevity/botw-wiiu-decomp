#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_101b2624[];

extern "C" unsigned char data_101b261c[];

extern "C" const unsigned char data_10263910;

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" void fn_02b8efd8(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_101b2624;
        fn_030e9be0(self, (char*)self + 56, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_101b261c;
    }
    fn_030e9be0(self, (char*)self + 60, &key);
}

extern "C" bool fn_02b8f10c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02b8f118(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02b8f124(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02b8f130(void* p) { return false; }

extern "C" bool fn_02b8f138(void* p) { return false; }

extern "C" bool fn_02b8f140(void* p) { return true; }

extern "C" bool fn_02b8f148(void* p) { return false; }

extern "C" bool fn_02b8f150(void* p) { return false; }

extern "C" bool fn_02b8f158(void* p) { return true; }

extern "C" void* fn_02b8f164(void*, void*) { return 0; }

extern "C" int fn_02b8f16c(const void*) { return 0; }

extern "C" bool fn_02b8f174(void* p) { return true; }

extern "C" void* fn_02b8f17c(const void*) { return 0; }

extern "C" bool fn_02b8f184(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_02b8f198(void*) {}

extern "C" void* fn_02b8f19c(const void*, unsigned int) { return 0; }

extern "C" bool fn_02b8f1a4(void*, const void*) { return true; }

extern "C" bool fn_02b8f1ac(void* p) { return true; }

extern "C" bool fn_02b8f1b8(void* p) { return false; }

extern "C" bool fn_02b8f1c0(void* p) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048fbe0, data_10490538, data_101b25e8, Pointer,
                            data_1048fbdc, data_10490534, data_101b25d8, Pointer, data_10485ed4,
                            data_10486d3c, data_101b25c8, Pointer, data_10485ed0, data_10486d38,
                            data_101b25b8);

extern "C" bool fn_02b8f1c8(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
