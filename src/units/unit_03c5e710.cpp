extern "C" void* fn_0308e578(unsigned size);

namespace {
struct ZeroedWordPair {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_03c5be1c(void* storage) {
    if (!storage) {
        storage = fn_0308e578(sizeof(ZeroedWordPair));
        if (!storage)
            return storage;
    }
    ZeroedWordPair* result = static_cast<ZeroedWordPair*>(storage);
    result->first = 0;
    result->second = 0;
    return result;
}

extern "C" void fn_03c5be5c() {}

namespace {
struct Node {
    int value;
    int field_4;
    int field_8;
    int field_c;
};
} // namespace

extern "C" void fn_03c5d268(void* self, int value) {
    Node* node = (Node*)self;
    if (node != 0 || (node = (Node*)fn_0308e578(0x10)) != 0) {
        node->value = value;
        node->field_4 = 0;
        node->field_8 = -1;
        node->field_c = -1;
    }
}
