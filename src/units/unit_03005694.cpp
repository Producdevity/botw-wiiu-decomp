#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"
#include "botw/bounded_record_lookup.h"
#include "botw/runtime_type_chain.h"

extern "C" int fn_03002674() { return 0; }

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_0300734c(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_03007420(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned fn_03007434(void* p) { return *(unsigned*)((char*)p + 0); }

extern "C" bool fn_03007448(void* p) { return false; }

extern "C" bool fn_03007450(void* p) { return false; }

extern "C" bool fn_03007564(void* p) { return false; }

extern "C" unsigned int fn_03007818(const void* owner) {
    const unsigned char* bytes = static_cast<const unsigned char*>(owner);
    return *reinterpret_cast<const unsigned int*>(bytes + 12);
}

extern "C" const unsigned char* fn_03007820(const void* owner, unsigned int index) {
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

extern "C" const void* fn_03007870(const void* owner, unsigned int index) {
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

extern "C" const float data_1024df08;

extern "C" float fn_03007890(void* p) { return data_1024df08; }

DECLARE_RUNTIME_TYPE_CHAIN5(Chain, Pointer, data_10492158, data_1049215c, data_1024db74, Pointer,
                            data_10486708, data_10486fec, data_1024daec, Pointer, data_10486700,
                            data_10486f80, data_1024dadc, Token, data_104866fc, data_10486f7c,
                            data_1024dacc, Token, data_104866f8, data_10486f78, data_1024da8c);

extern "C" bool fn_03007fb0(const void*, const RuntimeTag* other) {
    return Chain::isDerivedFrom(other);
}

extern "C" bool fn_030082e4(void* p) { return true; }

extern "C" unsigned char data_1024dbec[];

extern "C" void* fn_030082ec() { return data_1024dbec; }
