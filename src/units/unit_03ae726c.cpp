#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/ghs_intrinsics.h"
#include "botw/parameter.h"
#include "botw/heap_manager.h"

namespace {
struct ModeSetTarget {
    char unknown_0[0x67C];
    int mode;
};
} // namespace

extern "C" void fn_03ac9454(void* owner, int enabled) {
    ModeSetTarget* object = static_cast<ModeSetTarget*>(owner);
    int mode = 5;
    if (enabled != 0) {
        mode = 3;
    }
    object->mode = mode;
}

extern "C" void fn_03ac97ec(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03ac99ec(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03ac9a00(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03ac9c70(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03ac9d44(BufferedSafeString* self, const SafeString* other) {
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

extern "C" bool fn_03ac9fe8(void* p) { return true; }

extern "C" void fn_03aca06c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_03aca084(void* p) { return true; }

extern "C" bool fn_03aca090(void* p) { return true; }

extern "C" void fn_03aca0b8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned char data_1036afa4[];

extern "C" unsigned char data_1036afb4[];

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_03aca288(void*, int);

extern "C" void fn_03aca3f8(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        (*(const void**)((char*)object + 16)) = data_1036afa4;
        (*(const void**)((char*)object + 52)) = data_1036afb4;
        fn_03aca288(object, 0);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

namespace {
typedef int (*Method)(void*);
typedef int (*MethodWithValue)(void*, int);

struct VirtualObject {
    char unknown_0[0x94];
    void* const* vtable;
};
} // namespace

extern "C" void fn_03acb7a8(void*);

extern "C" void fn_03acb83c(void* object) {
    VirtualObject* view = (VirtualObject*)object;
    fn_03acb7a8(object);
    ((Method)view->vtable[7])(object);
    ((MethodWithValue)view->vtable[3])(object, 3);
}

extern "C" const float data_1036aafc;

extern "C" void fn_03acbe58(void* p) {
    *(unsigned*)((char*)p + 180) = 2;
    *(float*)((char*)p + 164) = data_1036aafc;
}

extern "C" void fn_03acc388(void* p) {
    *(unsigned*)((char*)p + 180) = 2;
    *(float*)((char*)p + 164) = data_1036aafc;
}

extern "C" void fn_03acd3f0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03acd418(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03acd780(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned char data_10549fec[];

extern "C" void* fn_03acd814() { return data_10549fec; }

extern "C" void* fn_03acd820() { return data_10549fec; }

extern "C" bool fn_03acd82c(void* p) { return false; }

extern "C" bool fn_03acd834(void* p) { return true; }

extern "C" void fn_03ace284(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03ace338(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03ace34c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03ace420(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03ace4f4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03acf7ec(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned fn_03acfa14(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" void fn_03acfa1c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03acfa30(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03acfa44(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03acfb18(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03acfbec(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03acfc00(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03acfcd4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03acfda8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03acfdfc(ParameterNode* node, const SafeString* name, const SafeString* label,
                            const SafeString* meta, ParameterNodeList* list) {
    node->next = 0;
    node->hash = fn_03acfdbc(name);
    if (list)
        fn_03ad4f2c(list, node);
}

extern "C" void fn_03ad120c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_03ad1238(void* p) { return true; }

extern "C" void* fn_03ad1c98(void* p) { return (char*)p + 12; }

extern "C" void* fn_03ad1ca0(void* p) { return (char*)p + 12; }

extern "C" int fn_03ad1d1c(void* p) { return 13; }

extern "C" int fn_03ad1d24(void* object) { return (*(int*)((char*)object + 16)) << 2; }

extern "C" unsigned fn_03ad1d30(void* p) { return *(unsigned*)((char*)p + 12); }

extern "C" unsigned fn_03ad1d38(void* p) { return *(unsigned*)((char*)p + 12); }

extern "C" unsigned char fn_03ad1da4(void* p) { return *((unsigned char*)p + 20); }

extern "C" void* fn_03ad1dd8(void* p) { return (char*)p + 12; }

extern "C" void* fn_03ad1de0(void* p) { return (char*)p + 12; }

extern "C" int fn_03ad1e64(void* p) { return 14; }

extern "C" int fn_03ad1e6c(void* object) { return (*(int*)((char*)object + 16)) << 2; }

extern "C" unsigned fn_03ad1e78(void* p) { return *(unsigned*)((char*)p + 12); }

extern "C" unsigned fn_03ad1e80(void* p) { return *(unsigned*)((char*)p + 12); }

extern "C" unsigned char fn_03ad1eec(void* p) { return *((unsigned char*)p + 20); }

extern "C" void* fn_03ad1f20(void* p) { return (char*)p + 12; }

extern "C" void* fn_03ad1f28(void* p) { return (char*)p + 12; }

extern "C" int fn_03ad1fac(void* p) { return 18; }

extern "C" int fn_03ad1fb4(void* object) { return (*(int*)((char*)object + 16)) << 2; }

extern "C" unsigned fn_03ad1fc0(void* p) { return *(unsigned*)((char*)p + 12); }

extern "C" unsigned fn_03ad1fc8(void* p) { return *(unsigned*)((char*)p + 12); }

extern "C" unsigned char fn_03ad2034(void* p) { return *((unsigned char*)p + 20); }

extern "C" void* fn_03ad203c(void* p) { return (char*)p + 12; }

extern "C" void* fn_03ad2044(void* p) { return (char*)p + 12; }

extern "C" int fn_03ad20c0(void* p) { return 19; }

extern "C" unsigned fn_03ad20c8(void* p) { return *(unsigned*)((char*)p + 16); }

extern "C" unsigned fn_03ad20d0(void* p) { return *(unsigned*)((char*)p + 12); }

extern "C" unsigned fn_03ad20d8(void* p) { return *(unsigned*)((char*)p + 12); }

extern "C" unsigned char fn_03ad2140(void* p) { return *((unsigned char*)p + 20); }

extern "C" int fn_03ad2148(void* p) { return 9; }

extern "C" void* fn_03ad2150(void* p) { return (char*)p + 24; }

extern "C" void* fn_03ad2158(void* p) { return (char*)p + 24; }

extern "C" void* fn_03ad2160(void* p) { return (char*)p + 24; }

extern "C" void* fn_03ad2168(void* p) { return (char*)p + 24; }

extern "C" int fn_03ad2170(void* p) { return 128; }

extern "C" void fn_03ad2178(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" int fn_03ad218c(void* p) { return 10; }

extern "C" void* fn_03ad2194(void* p) { return (char*)p + 36; }

extern "C" void* fn_03ad219c(void* p) { return (char*)p + 36; }

extern "C" void* fn_03ad21a4(void* p) { return (char*)p + 36; }

extern "C" void* fn_03ad21ac(void* p) { return (char*)p + 36; }

extern "C" int fn_03ad21b4(void* p) { return 256; }

extern "C" void fn_03ad21bc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" int fn_03ad21d0(void* p) { return 12; }

extern "C" void* fn_03ad21d8(void* p) { return (char*)p + 60; }

extern "C" void* fn_03ad21e0(void* p) { return (char*)p + 60; }

extern "C" void* fn_03ad21e8(void* p) { return (char*)p + 60; }

extern "C" void* fn_03ad21f0(void* p) { return (char*)p + 60; }

extern "C" int fn_03ad21f8(void* p) { return 512; }

extern "C" void fn_03ad2200(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03ad3a0c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03ad3a20(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03ad3af4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03ad3d4c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03ad3d60(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03ad3d88(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03ad3e5c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03ad3f30(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03ad3f44(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03ad3f58(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03ad402c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03ad4100(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_03ad4114(void* p) { return true; }

extern "C" bool fn_03ad4ea0(void* p) { return true; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" const unsigned char data_1036cb28[];

struct Opaque_03ad4ed0 {
    unsigned word_0;
    unsigned word_4;
    unsigned word_8;
    unsigned word_c;
    unsigned word_10;
    unsigned word_14;
    const void* vtable;
};

namespace {
typedef Opaque_03ad4ed0 SixWordRecord;
typedef char SixWordRecordSize[sizeof(SixWordRecord) == 28 ? 1 : -1];
} // namespace

extern "C" Opaque_03ad4ed0* fn_03ad4ed0(Opaque_03ad4ed0* storage) {
    if (!storage)
        storage = static_cast<SixWordRecord*>(fn_0308e578(sizeof(SixWordRecord)));
    if (storage) {
        storage->vtable = data_1036cb28;
        storage->word_0 = 0;
        storage->word_4 = 0;
        storage->word_8 = 0;
        storage->word_c = 0;
        storage->word_10 = 0;
        storage->word_14 = 0;
    }
    return storage;
}

extern "C" void fn_03ad570c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_03ad5720(void* p) { return true; }

extern "C" bool fn_03ad572c(void* p) { return true; }

typedef int s32;

extern "C" void* data_1047ebc4;

extern "C" s32 data_1047ebc0;

extern "C" void fn_03ad5d58() {
    if (data_1047ebc4) {
        void* p = data_1047ebc4;
        data_1047ebc4 = 0;
        __schedule_barrier();
        (*(void (**)(void*, int))(*(char**)((char*)p + 12) + 12))(p, 2);
        if (data_1047ebc0) {
            void* q = (void*)data_1047ebc0;
            (*(void (**)(void*, int))(*(char**)q + 20))(q, 3);
        }
        data_1047ebc0 = 0;
    }
}

extern "C" void fn_03a84ae4(void*, int, int, int, int);

extern "C" void fn_03ad5dd8(void* self) {
    fn_03a84ae4(self, 0, 2065, 0, 0);
    fn_03a84ae4(self, 1, 2065, 12, 0);
    fn_03a84ae4(self, 2, 2061, 24, 0);
}

extern "C" void* fn_03ad5e44(void* p) { return (char*)p + 1; }

extern "C" int fn_03ad60b4(int value, int index) { return (value * index) + 2; }

extern "C" int fn_03ad6614(int value, unsigned index) { return (value * ((index >> 1) + 1)) + 1; }

extern "C" int fn_03ad6b48(int value, int index) { return (value * (index + 3)) + 2; }

extern "C" int fn_03ad78b8(int value, int index) { return (value * (index + 2)) + 1; }

extern "C" int fn_03ad7e60(int value, int index) { return value * (index + 1); }

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_03add7b0(void* storage);

extern "C" const unsigned char data_1036cf6c[];

extern "C" void* data_1047ebc8;

extern "C" Disposer* data_1047ebcc;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_1036cf6c;
    }
};
} // namespace

extern "C" void* fn_03add81c(void* heap) {
    if (data_1047ebc8 == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0x264, heap, 4));
        data_1047ebcc = new (memory + 4) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_03add7b0(instance);
        }
        data_1047ebc8 = instance;
    }
    return data_1047ebc8;
}

extern "C" void* data_1047ec3c;

extern "C" void* data_1047ec38;

extern "C" void fn_03ade4c0() {
    if (data_1047ec3c) {
        void* p = data_1047ec3c;
        data_1047ec3c = 0;
        __schedule_barrier();
        (*(void (**)(void*, int))(*(char**)((char*)p + 12) + 12))(p, 2);
        if (data_1047ec38) {
            void* q = data_1047ec38;
            (*(void (**)(void*, int))(*(char**)((char*)q + 1144) + 12))(q, 3);
        }
        data_1047ec38 = 0;
    }
}

extern "C" BufferedSafeString* fn_03adf74c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03adf820(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned char fn_03adf940(void* p) { return *((unsigned char*)p + 20); }

extern "C" unsigned char fn_03adfa88(void* p) { return *((unsigned char*)p + 20); }

extern "C" unsigned char fn_03adfbd0(void* p) { return *((unsigned char*)p + 20); }

extern "C" unsigned char fn_03adfcdc(void* p) { return *((unsigned char*)p + 20); }

extern "C" void fn_03ae256c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03ae2580(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03ae2654(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03ae287c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03ae29d0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03ae29e4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03ae2a20(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03ae2af4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03ae2bc8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03ae3d1c(void*, void*, void*, void*) {}

extern "C" void* data_1047ec54;

extern "C" void* data_1047ec50;

extern "C" void fn_03ae403c() {
    if (data_1047ec54) {
        void* p = data_1047ec54;
        data_1047ec54 = 0;
        __schedule_barrier();
        (*(void (**)(void*, int))(*(char**)((char*)p + 12) + 12))(p, 2);
        if (data_1047ec50) {
            void* q = data_1047ec50;
            (*(void (**)(void*, int))(*(char**)((char*)q + 2176) + 12))(q, 3);
        }
        data_1047ec50 = 0;
    }
}

extern "C" int fn_03ae456c(void* object, void* other) {
    return (*(int*)((char*)object + 28)) - (*(int*)((char*)other + 28));
}

extern "C" void fn_03ae4b28(void* object, int value) {
    if (((unsigned)(*(unsigned*)((char*)object + 128))) < value) {
        *(int*)((char*)object + 128) = value;
    }
}

namespace {
struct InferredVector {
    float x;
    float y;
    float z;
};
struct InferredInner {
    unsigned char unknown_0[188];
    float x;
    float y;
    float z;
};
struct InferredObject {
    unsigned char unknown_0[412];
    InferredInner* inner;
};
} // namespace

extern "C" void fn_03ae4b5c(void* context, const void* valueContext) {
    InferredObject* object = static_cast<InferredObject*>(context);
    const InferredVector* value = static_cast<const InferredVector*>(valueContext);
    InferredInner* inner = object->inner;
    if (!inner)
        return;
    inner->x = value->x;
    inner->y = value->y;
    inner->z = value->z;
}

extern "C" void fn_03ae4b9c(void* object, float x) {
    char* value = *(char**)((char*)object + 412);
    if (value) {
        *(float*)(value + 184) = x;
    }
}

extern "C" void fn_03ae7340(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03ae7354(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03ae7428(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03ae7650(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03ae7664(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03ae7678(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03ae774c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03ae7820(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}
