#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_tag_query.h"
#include "botw/proc_accessor.h"

extern "C" void fn_03789acc(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_03789ae0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_03789af4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_03789bc8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void* fn_0378a1b0(void* p) { return (char*)p + 10; }

extern "C" void* fn_037903a8(void*, void*);

extern "C" void* fn_0379024c(void*, void*);

extern "C" void* data_1047c244;

namespace {
struct Table {
    char unknown_0[0x1C];
    void (*callback)(void*, int);
};

struct TableCallbackTarget {
    char unknown_0[0xE8];
    Table* table;
};
} // namespace

extern "C" void fn_0378a864(void* object, int mode) {
    if (mode == 1) {
        void** holder = &data_1047c244;
        fn_037903a8(*holder, object);
        fn_0379024c(*holder, object);
        if (object != 0) {
            static_cast<TableCallbackTarget*>(object)->table->callback(object, 3);
        }
    }
}

struct StatefulEntry {
    char unknown_0[0x54];
    unsigned char state;
};

struct EntryOwner {
    char unknown_0[0x6c];
    StatefulEntry* entry;
};

extern "C" StatefulEntry* fn_0378af4c(void* object) {
    StatefulEntry* entry = static_cast<EntryOwner*>(object)->entry;
    if (entry != 0 && entry->state != 3) {
        return entry;
    }
    return 0;
}

extern "C" void fn_0378bdd0(void* p) { *((unsigned char*)p + 86) = 2; }

extern "C" BufferedSafeString* fn_0378c0f4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0378c1c8(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned data_10485cd0;

extern "C" RuntimeTag data_10485cd4;

extern "C" const RuntimeVTable data_103196e8;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_103196e8; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_10485cd4;
    if (data_10485cd0 == 0) {
        data_10485cd0 = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_0378c1dc(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

extern "C" void fn_0378c218(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" bool fn_0378c22c(void* p) { return true; }

extern "C" int fn_0378c234() { return 1; }

extern "C" bool fn_0378c23c(void* p) { return true; }

extern "C" bool fn_0378c254(void* p) { return true; }

extern "C" bool fn_0378c268(void* p) { return true; }

extern "C" bool fn_0378c27c(void* p) { return true; }

extern "C" bool fn_0378c2a8(void* p) { return false; }

extern "C" BufferedSafeString* fn_0378c2bc(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_0378c390(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_0378c464(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0378c4fc(void* object) {
    *(int*)object = 0;
    *(int*)((char*)object + 4) = 0;
}

extern "C" void* fn_0308e578(unsigned size);

extern "C" void* fn_0378c550(void* context) {
    if (!context)
        context = fn_0308e578(8);
    if (context) {
        *reinterpret_cast<unsigned char*>(static_cast<unsigned char*>(context) + 4) = 0;
        *static_cast<unsigned*>(context) = 0;
    }
    return context;
}

extern "C" void fn_0378c734(ProcLink* link) {
    if (link->data) {
        fn_0378c600(link->data, 1, link);
        link->data = 0;
    }
    link->flag = false;
}

struct StateRecord {
    int state;
};

struct StateRecordRef {
    StateRecord* record;
};

extern "C" bool fn_0378c788(const StateRecordRef* ref) {
    StateRecord* record = ref->record;
    return record != 0 && record->state == 2;
}

extern "C" int fn_0378c874(void* p) { return *reinterpret_cast<int*>(static_cast<char*>(p) + 8); }

extern "C" void fn_0378cb88(void* p) { *(int*)((char*)p + 0) = 1; }
