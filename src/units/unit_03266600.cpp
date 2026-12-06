#include "botw/teardown.h"
#include "botw/safe_string.h"
#include "botw/virtual_callback_forwarding.h"
#include "botw/runtime_type_chain.h"
#include "botw/lookup_payload.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_032642f0(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" bool fn_03264344(void*) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0379468c(void* storage, const void* source);

extern "C" unsigned char data_1029a0a4[];

extern "C" void* fn_0326434c(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(20);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1029a0a4;
    *(unsigned*)((char*)storage + 16) = 0;
    return storage;
}

typedef int s32;

extern "C" void fn_0361f468(void*, void*);

extern "C" void* data_1047b444;

namespace {
struct SlotInvalidateTarget {
    unsigned char unknown_0[0x10];
    void** slot;
};
} // namespace

extern "C" s32 fn_032643b8(void* object) {
    void** slot;
    void* handle;

    slot = static_cast<SlotInvalidateTarget*>(object)->slot;
    handle = *slot;
    if (handle != (void*)-1) {
        *slot = (void*)-1;
        if ((void*)data_1047b444 != 0) {
            fn_0361f468(data_1047b444, handle);
        }
    }
    return 1;
}

extern "C" void fn_030ea164(void*, void*, void*);

extern "C" unsigned char data_1029a098[];

extern "C" const unsigned char data_10263910;

extern "C" void fn_03264404(void* self) {
    SafeString key;
    if (true) {
        key.vtable = &data_10263910;
        key.string = (const char*)data_1029a098;
    }
    fn_030ea164(self, (char*)self + 16, &key);
}

extern "C" bool fn_03264444(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_03264450(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_0326445c(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_03264468(void*) { return false; }

extern "C" bool fn_03264470(void*) { return false; }

extern "C" bool fn_03264478(void*, void*) { return true; }

extern "C" void fn_03264484(void*) {}

extern "C" bool fn_03264488(void* p) { return false; }

extern "C" bool fn_03264490(void* p) { return false; }

extern "C" bool fn_03264498(void*) { return true; }

extern "C" void fn_032644a0(void*) {}

extern "C" void* fn_032644a4(void*, void*) { return 0; }

extern "C" int fn_032644ac(const void*) { return 0; }

extern "C" bool fn_032644b4(void*, void*, void*) { return true; }

extern "C" void* fn_032644bc(const void*) { return 0; }

extern "C" bool fn_032644c4(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_032644d8(void*) {}

extern "C" void* fn_032644dc(const void*, unsigned int) { return 0; }

extern "C" bool fn_032644e8(void*, const void*) { return true; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048fcc8, data_10492910, data_1029a088, Token,
                            data_10485ed4, data_10486d3c, data_1029a078, Token, data_10485ed0,
                            data_10486d38, data_1029a068);

extern "C" bool fn_032644f0(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_032645ac(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char data_1029a1ec[];

extern "C" void* fn_03264600(void* storage, const void* arg) {
    if (!storage) {
        storage = fn_0308e578(24);
        if (!storage)
            return storage;
    }
    const void* a = arg;
    fn_0379468c(storage, a);
    *(const void**)((char*)storage + 12) = data_1029a1ec;
    *(unsigned*)((char*)storage + 16) = 0;
    *(unsigned*)((char*)storage + 20) = 0;
    return storage;
}

extern "C" bool fn_03264838(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<2>(owner, output, key);
}

extern "C" bool fn_0326487c(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_03264888(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_03264894(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_032648a0(void*) { return false; }

extern "C" bool fn_032648a8(void*) { return false; }

extern "C" bool fn_032648b0(void*, void*) { return true; }

extern "C" void fn_032648bc(void*) {}

extern "C" bool fn_032648c0(void* p) { return false; }

extern "C" bool fn_032648c8(void* p) { return false; }

extern "C" bool fn_032648d0(void*) { return true; }

extern "C" void fn_032648d8(void*) {}

extern "C" void* fn_032648dc(void*, void*) { return 0; }

extern "C" int fn_032648e4(const void*) { return 0; }

extern "C" bool fn_032648ec(void*, void*, void*) { return true; }

extern "C" void* fn_032648f4(const void*) { return 0; }

extern "C" bool fn_032648fc(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_03264910(void*) {}

extern "C" void* fn_03264914(const void*, unsigned int) { return 0; }

extern "C" bool fn_03264ab0(void*, const void*) { return true; }

extern "C" void fn_03264b74(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" void fn_03264e04(void* context);

extern "C" int fn_03265854(void* context) {
    fn_03264e04(context);
    return true;
}

extern "C" void fn_03266d54(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03266d68(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" BufferedSafeString* fn_03266e3c(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0434bff8((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" void fn_03266f10(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_03266f24(void* owner, void** output, const void* key) {
    return lookup_copy::lookup_payload<4>(owner, output, key);
}

extern "C" bool fn_03266f68(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_03266f74(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_03266f80(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_03266f8c(void* p) { return false; }

extern "C" bool fn_03266f94(void* p) { return false; }

extern "C" bool fn_03266f9c(void* p) { return true; }

extern "C" bool fn_03266fa4(void* p) { return false; }

extern "C" bool fn_03266fac(void* p) { return false; }

extern "C" bool fn_03266fb4(void* p) { return true; }

extern "C" void* fn_03266fc0(void*, void*) { return 0; }

extern "C" int fn_03266fc8(const void*) { return 0; }

extern "C" bool fn_03266fd0(void* p) { return true; }

extern "C" void* fn_03266fd8(const void*) { return 0; }

extern "C" bool fn_03266fe0(void* receiver, void* input, void*) {
    return static_cast<virtual_callback_forwarding::Receiver*>(receiver)->table->dispatch(
        receiver, input, false);
}

extern "C" void fn_03266ff4(void*) {}

extern "C" void* fn_03266ff8(const void*, unsigned int) { return 0; }

extern "C" bool fn_03267340(void*, const void*) { return true; }

extern "C" void fn_03267348(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}
