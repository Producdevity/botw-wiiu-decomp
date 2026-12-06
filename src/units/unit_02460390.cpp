#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" unsigned char data_100bbbe4[];

extern "C" unsigned char data_100bbc00[];

extern "C" unsigned char data_100bbbcc[];

extern "C" unsigned char data_100bbc1c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0245f7c4(void*);

extern "C" bool fn_030e9be0(const void* action, void* value, const void* key);

struct Fn024602d4Self {
    unsigned char unknown_0[96];
    void* params[4];
};

extern "C" void fn_024602d4(Fn024602d4Self* self) {
    SafeString key;
    SafeString* k = &key;
    fn_0245f7c4(self);
    key.vtable = &data_10263910;
    key.string = (const char*)data_100bbbe4;
    if (true) {
        fn_030e9be0(self, &self->params[0], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100bbc00;
    }
    if (true) {
        fn_030e9be0(self, &self->params[1], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100bbbcc;
    }
    if (true) {
        fn_030e9be0(self, &self->params[2], k);
        key.vtable = &data_10263910;
        key.string = (const char*)data_100bbc1c;
    }
    fn_030e9be0(self, &self->params[3], k);
}

extern "C" unsigned data_104c8c18;

extern "C" float data_104c8c1c;

extern "C" float data_104c8c20;

extern "C" unsigned data_104c8c24;

extern "C" const float data_100bbc34;

extern "C" const float data_100bbc38;

extern "C" void fn_02460390() {
    data_104c8c18 = 0;
    data_104c8c1c = data_100bbc34;
    data_104c8c20 = data_100bbc38;
    data_104c8c24 = 0x8004efu;
}

extern "C" bool fn_024603d0(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_024603dc(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_024603e8(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_024603f4(void* p) { return false; }

extern "C" bool fn_024603fc(void* p) { return false; }

extern "C" bool fn_02460404(void* p) { return true; }

extern "C" bool fn_0246040c(void* p) { return false; }

extern "C" bool fn_02460414(void* p) { return false; }

extern "C" bool fn_0246041c(void* p) { return true; }

extern "C" void* fn_02460428(void*, void*) { return 0; }

extern "C" int fn_02460430(const void*) { return 0; }

extern "C" bool fn_02460438(void* p) { return true; }

extern "C" void* fn_02460440(const void*) { return 0; }

extern "C" bool fn_02460448(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0246045c(void*) {}

extern "C" void* fn_02460460(const void*, unsigned int) { return 0; }

extern "C" bool fn_02460468(void*, const void*) { return true; }
