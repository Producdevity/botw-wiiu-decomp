#ifndef BOTW_SEAD_SAFE_STRING_H
#define BOTW_SEAD_SAFE_STRING_H

extern "C" const unsigned char data_10263a00[];

namespace sead {

template <typename T> class SafeStringBase {
  public:
    SafeStringBase();
    explicit SafeStringBase(const T* string);
    virtual ~SafeStringBase() {}
    virtual SafeStringBase& operator=(const SafeStringBase& other);
    virtual void assureTerminationImpl_() const {}

    const T* mStringTop;
};

typedef SafeStringBase<char> SafeString;

} // namespace sead

#endif
