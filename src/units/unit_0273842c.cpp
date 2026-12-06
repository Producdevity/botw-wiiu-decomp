#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_02734638(void* p) { return true; }

typedef int s32;

extern "C" s32 fn_03394870(s32, s32);

extern "C" s32 fn_02735f68(s32* object) {
    if ((fn_03394870(*object, 0x170CF1E2) == 0) || (fn_03394870(*object, 0x882953B0) != 0) ||
        (fn_03394870(*object, 0xA40DD51C) != 0)) {
        return 0;
    }
    return 1;
}

namespace {
struct Globals {
    char unknown_0[0x1C];
    void* module;
};

struct Module {
    char unknown_0[4];
    void* handle;
};

struct Object {
    char unknown_0[0x1F4];
    s32 value;
};
} // namespace

extern "C" int fn_0355f8d8(void*);

extern "C" char* data_1047c390;

extern "C" void fn_02735ff4(void* object) {
    Module* module = (Module*)((Globals*)data_1047c390)->module;
    if (module != 0) {
        void* handle = module->handle;
        if (handle != 0) {
            ((Object*)object)->value = fn_0355f8d8(handle);
        }
    }
}

extern "C" void fn_02736044(void*);

extern "C" void fn_027360a4(void*);

extern "C" void fn_031b078c(void*, void*);

extern "C" void fn_0339bd38(void*, void*);

extern "C" void fn_037b8284(void*, const void*, void*);

extern "C" const unsigned char data_10263910;

extern "C" s32 data_101208b0;

extern "C" s32 data_101208b8;

extern "C" s32 data_1047c210;

extern "C" void fn_02736164(void** object) {
    struct {
        const void* f8;
        const void* fC;
    } sp;

    sp.fC = &data_10263910;
    sp.f8 = &data_101208b0;
    fn_0339bd38(*object, &sp.f8);
    fn_02736044(object);
    fn_031b078c((void*)(data_1047c210 + 0x71CC), *object);
    fn_027360a4(object);
    fn_037b8284(object, &data_101208b8, 0);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_027387ac(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02738880(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_02738a64(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_02738a70(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_02738a7c(void* p) { return false; }

extern "C" bool fn_02738a84(void* p) { return true; }

extern "C" bool fn_02738a8c(void* p) { return false; }

extern "C" bool fn_02738a94(void* p) { return true; }

namespace {
struct PointerArrayCount {
    unsigned char unknown_0[24];
    int count;
};
} // namespace

extern "C" int fn_02738aa8(const void* object) {
    return static_cast<const PointerArrayCount*>(object)->count;
}

namespace {
struct PointerArray {
    unsigned int count;
    void* const* entries;
    bool contains(unsigned int index) const {
        return static_cast<unsigned int>(index) < static_cast<unsigned int>(count);
    }
};

struct ObjectFields {
    unsigned char unknown_0[24];
    PointerArray array;
};
} // namespace

extern "C" void* fn_02738ab0(const void* object, unsigned int index) {
    const ObjectFields* fields = static_cast<const ObjectFields*>(object);
    const PointerArray& array = fields->array;
    void* const* entry = array.entries;
    if (array.contains(index)) {
        entry = array.entries + index;
    }
    return *entry;
}

extern "C" bool fn_02738ad0(void*, const void*) { return false; }

extern "C" void fn_037b7cd4(void*, unsigned short);

extern "C" void fn_02738ad8(void* receiver) { fn_037b7cd4(receiver, 0xffff); }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048ca84, data_1048ca80, data_1012074c, Token,
                            data_10485ed8, data_10486e88, data_1012073c, Token, data_10485ed0,
                            data_10486d38, data_1012065c);

extern "C" bool fn_02738ae8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" bool fn_02738ba4(void* p) { return true; }

extern "C" bool fn_02738bb0(void* p) { return false; }
