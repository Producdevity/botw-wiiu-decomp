#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"

extern "C" void* fn_02187fbc(void* p) { return (char*)p + 16; }

extern "C" void fn_0378da14(void* handle);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_022254ec(void* object, unsigned flags);

extern "C" void fn_02188144(void* object, unsigned flags) {
    if (object) {
        fn_0378da14(static_cast<unsigned char*>(object) + 0x34);
        fn_022254ec(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" unsigned char data_10039718[];

extern "C" unsigned char data_10039728[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02225540(void*);

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" void fn_030ea284(void*, void*, void*);

extern "C" void fn_02188458(void* self) {
    SafeString key;
    if (true) {
        fn_02225540(self);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10039718;
        fn_030e9b44(self, (char*)self + 88, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10039728;
    }
    fn_030ea284(self, (char*)self + 92, &key);
}

extern "C" unsigned data_104a609c;

extern "C" float data_104a60a0;

extern "C" float data_104a60a4;

extern "C" unsigned data_104a60a8;

extern "C" const float data_1003973c;

extern "C" const float data_10039740;

extern "C" void fn_021884d4() {
    data_104a609c = 0;
    data_104a60a0 = data_1003973c;
    data_104a60a4 = data_10039740;
    data_104a60a8 = 0x8004efu;
}

extern "C" bool fn_02188514(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02188520(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0218852c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_02188538(void* p) { return false; }

extern "C" bool fn_02188540(void* p) { return false; }

extern "C" bool fn_02188548(void* p) { return true; }

extern "C" bool fn_02188550(void* p) { return false; }

extern "C" bool fn_02188558(void* p) { return false; }

extern "C" bool fn_02188560(void* p) { return true; }

extern "C" void* fn_0218856c(void*, void*) { return 0; }

extern "C" int fn_02188574(const void*) { return 0; }

extern "C" bool fn_0218857c(void* p) { return true; }

extern "C" void* fn_02188584(const void*) { return 0; }

extern "C" bool fn_0218858c(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_021885a0(void*) {}

extern "C" void* fn_021885a4(const void*, unsigned int) { return 0; }

extern "C" bool fn_021885ac(void*, const void*) { return true; }

extern "C" const float data_10039744;

extern "C" float fn_021885b4(void* p) { return data_10039744; }
