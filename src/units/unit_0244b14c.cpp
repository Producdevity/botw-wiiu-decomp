#include "botw/teardown.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/safe_string.h"

extern "C" void fn_02401490(void* object, unsigned flags);

extern "C" void fn_0244a800(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_02401490, 0, 0>(object, release_flags);
}

extern "C" bool fn_0244aa88(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0244aa94(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0244aaa0(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0244aaac(void* p) { return false; }

extern "C" bool fn_0244aab4(void* p) { return false; }

extern "C" bool fn_0244aabc(void* p) { return true; }

extern "C" bool fn_0244aac4(void* p) { return false; }

extern "C" bool fn_0244aacc(void* p) { return false; }

extern "C" bool fn_0244aad4(void* p) { return true; }

extern "C" void* fn_0244aae0(void*, void*) { return 0; }

extern "C" int fn_0244aae8(const void*) { return 0; }

extern "C" bool fn_0244aaf0(void* p) { return true; }

extern "C" void* fn_0244aaf8(const void*) { return 0; }

extern "C" bool fn_0244ab00(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0244ab14(void*) {}

extern "C" void* fn_0244ab18(const void*, unsigned int) { return 0; }

extern "C" bool fn_0244ab20(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN4(Chain, Pointer, data_1048ae4c, data_1048ae50, data_100b7fd0, Pointer,
                            data_1048a9bc, data_1048a9b8, data_100b7fc0, Pointer, data_10485ed4,
                            data_10486d3c, data_100b7fb0, Pointer, data_10485ed0, data_10486d38,
                            data_100b7fa0);

extern "C" bool fn_0244ab28(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_0244ac9c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0244acf0(void* p) { return true; }

extern "C" void fn_030ea2cc(void*);

extern "C" void fn_0379241c(void*, float);

extern "C" float data_100b8148;

extern "C" float data_100b8158;

namespace {
struct FloatValueTarget {
    char unknown_0[0x14];
    float value;
};
} // namespace

extern "C" void fn_0244ae04(void* object) {
    fn_0379241c(&static_cast<FloatValueTarget*>(object)->value, data_100b8158);
    if (!(static_cast<FloatValueTarget*>(object)->value > data_100b8148)) {
        fn_030ea2cc(object);
    }
}

extern "C" bool fn_030e9b44(const void* action, void* value, const void* key);

extern "C" unsigned char data_100b815c[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_0244ae5c(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_100b815c;
    }
    fn_030e9b44(self, (char*)self + 16, &key);
}

extern "C" bool fn_0244ae9c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0244aea8(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0244aeb4(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0244aec0(void* p) { return false; }

extern "C" bool fn_0244aec8(void* p) { return false; }

extern "C" bool fn_0244aed0(void* p) { return true; }

extern "C" bool fn_0244aed8(void* p) { return false; }

extern "C" bool fn_0244aee0(void* p) { return false; }

extern "C" bool fn_0244aee8(void* p) { return true; }

extern "C" bool fn_0244aef4(void* p) { return false; }

extern "C" bool fn_0244aefc(void* p) { return false; }

extern "C" bool fn_0244af04(void* p) { return true; }

extern "C" bool fn_0244af0c(void* p) { return false; }

extern "C" bool fn_0244af2c(void* p) { return false; }

extern "C" bool fn_0244af34(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_100b82ac[];

extern "C" void* fn_0244aff8(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(16);
        if (!storage)
            return storage;
    }
    fn_0379468c(storage, arg);
    *(const void**)((char*)storage + 12) = data_100b82ac;
    return storage;
}

extern "C" void fn_0244b05c(void* object, unsigned flags) {
    teardown::destroy<fn_030eb73c, 4, 2>(object, flags);
}

extern "C" bool fn_0244b0b0(void*, void*) { return true; }

extern "C" void fn_0244b144(void*) {}

extern "C" bool fn_0244b360(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_0244b36c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0244b378(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_0244b384(void*) { return false; }

extern "C" bool fn_0244b38c(void*) { return false; }

extern "C" bool fn_0244b394(void* p) { return true; }

extern "C" bool fn_0244b39c(void* p) { return false; }

extern "C" bool fn_0244b3a4(void* p) { return false; }

extern "C" bool fn_0244b3ac(void*) { return true; }

extern "C" void fn_0244b3b4(void*) {}

extern "C" void* fn_0244b3b8(void*, void*) { return 0; }

extern "C" int fn_0244b3c0(const void*) { return 0; }

extern "C" bool fn_0244b3c8(void*, void*, void*) { return true; }

extern "C" void* fn_0244b3d0(const void*) { return 0; }

extern "C" bool fn_0244b3d8(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_0244b3ec(void*) {}

extern "C" void* fn_0244b3f0(const void*, unsigned int) { return 0; }

extern "C" bool fn_0244b3f8(void*, const void*) { return true; }
