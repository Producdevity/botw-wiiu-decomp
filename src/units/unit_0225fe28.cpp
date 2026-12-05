#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void fn_023e7b48(void* object, unsigned flags);

extern "C" void fn_0225fa00(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_023e7b48, 0, 0>(object, release_flags);
}

extern "C" unsigned char data_10065444[];

extern "C" unsigned char data_1006543c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_023e7dac(void*);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

extern "C" void fn_0225fcc4(void* self) {
    SafeString key;
    if (true) {
        fn_023e7dac(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10065444;
        fn_030e9aa8(self, (char*)self + 24, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1006543c;
    }
    fn_030e9aa8(self, (char*)self + 32, &key);
}

extern "C" unsigned data_104b0b18;

extern "C" float data_104b0b1c;

extern "C" float data_104b0b20;

extern "C" unsigned data_104b0b24;

extern "C" const float data_10065460;

extern "C" const float data_10065464;

extern "C" void fn_0225fe28() {
    data_104b0b18 = 0;
    data_104b0b1c = data_10065460;
    data_104b0b20 = data_10065464;
    data_104b0b24 = 0x8004efu;
}

extern "C" bool fn_0225fe68(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0225fe74(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0225fe80(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0225fe8c(void* p) { return false; }

extern "C" bool fn_0225fe94(void* p) { return false; }

extern "C" bool fn_0225fe9c(void* p) { return true; }

extern "C" bool fn_0225fea4(void* p) { return false; }

extern "C" bool fn_0225feac(void* p) { return false; }

extern "C" bool fn_0225feb4(void* p) { return true; }

extern "C" void* fn_0225fec0(void*, void*) { return 0; }

extern "C" int fn_0225fec8(const void*) { return 0; }

extern "C" bool fn_0225fed0(void* p) { return true; }

extern "C" void* fn_0225fed8(const void*) { return 0; }

extern "C" bool fn_0225fee0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0225fef4(void*) {}

extern "C" void* fn_0225fef8(const void*, unsigned int) { return 0; }

extern "C" bool fn_0225ff00(void*, const void*) { return true; }
