#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/heap_manager.h"

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02da964c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02da9720(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02da9734(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02da9748(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02da975c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_02da9770(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02da9844(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02da9918(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_02da992c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02da9a00(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02da6878(int, float*);

extern "C" void fn_02da9c70(void* object, float* out) {
    fn_02da6878(*(int*)((char*)object + 16), out);
}

extern "C" int data_10463f78;

extern "C" void fn_02da9fec(int value) { data_10463f78 = value; }

extern "C" int fn_02dac250(void*, void*);

extern "C" int fn_02dac3ec(void);

struct OutputView;

extern "C" void fn_030bebbc(void*);

extern "C" void* data_1046c928;

extern "C" void fn_02daa168(void) {
    if (fn_02dac250(data_1046c928, 0) != 0) {
        int view = fn_02dac3ec();
        if (view != 0) {
            fn_030bebbc((struct OutputView*)view);
        }
    }
}

extern "C" int fn_02dac17c(void*, void*);

extern "C" int fn_02dac324(void);

extern "C" void fn_02daa1ac(void) {
    if (fn_02dac17c(data_1046c928, 0) != 0) {
        int view = fn_02dac324();
        if (view != 0) {
            fn_030bebbc((struct OutputView*)view);
        }
    }
}

extern "C" unsigned char fn_02daa35c(void* p) { return *((unsigned char*)p + 0); }

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_02daa364(void* context) {
    if (!context)
        context = fn_0308e578(1);
    if (context) {
        *static_cast<unsigned char*>(context) = 0;
    }
    return context;
}

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_02daa3a0(void* storage);

extern "C" const unsigned char data_101e91f0[];

extern "C" void* data_10463fe8;

extern "C" Disposer* data_10463fec;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_101e91f0;
    }
};
} // namespace

extern "C" void* fn_02daa430(void* heap) {
    if (data_10463fe8 == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0x80, heap, 8));
        data_10463fec = new (memory + 4) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_02daa3a0(instance);
        }
        data_10463fe8 = instance;
    }
    return data_10463fe8;
}

extern "C" void fn_02daa128(int);

extern "C" void fn_02daae94(int value) { fn_02daa128(value + 24); }

extern "C" void fn_02daa1f0(void*);

extern "C" void fn_02daae9c(void*);

extern "C" unsigned char data_10463ff0;

namespace {
struct EmbeddedBlockTarget {
    char unknown_0[0x18];
    char block_18[1];
};
} // namespace

extern "C" void fn_02dab760(void* object) {
    fn_02daa1f0(static_cast<EmbeddedBlockTarget*>(object)->block_18);
    if (data_10463ff0 != 0) {
        fn_02daae9c(object);
    }
}

extern "C" BufferedSafeString* fn_02dabf54(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02dac028(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_02dac03c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02dac110(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02dac124(int a0) {}
