#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/runtime_type_chain.h"
#include "botw/byte_flags.h"
#include "botw/runtime_tag_query.h"

extern "C" int fn_037e56e0(void* p) { return 256; }

extern "C" bool fn_037e56e8(void* p) { return true; }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_037e5700(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_037e57d4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_037e58a8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_030b7184(void* object, unsigned flags);

extern "C" const unsigned char data_1031ef28[];

struct Object {
    unsigned char unknown_00[24];
    const void* vtable;
};

extern "C" void fn_037e58bc(Object* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        object->vtable = data_1031ef28;
        fn_030b7184(object, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" unsigned fn_037e5988(void* p) { return *(unsigned*)((char*)p + 28); }

extern "C" void fn_037e5990(void* p, unsigned v) { *(unsigned*)((char*)p + 28) = v; }

typedef void (*Action)(void*);

extern "C" bool fn_037e59c4(void* p) {
    void* const* vtable = *(void* const* const*)((char*)p + 0);
    ((Action)vtable[21])(p);
    return true;
}

extern "C" int data_1047c3b8;

extern "C" void fn_037e5a44(int value) { data_1047c3b8 = value; }

extern "C" void fn_037e5a50() { data_1047c3b8 = 0; }

extern "C" int fn_037e5a60(void* p) { return 4; }

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10485f08, data_1048b0d8, data_1031eea8, Token,
                            data_10485eec, data_104868ec, data_1031ee98, Token, data_10485ee8,
                            data_10486a8c, data_1031ee88);

extern "C" bool fn_037e5a68(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" bool fn_037e5b24(void* p) { return false; }

extern "C" bool fn_037e5b40(void* p) { return true; }

extern "C" bool fn_037e5b4c(void* p) { return true; }

extern "C" bool fn_037e5b54(void* p) { return true; }

extern "C" void fn_037e5be8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" const unsigned char data_1031ef48[];

extern "C" const unsigned char data_10263910[];

extern "C" const unsigned char data_10263a00[];

struct Opaque_037e5bfc {
    struct Handle {
        const void* target;
        const void* vtable;
    };

    unsigned char unknown_0[0x10];
    const void* vtable;
    bool flag_14;
    bool flag_15;
    bool flag_16;
    bool flag_17;
    bool flag_18;
    bool flag_19;
    bool flag_1a;
    bool flag_1b;
    bool flag_1c;
    unsigned word_20;
    unsigned word_24;
    unsigned word_28;
    unsigned word_2c;
    unsigned word_30;
    unsigned word_34;
    unsigned word_38;
    unsigned word_3c;
    unsigned word_40;
    unsigned word_44;
    Handle handle;
};
typedef char HandleSize[sizeof(Opaque_037e5bfc::Handle) == 8 ? 1 : -1];

typedef char StorageSize[sizeof(Opaque_037e5bfc) == 80 ? 1 : -1];

namespace {
typedef Opaque_037e5bfc Storage;
typedef Opaque_037e5bfc::Handle Handle;

inline Handle* construct_handle(Handle* handle) {
    if (!handle)
        handle = static_cast<Handle*>(fn_0308e578(sizeof(Handle)));
    if (handle) {
        handle->vtable = data_10263910;
        handle->target = data_10263a00;
    }
    return handle;
}
} // namespace

extern "C" Storage* fn_037e5b5c(Storage* storage);

extern "C" Storage* fn_037e5bfc(Storage* storage) {
    if (!storage)
        storage = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
    if (storage) {
        fn_037e5b5c(storage);
        storage->vtable = data_1031ef48;
        storage->flag_14 = false;
        storage->flag_15 = false;
        storage->flag_16 = false;
        storage->flag_17 = true;
        storage->flag_18 = false;
        storage->flag_19 = true;
        storage->flag_1a = true;
        storage->flag_1b = true;
        storage->flag_1c = true;
        storage->word_20 = 0;
        storage->word_24 = 0;
        storage->word_28 = 0;
        storage->word_2c = 0;
        storage->word_30 = 0;
        storage->word_34 = 0;
        storage->word_38 = 0;
        storage->word_3c = 0;
        storage->word_40 = 0;
        storage->word_44 = 0;
        construct_handle(&storage->handle);
    }
    return storage;
}

extern "C" unsigned int fn_037e5f50(const ByteFlags* object) {
    return ((static_cast<unsigned int>(object->value) >> 1) & 0x1u);
}

extern "C" void fn_037e5f5c(void* p, const void* q) {
    *(unsigned*)((char*)p + 4) = *(const unsigned*)((const char*)q + 0);
}

struct LinkedTarget {
    char unknown_0[0x20];
    void* value;
};

struct LinkedHolder {
    ByteFlags state;
    char unknown_1[0x7];
    LinkedTarget* target;
};

extern "C" bool fn_037e608c(LinkedHolder* holder);

extern "C" bool fn_037f58b8(LinkedTarget* target);

extern "C" bool fn_037e6128(LinkedHolder* holder) {
    if (!fn_037e5f50(&holder->state)) {
        return false;
    }
    if (fn_037e608c(holder)) {
        return false;
    }
    return holder->target && fn_037f58b8(holder->target);
}

namespace {
struct InferredInner {
    unsigned char unknown_0[32];
    unsigned int value;
};

struct InferredObject {
    unsigned char unknown_0[8];
    InferredInner* inner;
};
} // namespace

extern "C" unsigned int fn_037e61fc(const InferredObject* object) { return object->inner->value; }

extern "C" unsigned fn_037e6208(void* p) { return *(unsigned*)((char*)p + 4); }

extern "C" void fn_037e5f5c(void* p, const void* q);

extern "C" unsigned fn_037e6208(void* p);

extern "C" void fn_037e6568(void* p);

extern "C" void fn_037e6b24(void* self) {
    if (fn_037e6208(self) == 7) {
        unsigned state = 4;
        fn_037e5f5c(self, &state);
    }
    fn_037e6568(self);
}

extern "C" void fn_037e75a4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_037e75b8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_037e768c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_037e78e4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned data_10485eb4;

extern "C" RuntimeTag data_10496460;

extern "C" const RuntimeVTable data_1031ef38;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_1031ef38; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_10496460;
    if (data_10485eb4 == 0) {
        data_10485eb4 = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_037e7adc(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }
