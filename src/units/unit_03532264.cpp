#include "botw/teardown.h"
#include "botw/runtime_type_chain.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_tag_query.h"

namespace {
struct Target {
    unsigned char unknown_0[12];
    unsigned int id;
};

struct Slot {
    Target* target;
    unsigned int id;
};
} // namespace

extern "C" void* fn_03530688();

extern "C" int fn_03b8f1e0(void*);

extern "C" int fn_035306a4() {
    int entry;
    Target* target;
    Slot* slot;

    slot = (Slot*)fn_03530688();
    if (slot != 0) {
        target = slot->target;
        if ((target != 0) && (target->id == slot->id)) {
            entry = fn_03b8f1e0(target);
            if (entry != 0) {
                return entry + 52;
            }
        }
    }
    return 0;
}

extern "C" const unsigned char data_102d9470[];

extern "C" void fn_035486b0(void* object, unsigned flags);

extern "C" void fn_03532374(void* object, unsigned flags) {
    __schedule_barrier();
    if (object) {
        const unsigned char* const dispatch_table = data_102d9470;
        *reinterpret_cast<const unsigned char**>(static_cast<unsigned char*>(object) + 12) =
            dispatch_table;
        fn_035486b0(static_cast<unsigned char*>(object) + 12, 0);
        if (flags & 1)
            fn_0308e6d0(object);
    }
}

DECLARE_RUNTIME_TYPE_CHAIN3(Chain, Token, data_1048d4d4, data_10494254, data_102d9354, Token,
                            data_10486c80, data_104912b4, data_102d9344, Token, data_10486c7c,
                            data_104912b0, data_102d92bc);

extern "C" bool fn_035323d4(const void*, const RuntimeTag* other) {
    if (other == Chain::Class0::address())
        return true;
    return other == Chain::Class1::address() ? 1u : (other == Chain::Class2::address()) & 0xffu;
}

extern "C" void fn_03532490(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_035324a8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0353257c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03532650(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned data_10486c7c;

extern "C" RuntimeTag data_104912b0;

extern "C" const RuntimeVTable data_102d92bc;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_102d92bc; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_104912b0;
    if (data_10486c7c == 0) {
        data_10486c7c = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_03532690(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }
