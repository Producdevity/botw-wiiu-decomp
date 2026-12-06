#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_022c2488(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_022c24dc(void* p) { return true; }

extern "C" unsigned char data_10074bcc[];

extern "C" unsigned char data_10074bf4[];

extern "C" unsigned char data_10074c04[];

extern "C" unsigned char data_10074be8[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_024468d0(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key);

struct KeepPosInWater {
    unsigned char unknown_0[44];
    void* params[4];
};

extern "C" void fn_022c29a8(KeepPosInWater* self) {
    SafeString key;
    const SafeString* k = &key;
    fn_024468d0(self);
    key.vtable = &data_10263910;
    key.string = (const char*)data_10074bcc;
    if (true) {
        fn_030e9be0(self, &self->params[0], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10074bf4;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10074c04;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10074be8;
    }
    fn_030e9aa8(self, &self->params[3], k);
}

extern "C" bool fn_022c2ab8(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_022c2ac4(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_022c2ad0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_022c2adc(void* p) { return false; }

extern "C" bool fn_022c2ae4(void* p) { return false; }

extern "C" bool fn_022c2aec(void* p) { return true; }

extern "C" bool fn_022c2af4(void* p) { return false; }

extern "C" bool fn_022c2afc(void* p) { return false; }

extern "C" bool fn_022c2b04(void* p) { return true; }

extern "C" void* fn_022c2b10(void*, void*) { return 0; }

extern "C" int fn_022c2b18(const void*) { return 0; }

extern "C" bool fn_022c2b20(void* p) { return true; }

extern "C" void* fn_022c2b28(const void*) { return 0; }

extern "C" bool fn_022c2b30(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_022c2b44(void*) {}

extern "C" void* fn_022c2b48(const void*, unsigned int) { return 0; }

extern "C" bool fn_022c2b50(void*, const void*) { return true; }
