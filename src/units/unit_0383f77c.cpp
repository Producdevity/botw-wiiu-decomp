extern "C" unsigned fn_0383e65c(void* p) { return *(unsigned*)((char*)p + 0); }

extern "C" int fn_0383e664(void* p) { return 28; }

namespace {

struct Target {
    unsigned char unknown_0[0xC];
    unsigned int serial;
};

struct TargetLink {
    Target* target;
    unsigned int serial;

    bool isValid() const { return target != 0 && target->serial == serial; }
};

struct TargetLinkPair {
    TargetLink first;
    TargetLink second;
};

} // namespace

// namespace

extern "C" bool fn_0383f634(const TargetLinkPair* pair) {
    return pair->first.isValid() || pair->second.isValid();
}
