#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_02296800(void* object, unsigned flags);

extern "C" void fn_0229d2b8(void* object, unsigned flags) {
    teardown::destroy<fn_02296800, 0, 0>(object, flags);
}

extern "C" unsigned char data_1006f7ac[];

extern "C" unsigned char data_1006f7b4[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02296ae0(void*);

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" void fn_0229d438(void* self) {
    SafeString key;
    if (true) {
        fn_02296ae0(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1006f7ac;
        fn_030e9b44(self, (char*)self + 24, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_1006f7b4;
    }
    fn_030e9b44(self, (char*)self + 28, &key);
}

extern "C" bool fn_0229d4b4(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0229d4c0(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0229d4cc(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0229d4d8(void* p) { return false; }

extern "C" bool fn_0229d4e0(void* p) { return false; }

extern "C" bool fn_0229d4e8(void* p) { return true; }

extern "C" bool fn_0229d4f0(void* p) { return false; }

extern "C" bool fn_0229d4f8(void* p) { return false; }

extern "C" bool fn_0229d500(void* p) { return true; }

extern "C" void* fn_0229d50c(void*, void*) { return 0; }

extern "C" int fn_0229d514(const void*) { return 0; }

extern "C" bool fn_0229d51c(void* p) { return true; }

extern "C" void* fn_0229d524(const void*) { return 0; }

extern "C" bool fn_0229d52c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0229d540(void*) {}

extern "C" void* fn_0229d544(const void*, unsigned int) { return 0; }

extern "C" bool fn_0229d54c(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_10489590, data_10489594, data_1006f778, Pointer,
                            data_104894e0, data_104894e4, data_1006f768, Pointer, data_10485ed4,
                            data_10486d3c, data_1006f758, Pointer, data_10485ed0, data_10486d38,
                            data_1006f748);

extern "C" bool fn_0229d554(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0229d6f0(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0229d744(void* p) { return true; }

typedef void* (*Getter)(void*);

extern "C" void fn_032fdfbc(void* object, int flag);

extern "C" void fn_0229dc64(void* self) {
    void* object = *(void**)self;
    void* const* vtable = *(void* const* const*)((char*)object + 232);
    void* result = ((Getter)vtable[263])(object);
    if (result)
        fn_032fdfbc((char*)result + 8, 0);
}

extern "C" unsigned data_104b2ba4;

extern "C" float data_104b2ba8;

extern "C" float data_104b2bac;

extern "C" unsigned data_104b2bb0;

extern "C" const float data_1006f92c;

extern "C" const float data_1006f930;

extern "C" void fn_0229dcac() {
    data_104b2ba4 = 0;
    data_104b2ba8 = data_1006f92c;
    data_104b2bac = data_1006f930;
    data_104b2bb0 = 0x8004efu;
}

extern "C" bool fn_0229dcec(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0229dcf8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0229dd04(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0229dd10(void* p) { return false; }

extern "C" bool fn_0229dd18(void* p) { return false; }

extern "C" bool fn_0229dd20(void* p) { return true; }

extern "C" bool fn_0229dd28(void* p) { return false; }

extern "C" bool fn_0229dd30(void* p) { return false; }

extern "C" bool fn_0229dd38(void* p) { return true; }

extern "C" void* fn_0229dd44(void*, void*) { return 0; }

extern "C" int fn_0229dd4c(const void*) { return 0; }

extern "C" bool fn_0229dd54(void* p) { return true; }

extern "C" void* fn_0229dd5c(const void*) { return 0; }

extern "C" bool fn_0229dd64(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0229dd78(void*) {}

extern "C" void* fn_0229dd7c(const void*, unsigned int) { return 0; }

extern "C" bool fn_0229dd84(void*, const void*) { return true; }
