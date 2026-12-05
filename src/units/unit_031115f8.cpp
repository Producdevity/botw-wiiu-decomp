#include "botw/teardown.h"
#include "botw/byaml_iter.h"
#include "botw/safe_string.h"
#include "botw/buffered_safe_string.h"

extern "C" void fn_0310d358(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0310d36c(void* p) { return false; }

extern "C" int fn_0310d374(void* p) { return -1; }

extern "C" int fn_0310d37c(void* p) { return -1; }

extern "C" bool fn_0310d384(void* p) { return false; }

extern "C" int fn_0310d38c(void* p) { return -1; }

extern "C" const float data_1027fd30;

extern "C" float fn_0310d394(void* p) { return data_1027fd30; }

extern "C" bool fn_0310d3a0(void* p) { return false; }

extern "C" bool fn_0310d3a8(void* p) { return false; }

extern "C" bool fn_0310d3b0(void* p) { return false; }

extern "C" bool fn_0310d3bc(void* p) { return false; }

extern "C" bool fn_0310d46c(void* p) { return true; }

extern "C" bool fn_0310d480(void* p) { return true; }

typedef signed char s8;

typedef int s32;

typedef unsigned int u32;

extern "C" unsigned* fn_0396bd98(unsigned*);

extern "C" bool fn_0396c2bc(const ByamlIter* iter, ByamlData* data, const char* key);

extern "C" bool fn_0396c450(const ByamlIter*, int*, const char*);

extern "C" s32 data_10280e40;

extern "C" s8 data_10280e4c;

extern "C" s32 fn_0310ef6c(void* root) {
    struct {
        s32 value;
        u32 child;
    } sp;

    fn_0396bd98(&sp.child);
    if (fn_0396c2bc((const ByamlIter*)root, (ByamlData*)&sp.child, (const char*)&data_10280e40) !=
        0) {
        sp.value = 0;
        if (fn_0396c450((struct ByamlIter*)&sp.child, &sp.value, (const char*)(&data_10280e4c)) !=
            0) {
            return 1;
        }
    }
    return 0;
}

extern "C" s32 data_10280e64;

extern "C" s8 data_10280e58;

extern "C" s32 fn_0310eff8(void* root) {
    struct {
        s32 value;
        u32 child;
    } sp;

    fn_0396bd98(&sp.child);
    if (fn_0396c2bc((const ByamlIter*)root, (ByamlData*)&sp.child, (const char*)&data_10280e64) !=
        0) {
        sp.value = 0;
        if (fn_0396c450((struct ByamlIter*)&sp.child, &sp.value, (const char*)(&data_10280e58)) !=
            0) {
            return 1;
        }
    }
    return 0;
}

extern "C" unsigned* fn_0396bd98(unsigned*);

extern "C" bool fn_0310e564(const void* self, unsigned* iter, const char* actor, bool x);

extern "C" s32 fn_0310eff8(void* arg0);

extern "C" s32 fn_0310f084(const void* self, const char* actor) {
    unsigned iter[2];
    fn_0396bd98(iter);
    s32 result = 0;
    if (fn_0310e564(self, iter, actor, true))
        result = fn_0310eff8(iter);
    return result;
}

extern "C" int fn_0310f564(int value, int index) { return index; }

extern "C" const char* fn_0310f56c(const unsigned* iter, const char* key,
                                   const SafeString* fallback, int x);

extern "C" const unsigned char data_10263910;

extern "C" const char data_10280ecc[];

extern "C" const char data_10280ed4[];

extern "C" const char* fn_0310f5d8(const void* self, const char* actor) {
    unsigned iter[2];
    fn_0396bd98(iter);
    const char* dummy = data_10280ed4;
    if (fn_0310e564(self, iter, actor, true)) {
        SafeString fallback;
        if (true) {
            fallback.string = dummy;
            fallback.vtable = &data_10263910;
        }
        return fn_0310f56c(iter, data_10280ecc, &fallback, 1);
    }
    return dummy;
}

struct ByamlIter;

extern "C" bool fn_0396c450(const ByamlIter* iter, int* value, const char* key);

extern "C" int fn_0310fc74(const ByamlIter* iter, const char* key, int fallback, bool unused) {
    int value;
    if (fn_0396c450(iter, &value, key)) {
        return value;
    }
    return fallback;
}

extern "C" void fn_03111d10(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03111d24(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03111df8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03111ecc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03111ee0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_031120c4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_031121e8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_031122bc(BufferedSafeString* self, const SafeString* other) {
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
