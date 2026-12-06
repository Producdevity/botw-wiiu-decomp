extern "C" void* fn_0308e578(unsigned size);

namespace {
struct ZeroedWordPair {
    unsigned first;
    unsigned second;
};
} // namespace

extern "C" void* fn_03c6a794(void* storage) {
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

extern "C" void* fn_03c6b5bc(void* storage) {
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
