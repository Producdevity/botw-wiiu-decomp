#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_0284ad50(int a0) {}

extern "C" bool fn_0284ad54(void* p) { return false; }

extern "C" bool fn_0284ad5c(void* p) { return true; }

extern "C" float fn_0284ad64(void* p) { return *(float*)(*(char**)((char*)p + 44) + 0); }

extern "C" float fn_0284ad70(void* p) { return *(float*)(*(char**)((char*)p + 48) + 0); }

extern "C" void fn_02848cb0(void* object, unsigned flags);

extern "C" void fn_0284aeb8(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_02848cb0, 0, 0>(object, release_flags);
}

extern "C" int fn_0247ddfc();

extern "C" int fn_0247df20();

extern "C" void fn_0247e790(int, int, int, int);

extern "C" void fn_028494ac(void*, int);

extern "C" void fn_02c4fe90();

namespace {
struct IdFlagContext {
    int id;
    char unknown_4[0x4C];
    unsigned char* flag;
};
} // namespace

extern "C" void fn_0284af10(void* object, int param) {
    IdFlagContext* self = static_cast<IdFlagContext*>(object);

    fn_02c4fe90();
    int second = fn_0247df20();
    fn_0247e790(self->id, second, fn_0247ddfc(), *self->flag);
    fn_028494ac(object, param);
}

extern "C" unsigned char data_10144b7c[];

extern "C" unsigned char data_10144b8c[];

extern "C" unsigned char data_10144b98[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_02849d20(void*);

extern "C" bool fn_030e9d18(const void*, void*, const void*);

extern "C" bool fn_030e9aa8(const void*, void*, const void*);

extern "C" void fn_0284af88(void* self) {
    SafeString key;
    if (true) {
        if (true) {
            fn_02849d20(self);
            key.vtable = &data_10263910;
            key.string = (const char*)data_10144b7c;
            fn_030e9d18(self, (char*)self + 80, &key);
            key.vtable = &data_10263910;
            key.string = (const char*)data_10144b8c;
        }
        fn_030e9aa8(self, (char*)self + 84, &key);
        key.vtable = &data_10263910;
        key.string = (const char*)data_10144b7c;
        key.string = (const char*)data_10144b98;
    }
    fn_030e9aa8(self, (char*)self + 92, &key);
}

extern "C" unsigned data_104e948c;

extern "C" float data_104e9490;

extern "C" float data_104e9494;

extern "C" unsigned data_104e9498;

extern "C" const float data_10144ba4;

extern "C" const float data_10144ba8;

extern "C" void fn_0284b210() {
    data_104e948c = 0;
    data_104e9490 = data_10144ba4;
    data_104e9494 = data_10144ba8;
    data_104e9498 = 0x8004efu;
}

extern "C" bool fn_0284b250(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0284b25c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0284b268(void* p) { return false; }

extern "C" bool fn_0284b270(void* p) { return false; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048d610, data_1048d614, data_10144b6c, Pointer,
                            data_1048a240, data_1048b98c, data_10144b5c, Pointer, data_10485ed8,
                            data_10486e88, data_10144b4c, Pointer, data_10485ed0, data_10486d38,
                            data_10144b3c);

extern "C" bool fn_0284b35c(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}
