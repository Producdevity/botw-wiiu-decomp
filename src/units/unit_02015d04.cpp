#include "botw/buffered_safe_string.h"
#include "botw/teardown.h"

extern "C" void fn_0200ec40(void*);

extern "C" void fn_0201e7e4(void*);

extern "C" void fn_02b1ffe0(void*);

namespace {
struct Entry {
    char data[0x84];
};

struct EntryArrayOwner {
    char unknown_0[0xE8C];
    char block_e8c[1];
    char unknown_e8d[0x1854 - 0xE8D];
    Entry entries[5];
};
} // namespace

extern "C" void fn_0200ed5c(void* object) {
    fn_0201e7e4(object);
    fn_02b1ffe0(static_cast<EntryArrayOwner*>(object)->block_e8c);
    fn_0200ec40(static_cast<EntryArrayOwner*>(object)->entries[0].data);
    fn_0200ec40(static_cast<EntryArrayOwner*>(object)->entries[1].data);
    fn_0200ec40(static_cast<EntryArrayOwner*>(object)->entries[2].data);
    fn_0200ec40(static_cast<EntryArrayOwner*>(object)->entries[3].data);
    fn_0200ec40(static_cast<EntryArrayOwner*>(object)->entries[4].data);
}

extern "C" void fn_0200bfcc(int, int, int, int);

extern "C" BufferedSafeString* fn_02016340(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0200bfcc((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" void fn_02016414(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02016428(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_02016ab0(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0200bfcc((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" BufferedSafeString* fn_02016b84(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0200bfcc((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" void fn_02016c58(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02016cd4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02016ec0(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" void fn_02016ed4(void* object, unsigned flags) {
    if (object && (flags & 1))
        fn_0308e6d0(object);
}

extern "C" BufferedSafeString* fn_02016f0c(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0200bfcc((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" bool fn_020170e0(void*) { return false; }

extern "C" bool fn_020170e8(void*) { return false; }

extern "C" bool fn_020170f8(void*) { return false; }

extern "C" BufferedSafeString* fn_02017198(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0200bfcc((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" BufferedSafeString* fn_0201726c(BufferedSafeString* self, const SafeString* other) {
    int copyLength = -1;
    const SafeString& source = *other;
    char* destination = self->string;
    const char* text = safe_string_cstr(&source);
    if (destination != text) {
        if (copyLength < 0)
            copyLength = safe_string_length(&source);
        if (copyLength >= self->size)
            copyLength = self->size - 1;
        fn_0200bfcc((int)destination, (int)text, copyLength, 0);
        destination[copyLength] = data_10263a00[0];
    }
    return self;
}

extern "C" const float data_10003738;

extern "C" float fn_020173a0(void* p) { return data_10003738; }

extern "C" bool fn_02017594(void*) { return true; }

extern "C" {
extern unsigned char data_10462c20;
}

extern "C" unsigned char fn_020175c4(void) { return data_10462c20; }

namespace {
struct EntryView {
    short status;
    unsigned char unknown_2[6];
    void* value;
    unsigned char unknown_c[16];
};
struct TableView {
    unsigned char unknown_0[48];
    unsigned count;
    EntryView* entries;
    const EntryView* at(unsigned index) const { return index < count ? entries + index : entries; }
};
typedef char EntryStride[sizeof(EntryView) == 28 ? 1 : -1];
} // namespace

extern "C" void* fn_02017840(void* context, unsigned index) {
    const TableView* table = static_cast<const TableView*>(context);
    const EntryView* entry = table->at(index);
    if (entry->status != 3)
        return 0;
    return entry->value;
}
