#include "botw/teardown.h"
#include "botw/ghs_intrinsics.h"
#include "botw/buffered_safe_string.h"
#include "botw/bounded_record_lookup.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_1053308c[];

extern "C" void* fn_02f5cc74() { return data_1053308c; }

extern "C" void fn_0305d994(void* object, unsigned flags);

extern "C" void fn_02f5d354(void* object, unsigned flags) {
    teardown::destroy<fn_0305d994, 4, 2>(object, flags);
}

typedef unsigned char u8;

typedef int s32;

extern "C" int fn_02f03a14(void*);

namespace {
struct Owner {
    char unknown_0[0x1B68];
    void* child;
};
} // namespace

extern "C" u8 fn_02f5d7dc(void* object) {
    Owner* owner = (Owner*)object;
    s32 result;
    void* child;

    child = owner->child;
    result = 0;
    if ((child != 0) && (fn_02f03a14(child) != 0)) {
        result = 1;
    }
    return result;
}

extern "C" int fn_02f5d864(void*);

namespace {
struct FlagQueryGate {
    char unknown_0[0x1FD5];
    u8 flag_1fd5;
};
} // namespace

extern "C" s32 fn_02f5d954(void* object) {
    if (static_cast<FlagQueryGate*>(object)->flag_1fd5 != 0 && fn_02f5d864(object) == 0) {
        return 1;
    }
    return 0;
}

extern "C" int fn_02eaa20c(int);

extern "C" int fn_02eaa254(void*);

extern "C" void fn_02f60c1c(void*, void*);

extern "C" void fn_02f60cd4(void*, void*);

extern "C" void* data_104698f8;

extern "C" void fn_02f60d8c(void* object) {
    if (fn_02eaa20c((s32)data_104698f8) != 0) {
        fn_02f60c1c(object, 0);
        return;
    }
    if (fn_02eaa254(data_104698f8) != 0) {
        fn_02f60cd4(object, 0);
    }
}

extern "C" void fn_02f63160(void*, void*);

namespace {
struct Other {
    char unknown_0[0x3C];
    void* const* vtable;
};
} // namespace

extern "C" void fn_02f63400(void* object, void* other) {
    void* const* vtable;
    if (other == 0) {
        fn_02f63160(object, other);
        return;
    }
    vtable = ((Other*)other)->vtable;
    if (((s32 (*)(void*))vtable[21])(other) != -1) {
        fn_02f63160(object, other);
    }
}

extern "C" bool fn_02ea3f6c(void*);

extern "C" void fn_02f63748(void*, void*);

extern "C" void* data_104698f8;

extern "C" void fn_02f639fc(void* object, void* mode) {
    if ((mode != (void*)1) || (fn_02ea3f6c(data_104698f8) == 0)) {
        fn_02f63748(object, mode);
    }
}

extern "C" void fn_02f661c0(void* context);

extern "C" void fn_02f5f42c(void* context);

extern "C" void fn_02f661d0(void* context) {
    __schedule_barrier();
    fn_02f661c0(context);
    fn_02f5f42c(context);
}

extern "C" void fn_02eaa1a8(void*, unsigned);

extern "C" void fn_02eaa1f8(void*);

extern "C" void fn_02eaa5b8(void*, unsigned);

extern "C" void fn_02f5f42c(void*);

extern "C" void fn_02f67124(void* object) {
    fn_02eaa1a8(data_104698f8, 3U);
    fn_02f5f42c(object);
    fn_02eaa1f8(data_104698f8);
    fn_02eaa5b8(data_104698f8, 2U);
}

extern "C" unsigned char fn_02f673a4(void* p) { return *((unsigned char*)p + 8593); }

extern "C" unsigned char fn_02f673ac(void* p) { return *((unsigned char*)p + 8592); }

extern "C" unsigned char fn_02f67584(void* p) { return *((unsigned char*)p + 8594); }

extern "C" int fn_02eaa2ac(int);

extern "C" int fn_02eaa50c(void*);

extern "C" void* data_104698f8;

extern "C" unsigned char fn_02f677bc(void) {
    int result = 0;
    if (fn_02eaa2ac((int)data_104698f8) != 0 && fn_02eaa50c(data_104698f8) == 0) {
        result = 1;
    }
    return result;
}

extern "C" void fn_03588264(void*);

extern "C" unsigned fn_02eaa2a4(void*);

extern "C" void fn_02f22f20(void*, void*);

extern "C" void* data_104722a8;

extern "C" void fn_02f67818(char* self) {
    if (*(void**)(self + 0x21A8) != 0) {
        fn_03588264(data_104722a8);
        fn_02f22f20(*(void**)(self + 0x21A8), (void*)fn_02eaa2a4(data_104698f8));
    }
}

