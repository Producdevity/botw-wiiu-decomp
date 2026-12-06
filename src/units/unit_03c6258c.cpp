extern "C" void* fn_0308e578(unsigned size);

namespace {
struct ZeroedWordPair {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_03c5f01c(void* storage) {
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

extern "C" void* fn_03c62e98(void* storage) {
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
