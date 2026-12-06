#include "botw/runtime_tag_query.h"
#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_type_chain.h"

extern "C" bool fn_03719c1c(void* p) { return false; }

extern "C" unsigned data_10486300;

extern "C" RuntimeTag data_10495dac;

extern "C" const RuntimeVTable data_1030b470;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_1030b470; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_10495dac;
    if (data_10486300 == 0) {
        data_10486300 = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_03719d04(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

extern "C" void fn_03719d40(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" int fn_03719d54() { return 0; }

extern "C" const float data_1030b464;

extern "C" float fn_03719d5c(void* p) { return data_1030b464; }

extern "C" int fn_03719d6c(void* p) { return -1; }

extern "C" bool fn_03719d74(void* p) { return true; }

extern "C" bool fn_03719d7c(void* p) { return true; }

extern "C" const float data_1030b4b4;

extern "C" float fn_03719da0(void* p) { return data_1030b4b4; }

extern "C" bool fn_03719dc0(void* p) { return true; }

extern "C" bool fn_03719dc8(void* p) { return false; }

extern "C" bool fn_03719dd0(void* p) { return false; }

extern "C" int fn_03719de0(void* p) { return -1; }

extern "C" int fn_03719de8(void* p) { return -1; }

extern "C" bool fn_03719df0(void* p) { return false; }

extern "C" bool fn_03719df8(void* p) { return false; }

extern "C" bool fn_03719e04(void* p) { return false; }

extern "C" void fn_0371b268(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0371b27c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0371b290(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0371b2a4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" const unsigned char data_10263910;

namespace {
struct Context {
    void* payload;
    const void* dispatch;
};
} // namespace

extern "C" void* fn_0371b46c(void* memory, void* payload) {
    __schedule_barrier();
    if (!memory) {
        memory = fn_0308e578(sizeof(Context));
        if (!memory)
            return memory;
    }
    Context* context = static_cast<Context*>(memory);
    context->payload = payload;
    context->dispatch = &data_10263910;
    return memory;
}

extern "C" bool fn_0371b6c4(void* p) { return true; }

extern "C" bool fn_0371b6d0(void* p) { return true; }

extern "C" void fn_0371b6f8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0371b70c(void* p) { return true; }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0371b740(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0371b814(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0371b8e8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_030bb668(void*);

extern "C" void fn_030bb69c(void*);

extern "C" void fn_03743cd0(void*);

namespace {
struct Object {
    unsigned char unknown_0[0x5F0];
    unsigned char lock[1];
};
} // namespace

extern "C" void fn_0371f8c8(void* object, void* item) {
    void* lock = ((Object*)object)->lock;
    fn_030bb668(lock);
    fn_03743cd0(item);
    fn_030bb69c(lock);
}

extern "C" void fn_03721240(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_037212e0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_037212f4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03721308(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0372131c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03721330(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03721c48(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03721c5c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03721c70(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03722010(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void* fn_03722a58(void* memory, void* payload) {
    __schedule_barrier();
    if (!memory) {
        memory = fn_0308e578(sizeof(Context));
        if (!memory)
            return memory;
    }
    Context* context = static_cast<Context*>(memory);
    context->payload = payload;
    context->dispatch = &data_10263910;
    return memory;
}

extern "C" void fn_03722c18(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03722d98(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03722dac(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03722e80(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03722f54(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_03722fd0(void* p) { return true; }

extern "C" void fn_03723000(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_03723018(void* p) { return true; }

extern "C" bool fn_03723024(void* p) { return true; }

extern "C" void fn_0372304c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03723060(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03723134(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0372321c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_037232f0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_037233c4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_10485f00, data_10491374, data_1030bef8, Token,
                            data_10485ef8, data_10491370, data_1030bed8, Token, data_10485ef4,
                            data_10491324, data_1030bcc0);

extern "C" bool fn_037233d8(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" int fn_03723494(void* p) { return 20; }

extern "C" int fn_0372349c(void* p) { return 4; }

extern "C" int fn_037235a0(void* p) { return 1192; }

extern "C" int fn_037235a8(void* p) { return 4; }

extern "C" int fn_03723768(void* p) { return 584; }

extern "C" int fn_03723770(void* p) { return 4; }

extern "C" int fn_03723a7c(void* p) { return 1288; }

extern "C" int fn_03723a84(void* p) { return 4; }

extern "C" int fn_03723c44(void* p) { return 756; }

extern "C" int fn_03723c4c(void* p) { return 4; }

extern "C" int fn_03723e0c(void* p) { return 780; }

extern "C" int fn_03723e14(void* p) { return 4; }

extern "C" int fn_03724220(void* p) { return 804; }

extern "C" int fn_03724228(void* p) { return 4; }

extern "C" int fn_03724510(void* p) { return 716; }

extern "C" int fn_03724518(void* p) { return 4; }

extern "C" int fn_037246d8(void* p) { return 720; }

extern "C" int fn_037246e0(void* p) { return 4; }

extern "C" int fn_03724c64(void* p) { return 748; }

extern "C" int fn_03724c6c(void* p) { return 4; }

extern "C" int fn_03725610(void* p) { return 836; }

extern "C" int fn_03725618(void* p) { return 4; }

extern "C" int fn_03725f50(void* p) { return 580; }

extern "C" int fn_03725f58(void* p) { return 4; }

extern "C" int fn_0372765c(void* p) { return 2544; }

extern "C" int fn_03727664(void* p) { return 4; }

extern "C" int fn_03727a28(void* p) { return 724; }

extern "C" int fn_03727a30(void* p) { return 4; }

extern "C" int fn_03727df4(void* p) { return 10956; }

extern "C" int fn_03727dfc(void* p) { return 4; }

extern "C" int fn_03728324(void* p) { return 584; }

extern "C" int fn_0372832c(void* p) { return 4; }

extern "C" int fn_03729550(void* p) { return 1804; }

extern "C" int fn_03729558(void* p) { return 4; }

extern "C" int fn_0372a7d4(void* p) { return 636; }

extern "C" int fn_0372a7dc(void* p) { return 4; }

extern "C" int fn_0372af10(void* p) { return 636; }

extern "C" int fn_0372af18(void* p) { return 4; }

extern "C" int fn_0372b64c(void* p) { return 636; }

extern "C" int fn_0372b654(void* p) { return 4; }

extern "C" int fn_0372be30(void* p) { return 716; }

extern "C" int fn_0372be38(void* p) { return 4; }

extern "C" int fn_0372c44c(void* p) { return 1380; }

extern "C" int fn_0372c454(void* p) { return 4; }

extern "C" int fn_0372cae0(void* p) { return 860; }

extern "C" int fn_0372cae8(void* p) { return 4; }

extern "C" int fn_0372d15c(void* p) { return 580; }

extern "C" int fn_0372d164(void* p) { return 4; }

extern "C" int fn_0372d528(void* p) { return 588; }

extern "C" int fn_0372d530(void* p) { return 4; }

extern "C" int fn_0372d8f4(void* p) { return 20; }

extern "C" int fn_0372d8fc(void* p) { return 4; }

extern "C" int fn_0372de54(void* p) { return 584; }

extern "C" int fn_0372de5c(void* p) { return 4; }

extern "C" int fn_0372e3b4(void* p) { return 472; }

extern "C" int fn_0372e3bc(void* p) { return 4; }

extern "C" BufferedSafeString* fn_0372e480(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0372e554(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0372e628(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned char* fn_0372e63c(unsigned char* base, unsigned index) {
    if (index < 28) {
        return base + index * 48;
    }
    return base;
}

extern "C" void fn_03743fa8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03743fbc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03744090(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03744164(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

namespace {
struct Storage {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_03744518(void* storage) {
    Storage* result;
    if (!storage) {
        result = static_cast<Storage*>(fn_0308e578(sizeof(Storage)));
        if (!result)
            return result;
    } else {
        result = static_cast<Storage*>(storage);
    }
    result->second = 0;
    result->first = 0;
    return result;
}

extern "C" void fn_03744688(void*, void*) {}

extern "C" void* fn_03771974(void* memory, void* payload) {
    __schedule_barrier();
    if (!memory) {
        memory = fn_0308e578(sizeof(Context));
        if (!memory)
            return memory;
    }
    Context* context = static_cast<Context*>(memory);
    context->payload = payload;
    context->dispatch = &data_10263910;
    return memory;
}

extern "C" void fn_037719c4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03771ee0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03771f24(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03771f68(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03771fac(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03771ff0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0377206c(void* p) { return true; }

extern "C" bool fn_037720a0(void* p) { return true; }

extern "C" bool fn_037720ac(void* p) { return true; }

extern "C" void fn_037720d4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" int fn_037720e8() { return 28296; }

extern "C" unsigned char data_1030e2ec[];

extern "C" void* fn_037720f0() { return data_1030e2ec; }

extern "C" unsigned char data_1030e270[];

extern "C" void* fn_037720fc() { return data_1030e270; }

extern "C" unsigned char data_1030e29c[];

extern "C" void* fn_03772108() { return data_1030e29c; }

extern "C" unsigned char data_1030ec38[];

extern "C" void* fn_03772114() { return data_1030ec38; }

extern "C" unsigned char data_1030ebc0[];

extern "C" void* fn_03772120() { return data_1030ebc0; }

extern "C" unsigned char data_1030ec44[];

extern "C" void* fn_0377212c() { return data_1030ec44; }

extern "C" unsigned char data_1030ec54[];

extern "C" void* fn_03772138() { return data_1030ec54; }

extern "C" unsigned char data_1030ec60[];

extern "C" void* fn_03772144() { return data_1030ec60; }

extern "C" unsigned char data_1030e2f4[];

extern "C" void* fn_03772150() { return data_1030e2f4; }

extern "C" unsigned char data_1030ec6c[];

extern "C" void* fn_0377215c() { return data_1030ec6c; }

extern "C" unsigned char data_1030eb6c[];

extern "C" void* fn_03772168() { return data_1030eb6c; }

extern "C" unsigned char data_1030ec7c[];

extern "C" void* fn_03772174() { return data_1030ec7c; }

extern "C" unsigned char data_1030ec88[];

extern "C" void* fn_03772180() { return data_1030ec88; }

extern "C" unsigned char data_1030e290[];

extern "C" void* fn_0377218c() { return data_1030e290; }

extern "C" unsigned char data_1030ec94[];

extern "C" void* fn_03772198() { return data_1030ec94; }

extern "C" unsigned char data_1030e2a4[];

extern "C" void* fn_037721a4() { return data_1030e2a4; }

extern "C" unsigned char data_1030e2fc[];

extern "C" void* fn_037721b0() { return data_1030e2fc; }

extern "C" unsigned char data_1030e294[];

extern "C" void* fn_037721bc() { return data_1030e294; }

extern "C" unsigned char data_1030eca0[];

extern "C" void* fn_037721c8() { return data_1030eca0; }

extern "C" unsigned char data_1030eb78[];

extern "C" void* fn_037721d4() { return data_1030eb78; }

extern "C" unsigned char data_1030ecb0[];

extern "C" void* fn_037721e0() { return data_1030ecb0; }

extern "C" unsigned char data_1030e304[];

extern "C" void* fn_037721ec() { return data_1030e304; }

extern "C" unsigned char data_1030e30c[];

extern "C" void* fn_037721f8() { return data_1030e30c; }

extern "C" unsigned char data_1030e314[];

extern "C" void* fn_03772204() { return data_1030e314; }

extern "C" unsigned char data_1030e2ac[];

extern "C" void* fn_03772210() { return data_1030e2ac; }

extern "C" unsigned char data_1030eb84[];

extern "C" void* fn_0377221c() { return data_1030eb84; }

extern "C" unsigned char data_1030ebcc[];

extern "C" void* fn_03772228() { return data_1030ebcc; }

extern "C" unsigned char data_1030ecc4[];

extern "C" void* fn_03772234() { return data_1030ecc4; }

extern "C" unsigned char data_1030ecd0[];

extern "C" void* fn_03772240() { return data_1030ecd0; }

extern "C" unsigned char data_1030eb90[];

extern "C" void* fn_0377224c() { return data_1030eb90; }

extern "C" unsigned char data_1030ece0[];

extern "C" void* fn_03772258() { return data_1030ece0; }

extern "C" unsigned char data_1030e31c[];

extern "C" void* fn_03772264() { return data_1030e31c; }

extern "C" unsigned char data_1030e2b4[];

extern "C" void* fn_03772270() { return data_1030e2b4; }

extern "C" unsigned char data_1030e2bc[];

extern "C" void* fn_0377227c() { return data_1030e2bc; }

extern "C" unsigned char data_1030e324[];

extern "C" void* fn_03772288() { return data_1030e324; }

extern "C" unsigned char data_1030ecec[];

extern "C" void* fn_03772294() { return data_1030ecec; }

extern "C" unsigned char data_1030ebd8[];

extern "C" void* fn_037722a0() { return data_1030ebd8; }

extern "C" unsigned char data_1030ecf8[];

extern "C" void* fn_037722ac() { return data_1030ecf8; }

extern "C" unsigned char data_1030e298[];

extern "C" void* fn_037722b8() { return data_1030e298; }

extern "C" unsigned char data_1030ed08[];

extern "C" void* fn_037722c4() { return data_1030ed08; }

extern "C" unsigned char data_1030e32c[];

extern "C" void* fn_037722d0() { return data_1030e32c; }

extern "C" unsigned char data_1030ed18[];

extern "C" void* fn_037722dc() { return data_1030ed18; }

extern "C" unsigned char data_1030e334[];

extern "C" void* fn_037722e8() { return data_1030e334; }

extern "C" unsigned char data_1030ed24[];

extern "C" void* fn_037722f4() { return data_1030ed24; }

extern "C" unsigned char data_1030ed38[];

extern "C" void* fn_03772300() { return data_1030ed38; }

extern "C" unsigned char data_1030ebe4[];

extern "C" void* fn_0377230c() { return data_1030ebe4; }

extern "C" unsigned char data_1030ebf0[];

extern "C" void* fn_03772318() { return data_1030ebf0; }

extern "C" unsigned char data_1030ed48[];

extern "C" void* fn_03772324() { return data_1030ed48; }

extern "C" unsigned char data_1030e33c[];

extern "C" void* fn_03772330() { return data_1030e33c; }

extern "C" unsigned char data_1030e344[];

extern "C" void* fn_0377233c() { return data_1030e344; }

extern "C" unsigned char data_1030e34c[];

extern "C" void* fn_03772348() { return data_1030e34c; }

extern "C" unsigned char data_1030e2c4[];

extern "C" void* fn_03772354() { return data_1030e2c4; }

extern "C" unsigned char data_1030ebfc[];

extern "C" void* fn_03772360() { return data_1030ebfc; }

extern "C" unsigned char data_1030eb9c[];

extern "C" void* fn_0377236c() { return data_1030eb9c; }

extern "C" unsigned char data_1030ed54[];

extern "C" void* fn_03772378() { return data_1030ed54; }

extern "C" unsigned char data_1030ed60[];

extern "C" void* fn_03772384() { return data_1030ed60; }

extern "C" unsigned char data_1030ed70[];

extern "C" void* fn_03772390() { return data_1030ed70; }

extern "C" unsigned char data_1030ed80[];

extern "C" void* fn_0377239c() { return data_1030ed80; }

extern "C" unsigned char data_1030ed8c[];

extern "C" void* fn_037723a8() { return data_1030ed8c; }

extern "C" unsigned char data_1030eba8[];

extern "C" void* fn_037723b4() { return data_1030eba8; }

extern "C" unsigned char data_1030e2cc[];

extern "C" void* fn_037723c0() { return data_1030e2cc; }

extern "C" unsigned char data_1030ed98[];

extern "C" void* fn_037723cc() { return data_1030ed98; }

extern "C" unsigned char data_1030e354[];

extern "C" void* fn_037723d8() { return data_1030e354; }

extern "C" unsigned char data_1030eda4[];

extern "C" void* fn_037723e4() { return data_1030eda4; }

extern "C" unsigned char data_1030ec08[];

extern "C" void* fn_037723f0() { return data_1030ec08; }

extern "C" unsigned char data_1030edb0[];

extern "C" void* fn_037723fc() { return data_1030edb0; }

extern "C" unsigned char data_1030ec14[];

extern "C" void* fn_03772408() { return data_1030ec14; }

extern "C" unsigned char data_1030e35c[];

extern "C" void* fn_03772414() { return data_1030e35c; }

extern "C" unsigned char data_1030e364[];

extern "C" void* fn_03772420() { return data_1030e364; }

extern "C" unsigned char data_1030e278[];

extern "C" void* fn_0377242c() { return data_1030e278; }

extern "C" unsigned char data_1030edc0[];

extern "C" void* fn_03772438() { return data_1030edc0; }

extern "C" unsigned char data_1030e2d4[];

extern "C" void* fn_03772444() { return data_1030e2d4; }

extern "C" unsigned char data_1030ec24[];

extern "C" void* fn_03772450() { return data_1030ec24; }

extern "C" unsigned char data_1030edd0[];

extern "C" void* fn_0377245c() { return data_1030edd0; }

extern "C" unsigned char data_1030e2dc[];

extern "C" void* fn_03772468() { return data_1030e2dc; }

extern "C" unsigned char data_1030e280[];

extern "C" void* fn_03772474() { return data_1030e280; }

extern "C" unsigned char data_1030ebb4[];

extern "C" void* fn_03772480() { return data_1030ebb4; }

extern "C" unsigned char data_1030e288[];

extern "C" void* fn_0377248c() { return data_1030e288; }

extern "C" unsigned char data_1030eddc[];

extern "C" void* fn_03772498() { return data_1030eddc; }

extern "C" void fn_037752dc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03775304(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03775348(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0377538c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_037753d0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03775414(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_03775458(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0377552c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03775600(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03775614(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_03775690(void* p) { return true; }

extern "C" bool fn_0377569c(void* p) { return true; }

extern "C" void fn_037756c4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_037756d8(void* p) { return true; }

extern "C" void fn_03775708(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03776e88(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}
