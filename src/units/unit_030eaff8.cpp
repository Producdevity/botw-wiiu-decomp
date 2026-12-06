#include "botw/action_static_param.h"
#include "botw/teardown.h"
#include "botw/buffered_safe_string.h"
#include "botw/runtime_tag_query.h"

extern "C" int fn_030e9a18(void* object) { return *(int*)(*(char**)(*(char**)object + 924) + 120); }

using namespace action_static_param;

extern "C" bool fn_03774e54(const void* program, void* value, const void* definition,
                            const void* key);

static inline const Definition* get_definition(const void* program, int type, int index) {
    const DefinitionBuffer* definitions = fn_037751c0(program, type);
    if (static_cast<unsigned int>(index) < definitions->count)
        return definitions->data + index;
    return definitions->data;
}

static inline bool get_static_param(const void* program, void* value, int type, const Action* owner,
                                    const void* key) {
    bool found =
        fn_03774e54(program, value, get_definition(program, type, owner->definition_index), key);
    return found;
}

extern "C" bool fn_030e9aa8(const void* action, void* value, const void* key) {
    const void* program = static_cast<const Action*>(action)->actor->param->program;
    const Action* self = static_cast<const Action*>(action);
    return get_static_param(program, value, self->table->get_type(self), self, key);
}

namespace {
typedef bool (*FallbackMethod)(void*, const void*);

struct DispatchTable {
    unsigned char unknown_0[220];
    FallbackMethod fallback;
};

struct Node {
    unsigned char unknown_0[12];
    const DispatchTable* table;
};
} // namespace

extern "C" bool fn_030e9e50(void* object, const void* key) {
    return static_cast<Node*>(object)->table->fallback(object, key);
}

extern "C" unsigned char data_1054aeb0[];

extern "C" void* fn_030e9e60() { return data_1054aeb0; }

extern "C" int fn_030e9fa4() { return 1; }

extern "C" int fn_030ea114() { return 1; }

extern "C" void fn_0315aec8(int);

extern "C" void fn_030ea310(void* object) { fn_0315aec8(*(int*)(*(char**)object + 912)); }

extern "C" void fn_030eb1e0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_0434bff8(int, int, int, int);

extern "C" BufferedSafeString* fn_030eb1f4(BufferedSafeString* self, const SafeString* other) {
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

extern "C" BufferedSafeString* fn_030eb2c8(BufferedSafeString* self, const SafeString* other) {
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

extern "C" void fn_030eb39c(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" unsigned data_10485ed0;

extern "C" RuntimeTag data_10486d38;

extern "C" const RuntimeVTable data_1027d728;

inline void* operator new(__typeof__(sizeof(0)), void* where) { return where; }

struct TypeInfo : RuntimeTag {
    TypeInfo() { vtable = &data_1027d728; }
};

static inline const RuntimeTag* getTypeInfo() {
    RuntimeTag& token = data_10486d38;
    if (data_10485ed0 == 0) {
        data_10485ed0 = 1;
        new (&token) TypeInfo;
    }
    return &token;
}

extern "C" bool fn_030eb554(const void*, const RuntimeTag* other) { return other == getTypeInfo(); }

extern "C" void fn_030eb73c(void* object, unsigned flags);

extern "C" void fn_030eb590(void* object, unsigned flags) {
    const unsigned release_flags = flags;
    teardown::destroy<fn_030eb73c, 4, 2>(object, release_flags);
}

extern "C" unsigned char data_1054ae90;

extern "C" const void* fn_030eb5e4() { return &data_1054ae90; }

extern "C" unsigned char data_1046ca38;

extern "C" const void* fn_030eb5f0() { return &data_1046ca38; }

extern "C" unsigned char data_1046ca3c;

extern "C" const void* fn_030eb5fc() { return &data_1046ca3c; }

extern "C" unsigned char data_1054ae98;

extern "C" const void* fn_030eb608() { return &data_1054ae98; }

extern "C" unsigned char data_1046ca44;

extern "C" const void* fn_030eb614() { return &data_1046ca44; }

extern "C" unsigned char data_1054aea4;

extern "C" const void* fn_030eb620() { return &data_1054aea4; }

extern "C" unsigned char data_1054ae80[];

extern "C" void* fn_030eb62c() { return data_1054ae80; }

extern "C" unsigned char data_1054aedc[];

extern "C" void* fn_030eb638() { return data_1054aedc; }

extern "C" unsigned char data_1046ca40[];

extern "C" void* fn_030eb644() { return data_1046ca40; }

extern "C" bool fn_030eb650(const unsigned char* object) { return (object[11] & 2) != 0; }

extern "C" bool fn_030eb65c(const unsigned char* object) { return (object[11] & 1) != 0; }

extern "C" bool fn_030eb668(const unsigned char* object) { return (object[11] & 4) != 0; }

extern "C" bool fn_030eb674(void* p) { return false; }

extern "C" bool fn_030eb67c(void* p) { return false; }

extern "C" bool fn_030eb684(void* p) { return true; }

extern "C" bool fn_030eb68c(void* p) { return true; }

extern "C" bool fn_030eb6a0(void* p) { return false; }

extern "C" bool fn_030eb6a8(void* p) { return false; }

extern "C" bool fn_030eb6b0(void* p) { return true; }

extern "C" bool fn_030eb6c0(void* p) { return false; }

extern "C" bool fn_030eb6c8(void* p) { return false; }

extern "C" bool fn_030eb6d0(void* p) { return true; }

extern "C" bool fn_030eb6d8(void* p) { return false; }

extern "C" bool fn_030eb6f8(void* p) { return false; }

extern "C" void* fn_0308e578(unsigned size);

extern "C" unsigned* fn_030eb700(unsigned* context) {
    if (!context)
        context = static_cast<unsigned*>(fn_0308e578(4));
    if (context) {
        context[0] = 0;
    }
    return context;
}

extern "C" unsigned fn_030eb970(const void* key);

namespace {

struct Entry {
    Entry* next;
    unsigned hash;
    unsigned unknown_8;
    void* payload;
    unsigned short kind;
    unsigned char marked;
};

typedef char EntrySize[sizeof(Entry) == 20 ? 1 : -1];

} // namespace

extern "C" void* fn_030ec10c(void* owner, const void* key, unsigned kind, bool mark) {
    unsigned hash = fn_030eb970(key);
    for (Entry* entry = *static_cast<Entry**>(owner); entry; entry = entry->next) {
        if (entry->hash == hash && entry->kind == kind) {
            void* payload = entry->payload;
            if (mark) {
                entry->marked = 1;
            }
            return payload;
        }
    }
    return 0;
}
