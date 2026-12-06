#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/bounded_record_lookup.h"
#include "botw/runtime_type_chain.h"

extern "C" unsigned char data_105322f0[];

extern "C" void* fn_02f500f4() { return data_105322f0; }

extern "C" void fn_02f50abc(unsigned int* output, const unsigned int* input) {
    output[0] = input[0];
    output[1] = input[1];
}

extern "C" void fn_02f50ad0(int a0) {}

extern "C" void fn_02f50ad4(unsigned int* output, const unsigned int* input) {
    output[2] = input[0];
    output[3] = input[1];
}

extern "C" int fn_02f524f8(void* object) { return *(int*)((char*)object + 37476); }

extern "C" unsigned char data_1053276c[];

extern "C" void fn_02f525f0(void*, int, void*);

extern "C" void fn_03082d88(int, void*, void*);

extern "C" unsigned* fn_03a38bf4(unsigned* context);

namespace {
struct HandleContextTarget {
    unsigned char unknown_0[24];
    int handle;
};
} // namespace

extern "C" void fn_02f52644(void* object, int enabled) {
    unsigned int context;
    int mode;

    fn_03a38bf4((unsigned*)(&context));
    mode = 5;
    if (enabled != 0) {
        mode = 4;
    }
    fn_02f525f0(object, mode, &context);
    fn_03082d88(static_cast<HandleContextTarget*>(object)->handle, data_1053276c, &context);
}

extern "C" unsigned short data_10533088;

extern "C" unsigned char fn_02f53050() { return static_cast<unsigned char>(data_10533088 & 1u); }

extern "C" void fn_02f53ce8(void* object) { *(int*)((char*)object + 37472) = 0; }

extern "C" int fn_02f51834(void);

extern "C" int data_10532b44;

namespace {
struct Table {
    unsigned count;
    int entries;
};
} // namespace

extern "C" int fn_02f55df8(void) {
    int index = fn_02f51834();
    if (index >= 6) {
        return 0;
    }
    int entry = ((Table*)&data_10532b44)->entries;
    if ((unsigned)index < ((Table*)&data_10532b44)->count) {
        entry += index * 0x5C;
    }
    return entry;
}

extern "C" unsigned char fn_02f56820(void* p) { return *((unsigned char*)p + 20); }

extern "C" int fn_02eaa2ac(int);

extern "C" int fn_02eaa50c(void*);

extern "C" void* data_104698f8;

extern "C" unsigned char fn_02f56c24(void) {
    int result = 0;
    int handle = (int)data_104698f8;
    if (fn_02eaa2ac(handle) != 0 && fn_02eaa50c(data_104698f8) == 0) {
        result = 1;
    }
    return result;
}

extern "C" void fn_03588264(void*);

extern "C" unsigned fn_02eaa2a4(void*);

extern "C" void fn_02f22f20(void*, void*);

extern "C" void* data_104722a8;

extern "C" void fn_02f56c80(char* self) {
    if (*(void**)(self + 0x907C) != 0) {
        fn_03588264(data_104722a8);
        fn_02f22f20(*(void**)(self + 0x907C), (void*)fn_02eaa2a4(data_104698f8));
    }
}

extern "C" unsigned char fn_02f56cd8(void) {
    int result = 0;
    if (fn_02eaa2ac((int)data_104698f8) == 0 && fn_02eaa50c(data_104698f8) != 0) {
        result = 1;
    }
    return result;
}

extern "C" void fn_0383a31c(void*, int, float);

extern "C" void fn_03588268(void*);

extern "C" void* data_1047c6e0;

extern "C" const float data_1022e974;

extern "C" const float data_1022e774;

extern "C" void fn_02f56d34(char* self) {
    if (*(void**)(self + 0x907C) != 0) {
        fn_0383a31c(data_1047c6e0, 0x1A, data_1022e974);
        fn_0383a31c(data_1047c6e0, 0x1B, data_1022e774);
        fn_03588268(data_104722a8);
        fn_02f22f20(*(void**)(self + 0x907C), (void*)2);
    }
}

extern "C" void fn_02f5ae1c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_02f5ae30(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02f5af04(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02f5b1c8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02f5b1dc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02f5b360(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02f5b374(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02f5b388(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_02f5b39c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02f5b470(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02f5b544(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_02f5b6ac(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02f5b780(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02f5b854(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_02f5b9bc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_02f5ba90(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_02f5bb64(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned fn_02f5bb78(void* p) { return *(unsigned*)((char*)p + 0); }

extern "C" bool fn_02f5bb8c(void* p) { return false; }

extern "C" bool fn_02f5bb94(void* p) { return false; }

extern "C" bool fn_02f5bca8(void* p) { return false; }

extern "C" unsigned int fn_02f5bf58(const void* owner) {
    const unsigned char* bytes = static_cast<const unsigned char*>(owner);
    return *reinterpret_cast<const unsigned int*>(bytes + 12);
}

extern "C" const unsigned char* fn_02f5bf60(const void* owner, unsigned int index) {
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

extern "C" const void* fn_02f5bfb0(const void* owner, unsigned int index) {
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

extern "C" float fn_02f5bfd0(void* p) { return data_1022e774; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_104917e8, data_104917ec, data_1022e50c, Pointer,
                            data_10486708, data_10486fec, data_1022e4fc, Pointer, data_10486700,
                            data_10486f80, data_1022e4ec, Token, data_104866fc, data_10486f7c,
                            data_1022e4dc, Token, data_104866f8, data_10486f78, data_1022e2ec);

extern "C" bool fn_02f5c6ec(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" bool fn_02f5c880(void* p) { return true; }

extern "C" unsigned char data_1022e5c4[];

extern "C" void* fn_02f5c8bc() { return data_1022e5c4; }
