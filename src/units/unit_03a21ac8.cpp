#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/heap_manager.h"
#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"

extern "C" void fn_03a198fc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a19910(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03a19a0c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03a19ae0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a19b44(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03a19bf8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03a19ccc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03a19da0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_03a19db4(void* p) { return true; }

extern "C" bool fn_03a19dc0(void* p) { return true; }

extern "C" void fn_03a19de8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a19dfc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a19e10(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e5b4(unsigned size, void* heap, int alignment);

extern "C" void* fn_03a1a578(void* storage);

extern "C" const unsigned char data_1035919c[];

extern "C" void* data_1047e41c;

extern "C" Disposer* data_1047e420;

inline void* operator new(__typeof__(sizeof(0)), void* where) throw() { return where; }

namespace {
struct SingletonDisposer : Disposer {
    SingletonDisposer(void* owner) {
        fn_030a59d4(this, owner, 3);
        vtable = data_1035919c;
    }
};
} // namespace

extern "C" void* fn_03a1a5b8(void* heap) {
    if (data_1047e41c == 0) {
        char* memory = static_cast<char*>(fn_0308e5b4(0x14, heap, 4));
        data_1047e420 = new (memory + 4) SingletonDisposer(heap);
        void* instance = memory;
        if (instance != 0) {
            instance = fn_03a1a578(instance);
        }
        data_1047e41c = instance;
    }
    return data_1047e41c;
}

extern "C" void fn_03a1a658(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* data_1047e428;

extern "C" void* data_1047e424;

extern "C" void fn_03a1a8f8() {
    if (data_1047e428) {
        void* p = data_1047e428;
        data_1047e428 = 0;
        __schedule_barrier();
        (*(void (**)(void*, int))(*(char**)((char*)p + 12) + 12))(p, 2);
        if (data_1047e424) {
            void* q = data_1047e424;
            (*(void (**)(void*, int))(*(char**)q + 20))(q, 3);
        }
        data_1047e424 = 0;
    }
}

extern "C" void fn_03a1af80(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0308eacc(void*, int, void*, int);

extern "C" void fn_03a1bd38(void*, void*, int, void*);

namespace {
struct BufferMemberInitTarget {
    unsigned char unknown_0[4];
    unsigned char member[1];
};
} // namespace

extern "C" void fn_03a1af94(void* self, void* first, void* second) {
    int kind = 2;
    fn_0308eacc(static_cast<BufferMemberInitTarget*>(self)->member, 0x80, first, 4);
    fn_03a1bd38(self, 0, kind, second);
}

extern "C" void fn_03a1b0bc(void* p, unsigned v) { *(unsigned*)((char*)p + 16) = v; }

extern "C" int fn_03a1bb6c() { return 2048; }

extern "C" void fn_03a1be50(void* value, void* index, void* count) {
    fn_03a1bd38(value, index, 4, count);
}

extern "C" void fn_03a1bf3c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03a1bf50(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03a1c024(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03a1c0f8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a1c24c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a1d284(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03a1d298(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03a1d36c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03a1d594(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" unsigned* fn_03a1d5a8(unsigned* context) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(12));
    if (context) {
        context[1] = 0;
    }
    return context;
}

extern "C" void fn_03a1dfec(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" const unsigned char data_1035a9d8[];

extern "C" void fn_03a90c4c(void* object, unsigned flags);

extern "C" void fn_03a1f77c(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 28) =
            data_1035a9d8;
        fn_03a90c4c(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" const unsigned char data_1035ab10[];

extern "C" void fn_03a1f77c(void* object, unsigned flags);

extern "C" void fn_03a1f7fc(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table = data_1035ab10;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 28) =
            dispatch_table;
        fn_03a1f77c(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" const unsigned char data_1035ac48[];

extern "C" void fn_03a1f85c(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table = data_1035ac48;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 28) =
            dispatch_table;
        fn_03a1f77c(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void fn_03a21be8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03a21bfc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_03a21c20(void* p) { return (char*)p + 124; }

extern "C" int fn_03a21c38(void* object) { return (*(unsigned char*)((char*)object + 110)) & 1; }

extern "C" void fn_03a21c44(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_03a21f38(void* p) { return true; }

extern "C" bool fn_03a21f40(void* p) { return true; }

extern "C" void* fn_03a21f7c(void* p) { return (char*)p + 64; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1049668c, data_104973d8, data_1035a010, Token,
                            data_10496688, data_104973e0, data_1035a000, Token, data_10486730,
                            data_10490b5c, data_10359f88);

extern "C" bool fn_03a220cc(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}
