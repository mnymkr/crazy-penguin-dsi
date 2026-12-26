// jrt: a small J2ME (CLDC/MIDP) runtime for code translated by j2cpp.py.
// Objects are reference counted (Ref<T>); Java exceptions are C++ exceptions (jrt::JavaThrow).
#pragma once
#include <stdint.h>
#include <string.h>
#include <string>
#include <vector>

namespace jrt {

struct JObject;

template <class T> class Ref {
    T* p = nullptr;
public:
    Ref() {}
    Ref(std::nullptr_t) {}
    explicit Ref(T* q) : p(q) { if (p) p->rc++; }
    Ref(const Ref& o) : p(o.p) { if (p) p->rc++; }
    Ref(Ref&& o) noexcept : p(o.p) { o.p = nullptr; }
    template <class U> Ref(const Ref<U>& o) : p(o.get()) { if (p) p->rc++; }
    __attribute__((always_inline)) ~Ref() { release(); }
    __attribute__((always_inline)) Ref& operator=(const Ref& o) { T* q = o.p; if (q) q->rc++; release(); p = q; return *this; }
    __attribute__((always_inline)) Ref& operator=(Ref&& o) noexcept { if (this != &o) { release(); p = o.p; o.p = nullptr; } return *this; }
    T* get() const { return p; }
    T* operator->() const { return p; }
    explicit operator bool() const { return p != nullptr; }
    // the count is checked inline; freeing the object (rare) is out of line
    __attribute__((always_inline)) void release() { T* q = p; p = nullptr; if (q && --q->rc == 0) destroy(q); }
    __attribute__((noinline)) static void destroy(T* q) { delete q; }
};

struct JObject {
    int32_t rc = 0;
    virtual ~JObject() {}
    virtual const char* jclass() const { return "java/lang/Object"; }
    virtual bool isA(const char* n) const;
    // Methods the runtime may call on game objects (overridden by translated classes).
    virtual void paint(Ref<JObject> g) {}
    virtual void keyPressed(int32_t k) {}
    virtual void keyReleased(int32_t k) {}
    virtual void keyRepeated(int32_t k) {}
    virtual void pointerPressed(int32_t x, int32_t y) {}
    virtual void pointerReleased(int32_t x, int32_t y) {}
    virtual void pointerDragged(int32_t x, int32_t y) {}
    virtual void showNotify() {}
    virtual void hideNotify() {}
    virtual void sizeChanged(int32_t w, int32_t h) {}
    virtual void run() {}
    virtual void commandAction(Ref<JObject> c, Ref<JObject> d) {}
    virtual void startApp() {}
    virtual void pauseApp() {}
    virtual void destroyApp(int32_t u) {}
    virtual void nextFrame() {}
    virtual void playerUpdate(Ref<JObject> p, Ref<JObject> ev, Ref<JObject> data) {}
    virtual Ref<JObject> toString();
    virtual int32_t equals(Ref<JObject> o) { return o.get() == this; }
    virtual int32_t hashCode() { return (int32_t)(intptr_t)this; }
};

} // namespace jrt

using jref = jrt::Ref<jrt::JObject>;

namespace jrt {

inline bool streq(const char* a, const char* b) { return strcmp(a, b) == 0; }

struct JavaThrow { jref obj; };

// Throwable with a class name and message.
struct JThrowable : JObject {
    const char* name;
    std::u16string msg;
    JThrowable(const char* n, const char* m = "") : name(n) { while (*m) msg += (char16_t)(unsigned char)*m++; }
    const char* jclass() const override { return name; }
    bool isA(const char* n) const override;
};

[[noreturn]] void throwNew(const char* cls, const char* msg = "");
[[noreturn]] void athrow(const jref& t);

#ifdef JRT_NPEADDR
[[noreturn]] void throwNPEAt();   // debug: the message holds the address of the null access
inline JObject* nn(const jref& r) {
    if (!r) throwNPEAt();
#else
inline JObject* nn(const jref& r) {
    if (!r) throwNew("java/lang/NullPointerException");
#endif
    return r.get();
}

bool instanceOf(const jref& o, const char* cls);
void checkcast(const jref& o, const char* cls);

inline int32_t idiv(int32_t a, int32_t b) {
    if (b == 0) throwNew("java/lang/ArithmeticException", "/ by zero");
    if (a == INT32_MIN && b == -1) return a;
    return a / b;
}
inline int32_t irem(int32_t a, int32_t b) {
    if (b == 0) throwNew("java/lang/ArithmeticException", "/ by zero");
    if (b == -1) return 0;
    return a % b;
}
inline int64_t ldiv(int64_t a, int64_t b) {
    if (b == 0) throwNew("java/lang/ArithmeticException", "/ by zero");
    if (a == INT64_MIN && b == -1) return a;
    return a / b;
}
inline int64_t lrem(int64_t a, int64_t b) {
    if (b == 0) throwNew("java/lang/ArithmeticException", "/ by zero");
    if (b == -1) return 0;
    return a % b;
}

// ---- arrays
struct JArrayBase : JObject {
    int32_t len = 0;
    const char* sig;
    explicit JArrayBase(const char* s) : sig(s) {}
    const char* jclass() const override { return sig; }
    bool isA(const char* n) const override { return streq(n, sig) || JObject::isA(n); }
};

template <class T> struct JArray : JArrayBase {
    T* data;
    JArray(int32_t n, const char* s) : JArrayBase(s) {
        if (n < 0) throwNew("java/lang/NegativeArraySizeException");
        len = n;
        data = new T[n > 0 ? n : 1]();
    }
    ~JArray() { delete[] data; }
};

[[noreturn]] void throwIndex(int32_t i);

inline int32_t alen(const jref& a) { return ((JArrayBase*)nn(a))->len; }

template <class T> inline T aget(const jref& a, int32_t i) {
    JArray<T>* arr = (JArray<T>*)nn(a);
    if ((uint32_t)i >= (uint32_t)arr->len) throwIndex(i);
    return arr->data[i];
}
template <class T> inline void aput(const jref& a, int32_t i, T v) {
    JArray<T>* arr = (JArray<T>*)nn(a);
    if ((uint32_t)i >= (uint32_t)arr->len) throwIndex(i);
    arr->data[i] = v;
}
inline void aputref(const jref& a, int32_t i, const jref& v) { aput<jref>(a, i, v); }

template <class T> inline jref newArray(int32_t n, const char* sig) { return jref(new JArray<T>(n, sig)); }
jref multiNewArray(const char* sig, int ndims, const int32_t* dims);

template <class T> inline T* adata(const jref& a) { return ((JArray<T>*)nn(a))->data; }

// ---- strings
struct JString : JObject {
    std::u16string s;
    JString() {}
    explicit JString(const std::u16string& v) : s(v) {}
    const char* jclass() const override { return "java/lang/String"; }
    bool isA(const char* n) const override { return streq(n, "java/lang/String") || JObject::isA(n); }
    jref toString() override { return jref(this); }
    int32_t equals(jref o) override;
    int32_t hashCode() override;
};
jref literal(const char16_t* s);
jref jstr(const std::u16string& s);
jref jstr(const char* s);
std::u16string& sval(const jref& s);   // throws NPE on null
std::string utf8(const jref& s);
jref classObject(const char* name);
jref newObject(const char* cls);       // allocate a library object for `new`

// ---- program entry (implemented in jrt.cpp)
int run_midlet();

} // namespace jrt

// Game-provided (generated)
void game_clinit_all();
jref game_new_midlet();