extern "C" unsigned char fn_02f67870(void) {
    int result = 0;
    if (fn_02eaa2ac((int)data_104698f8) == 0 && fn_02eaa50c(data_104698f8) != 0) {
        result = 1;
    }
    return result;
}

extern "C" void fn_0383a31c(void*, int, float);

extern "C" void fn_03588268(void*);

extern "C" void* data_1047c6e0;

extern "C" const float data_1022fb48;

extern "C" const float data_1022f87c;

extern "C" void fn_02f678cc(char* self) {
    if (*(void**)(self + 0x21A8) != 0) {
        fn_0383a31c(data_1047c6e0, 0x1A, data_1022fb48);
        fn_0383a31c(data_1047c6e0, 0x1B, data_1022f87c);
        fn_03588268(data_104722a8);
        fn_02f22f20(*(void**)(self + 0x21A8), (void*)2);
    }
}

extern "C" int fn_0305dd24(void*);

extern "C" void fn_02f68610(int value) { fn_0305dd24((void*)(value + 4)); }

extern "C" int fn_02ea7a9c(void*);

extern "C" void fn_02ea952c(void*);

extern "C" void fn_02f687e4(void*, void*);

extern "C" void fn_02f68bf8(void* object) {
    fn_02ea952c(data_104698f8);
    fn_02f687e4(object, (void*)(fn_02ea7a9c(data_104698f8)));
}

extern "C" int fn_02f0433c(void*);

extern "C" void fn_02f6abdc(void* object) { fn_02f0433c(*(void**)((char*)object + 7016)); }

typedef unsigned int u32;

extern "C" void fn_02ea6a84(void*, unsigned);

extern "C" void fn_02f6b020(void*);

extern "C" void fn_02f6b080(void* object, u32 index) {
    if (index < 0xFU) {
        fn_02ea6a84(data_104698f8, index);
        fn_02f6b020(object);
    }
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02f6d3f0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02f6d4c4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02f6d648(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02f6d65c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02f6d7e0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02f6d7f4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02f6d808(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_02f6d81c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02f6d8f0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02f6d9c4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_02f6db2c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02f6dc00(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02f6dcd4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_02f6dcfc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02f6ddd0(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02f6dea4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_02f6dfe8(void* p) { return false; }

extern "C" BufferedSafeString* fn_02f6e0f8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02f6e1cc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned int fn_02f6e2e0(const void* owner) {
    const unsigned char* bytes = static_cast<const unsigned char*>(owner);
    return *reinterpret_cast<const unsigned int*>(bytes + 12);
}

extern "C" const unsigned char* fn_02f6e2e8(const void* owner, unsigned int index) {
    const bounded_record_lookup::RecordTables* tables =
        static_cast<const bounded_record_lookup::RecordTables*>(owner);
    typedef bounded_record_lookup::KeyRecord KeyRecord;
    const bounded_record_lookup::RecordArray<KeyRecord>& array = tables->keys;
    unsigned int offset = array.count;
    unsigned long records = reinterpret_cast<unsigned long>(array.records);
    if (index < offset) {
        offset = index * sizeof(KeyRecord);
        records += offset;
    }
    return reinterpret_cast<const KeyRecord*>(records)->key;
}

extern "C" const void* fn_02f6e338(const void* owner, unsigned int index) {
    const bounded_record_lookup::RecordTables* tables =
        static_cast<const bounded_record_lookup::RecordTables*>(owner);
    typedef bounded_record_lookup::ValueRecord ValueRecord;
    const bounded_record_lookup::RecordArray<ValueRecord>& array = tables->values;
    unsigned int offset = array.count;
    unsigned long records = reinterpret_cast<unsigned long>(array.records);
    if (index < offset) {
        offset = index * sizeof(ValueRecord);
        records += offset;
    }
    return reinterpret_cast<const ValueRecord*>(records)->value;
}

extern "C" float fn_02f6e358(void* p) { return data_1022f87c; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10486710, data_104917f0, data_1022f5d0, Pointer,
                            data_10486708, data_10486fec, data_1022f5c0, Pointer, data_10486700,
                            data_10486f80, data_1022f5b0, Token, data_104866fc, data_10486f7c,
                            data_1022f5a0, Token, data_104866f8, data_10486f78, data_1022f318);

extern "C" bool fn_02f6eba4(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" bool fn_02f6ece4(void* p) { return true; }

extern "C" unsigned char data_1022f718[];

extern "C" void* fn_02f6ecec() { return data_1022f718; }
