#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/ghs_intrinsics.h"
#include "botw/runtime_tag_query.h"

extern "C" void fn_038b0414(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_038b0468(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

// The word/float union is inferred from the observed copy ordering.
union Word {
    unsigned value;
    float scalar;
};

struct Record {
    char unknown_0[6776];
    Word kind;
    float values[16];
    char tail[60];
};

struct Records {
    char unknown_0[8];
    unsigned count;
    const Record* records;

    const Record& at(unsigned index) const {
        if (index < count)
            return records[index];
        return records[0];
    }
};

struct Summary {
    Word kind;
    float values[10];
};

extern "C" void fn_038b125c(const Records* self, unsigned index, Summary* output) {
    const Record* record = &self->at(index);
    output->kind = record->kind;
    output->values[0] = record->values[0];
    output->values[1] = record->values[1];
    output->values[2] = record->values[2];
    output->values[3] = record->values[3];
    output->values[4] = record->values[10];
    output->values[5] = record->values[12];
    output->values[6] = record->values[13];
    output->values[7] = record->values[14];
    output->values[8] = record->values[15];
    output->values[9] = record->values[11];
}

extern "C" void fn_038b3110(void*, void*) {}

extern "C" void fn_038b56c8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_038b584c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_038b58d0(void* p) { return true; }

extern "C" bool fn_038b58dc(void* p) { return true; }

extern "C" void fn_038b5904(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_038b596c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_038b5a40(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_030bb614(void* object, unsigned flags);

extern "C" void fn_0308e6d0(void* memory);

extern "C" void fn_038b5bb8(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        fn_030bb614(object, 2);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

extern "C" void fn_030bb668(void*);

extern "C" void fn_030bb69c(void*);

namespace {
struct Base {
    char unknown_0[0x54];
    void (*callback)(void*);
};
struct BaseCallbackTarget {
    char unknown_0[0x3C];
    int value_3c;
    char unknown_40[8];
    Base* base;
};
} // namespace

extern "C" void fn_038b5ccc(void* object) {
    Base* base;
    fn_030bb668(object);
    base = static_cast<BaseCallbackTarget*>(object)->base;
    base->callback(object);
    static_cast<BaseCallbackTarget*>(object)->value_3c = 0;
    fn_030bb69c(object);
}

typedef int s32;

typedef float f32;

extern "C" void fn_033e2f30(void*, void*);

extern "C" const float data_10331a10;

namespace {
struct Owner {
    char unknown_0[0x40];
    s32 base;
    char unknown_44[0x78];
    void* entry;
    f32 value;
};
} // namespace

extern "C" void fn_038b60d4(void* object) {
    Owner* owner = (Owner*)object;
    void* entry;

    entry = owner->entry;
    if (entry != 0) {
        fn_033e2f30((void*)(owner->base + 0x448), entry);
        owner->entry = 0;
    }
    owner->value = (f32)data_10331a10;
}

extern "C" void fn_038b6a00(void* p) { *(int*)((char*)p + 76) = 0; }

extern "C" bool fn_038b6a40(void* p) { return (*(unsigned*)((char*)p + 76) >> 1) & 1; }

extern "C" void fn_0308e6d0(void*);

extern "C" void fn_038b5bb8(void*, unsigned);

extern "C" void fn_03a83798(void*, unsigned);

extern "C" void fn_038b6bd0(void* object, s32 flags) {
    if (object != 0) {
        fn_03a83798((char*)object + 0x50, 2U);
        fn_038b5bb8(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void fn_038b7b34(void* p) { *(int*)((char*)p + 76) = 0; }

extern "C" void fn_038b7b40(void* p) { *(int*)((char*)p + 76) = 0; }

extern "C" bool fn_038b7b4c(void* p) { return (*(unsigned*)((char*)p + 76) >> 1) & 1; }

extern "C" void fn_038b7cb0(void* object, s32 flags) {
    if (object != 0) {
        fn_03a83798((char*)object + 0x50, 2U);
        fn_038b5bb8(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void fn_03a837f4(void*, int, void*);

extern "C" void fn_03a83d34(void*, int, int, int, int);

extern "C" void fn_03a83958(void*, void*, int, int);

extern "C" void fn_038b7f48(void* self, void* p1) {
    fn_03a837f4((char*)self + 80, 1, p1);
    fn_03a83d34((char*)self + 80, 6, 10, 0, 1);
    fn_03a83958((char*)self + 80, p1, 2, 1);
}

extern "C" void fn_038b8310(void* p) { *(int*)((char*)p + 76) = 0; }

extern "C" void fn_038b831c(void* p) { *(int*)((char*)p + 76) = 0; }

extern "C" int fn_038b8328(void* object) { return (*(int*)((char*)object + 76)) & 1; }

extern "C" void fn_038b84b8(void* object, s32 flags) {
    if (object != 0) {
        fn_03a83798((char*)object + 0x50, 2U);
        fn_038b5bb8(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void fn_038b941c(void* p) { *(int*)((char*)p + 76) = 0; }

extern "C" void fn_038b9428(void* p) { *(int*)((char*)p + 76) = 0; }

extern "C" bool fn_038b9434(void* p) { return (*(unsigned*)((char*)p + 76) >> 1) & 1; }

extern "C" void fn_038b97c0(void* object, s32 flags) {
    if (object != 0) {
        fn_03a83798((char*)object + 0x50, 2U);
        fn_038b5bb8(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void fn_038ba0ec(void* p) { *(int*)((char*)p + 76) = 0; }

extern "C" void fn_038ba0f8(void* p) { *(int*)((char*)p + 76) = 0; }

extern "C" bool fn_038ba104(void* p) { return (*(unsigned*)((char*)p + 76) >> 1) & 1; }

extern "C" void fn_038ba29c(void* object, s32 flags) {
    if (object != 0) {
        fn_03a83798((char*)object + 0x50, 2U);
        fn_038b5bb8(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void fn_038ba2fc(void* self, const void* src) {
    int* dst = (int*)((char*)self + 164);
    for (int i = 0; i < 4; i++) {
        dst[i] = ((const int*)src)[i];
    }
}

extern "C" void fn_038babe4(void* p) { *(int*)((char*)p + 76) = 0; }

extern "C" void fn_038babf0(void* p) { *(int*)((char*)p + 76) = 0; }

extern "C" int fn_038babfc(void* object) { return (*(int*)((char*)object + 76)) & 1; }

extern "C" void fn_038baf60(void* object) {
    Owner* owner = (Owner*)object;
    void* entry;

    entry = owner->entry;
    if (entry != 0) {
        fn_033e2f30((void*)(owner->base + 0x448), entry);
        owner->entry = 0;
    }
    owner->value = (f32)data_10331a10;
}

extern "C" void fn_038bb754(void* p) { *(int*)((char*)p + 76) = 0; }

extern "C" bool fn_038bb794(void* p) { return *(float*)((char*)p + 192) > data_10331a10; }

extern "C" void fn_038bb974(void* object, s32 flags) {
    if (object != 0) {
        fn_03a83798((char*)object + 0x50, 2U);
        fn_038b5bb8(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void fn_038bc6e8(void* p) { *(int*)((char*)p + 76) = 0; }

extern "C" void fn_038bc6f4(void* p) { *(int*)((char*)p + 76) = 0; }

extern "C" int fn_038bc700(void* object) { return (*(int*)((char*)object + 76)) & 1; }

extern "C" void fn_038bc86c(void* object, s32 flags) {
    if (object != 0) {
        fn_03a83798((char*)object + 0x50, 2U);
        fn_038b5bb8(object, 0U);
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}

extern "C" void fn_038bd948(void* self, void* p1) {
    fn_03a837f4((char*)self + 80, 1, p1);
    fn_03a83d34((char*)self + 80, 6, 10, 0, 1);
    fn_03a83958((char*)self + 80, p1, 2, 1);
}

extern "C" void fn_038bde8c(void* p) { *(int*)((char*)p + 76) = 0; }

extern "C" void fn_038bde98(void* p) { *(int*)((char*)p + 76) = 0; }

extern "C" int fn_038bdea4(void* object) { return (*(int*)((char*)object + 76)) & 1; }

extern "C" unsigned data_10493a80;

extern "C" RuntimeTag data_10493a7c;

extern "C" const RuntimeVTable data_10331a54;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_10331a54; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_10493a7c;
    if (data_10493a80 == 0) {
        data_10493a80 = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_038bdeb0(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

extern "C" bool fn_038bdf00(void* p) { return true; }

extern "C" bool fn_038bdf80(void* p) { return false; }

extern "C" bool fn_038be000(void* p) { return true; }

extern "C" int fn_038be080(void* p) { return 2; }

extern "C" int fn_038be100(void* p) { return 3; }

extern "C" int fn_038be180(void* p) { return 4; }

extern "C" int fn_038be200(void* p) { return 5; }

extern "C" int fn_038be280(void* p) { return 6; }

extern "C" int fn_038be300(void* p) { return 7; }

extern "C" int fn_038be380(void* p) { return 8; }

extern "C" void fn_038bf8d4(void*, void*, void*) {}

extern "C" void* fn_0308e578(unsigned size);

extern "C" unsigned* fn_038c360c(unsigned* context) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(4));
    if (context) {
        context[0] = 0;
    }
    return context;
}

extern "C" void fn_038c3648(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned char data_10332268[];

extern "C" void fn_038c3b28(void*);

namespace {
inline void destroy(void* object, unsigned flags) {
    __schedule_barrier();
    if (object != 0) {
        (*(const void**)object) = data_10332268;
        if ((*(int*)((char*)object + 116)) & 1) {
            fn_038c3b28(object);
        }
        if (flags & 1) {
            fn_0308e6d0(object);
        }
    }
}
} // namespace

extern "C" void fn_038c3c58(void* object, unsigned flags) { destroy(object, flags); }
