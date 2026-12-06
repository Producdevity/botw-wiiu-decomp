#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/ghs_intrinsics.h"
#include "botw/heap_manager.h"

extern "C" void fn_03983d60(void* p) {
    *(short*)((char*)p + 644) = -1;
    *(unsigned short*)((char*)p + 658) = 0;
    *(unsigned short*)((char*)p + 656) = 0xffff;
    *(unsigned*)((char*)p + 648) = 0;
}

extern "C" void fn_03983fa4(void* p) { *(int*)((char*)p + 752) = 0; }

namespace {
struct Vtable {
    unsigned char unknown_0[0x34];
    int (*check)(void*);
};

struct VtableCheckTarget {
    unsigned char unknown_0[0xC];
    Vtable* vtable;
};
} // namespace

extern "C" void fn_03983fb0(void** slot) {
    VtableCheckTarget* object = static_cast<VtableCheckTarget*>(*slot);
    if (object->vtable->check(object) == 0) {
        *slot = 0;
    }
}

extern "C" void fn_0398404c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03989930(void*);

extern "C" void fn_0398b244(void*);

namespace {
struct Owner {
    unsigned char unknown_0[0xA4];
    void* child;
};
} // namespace

extern "C" void fn_03985370(void* object) {
    Owner* self = (Owner*)object;
    void* child = self->child;
    if (child != 0) {
        fn_0398b244(child);
        fn_03989930(self->child);
        self->child = 0;
    }
}

extern "C" void fn_03988148(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0398815c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03988230(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03988304(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_039883a8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03988318(void* member);

extern "C" void fn_039883a8(void* object, unsigned flags);

extern "C" const unsigned char data_1034a1b4[];

extern "C" const unsigned char data_1034a1d4[];

struct DualInterfaceObject {
    unsigned char unknown_0[4];
    unsigned char member[20];
    const void* secondaryVtable;
    const void* primaryVtable;
};
typedef char DualInterfaceObjectSize[sizeof(DualInterfaceObject) == 32 ? 1 : -1];

extern "C" void fn_039883bc(DualInterfaceObject* object, unsigned flags) {
    if (object) {
        object->primaryVtable = data_1034a1b4;
        object->secondaryVtable = data_1034a1d4;
        fn_03988318(object->member);
        fn_039883a8(object->member, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" unsigned char data_1034a1f4[];

extern "C" unsigned char data_1034a214[];

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_0398849c(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        (*(const void**)((char*)object + 28)) = data_1034a1f4;
        (*(const void**)((char*)object + 24)) = data_1034a214;
        fn_03988318((char*)object + 4);
        fn_039883a8((char*)object + 4, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

struct Source;

struct Binding {
    unsigned int handle;
    unsigned char unknown_04[4];
    Source* source;
};

extern "C" void fn_03988318(void* member);

extern "C" void fn_03987e34(Source* source, Binding* binding);

extern "C" void fn_030b0cb8(unsigned int* destination, const unsigned int* source);

extern "C" void fn_0398860c(Binding* binding);

extern "C" void fn_0398863c(Binding* binding, Source* source, const unsigned int* handle) {
    if (binding->source != source) {
        fn_03988318(binding);
        fn_03987e34(source, binding);
        binding->source = source;
    }
    fn_030b0cb8(&binding->handle, handle);
    fn_0398860c(binding);
}

extern "C" int fn_0398a8c8() { return 0; }

extern "C" {
extern float data_1034a35c;
}

extern "C" float fn_0398a8ec(void) { return data_1034a35c; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void fn_0398b61c(void* self) {
    if (self != 0 || (self = fn_0308e578(0xC)) != 0) {
        *(int*)((char*)self + 0) = 4;
        *(int*)((char*)self + 4) = 4;
        *(int*)((char*)self + 8) = 0;
    }
}

extern "C" bool fn_0398b668(void* p) { return false; }

extern "C" void fn_0398b674(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0398b688(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_0398b69c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0398b770(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0398b9c8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03990760(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03990774(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03990848(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03990a70(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_03992640(void* context) {
    if (!context)
        context = fn_0308e578(12);
    if (context) {
        *static_cast<unsigned*>(context) = 1;
        *reinterpret_cast<unsigned char*>(static_cast<unsigned char*>(context) + 8) = 1;
        *reinterpret_cast<unsigned*>(static_cast<unsigned char*>(context) + 4) = 1;
    }
    return context;
}

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_03993064(void* storage);

extern "C" const unsigned char data_1034a9ec[];

extern "C" void* data_1047dc04;

extern "C" Disposer* data_1047dc08;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_1034a9ec;
    }
};
} // namespace

extern "C" void* fn_03993370(void* heap) {
    if (data_1047dc04 == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0x194, heap, 4));
        data_1047dc08 = new (memory + 4) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_03993064(instance);
        }
        data_1047dc04 = instance;
    }
    return data_1047dc04;
}

extern "C" int fn_0399377c(void* object, void* other) {
    return (*(int*)((char*)object + 564)) - (*(int*)((char*)other + 564));
}

extern "C" void fn_03994674(void*, void*) {}

extern "C" int fn_03994abc() { return 1; }

extern "C" void fn_03994e48(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" int fn_039952b0(int first, int second) {
    if (first <= 1) {
        return (second + 1) / 2 + 1;
    }
    return second + 1;
}
