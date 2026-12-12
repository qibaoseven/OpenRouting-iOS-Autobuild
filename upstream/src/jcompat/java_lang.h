/*
 * Copyright (C) 2014 Alfons Wirtz — C++/Qt port of FreeRouting (GPLv3)
 */
#ifndef FR_JAVA_LANG_H
#define FR_JAVA_LANG_H

#include <QtCore/QString>
#include <QtCore/QStringList>
#include <QtCore/QPoint>
#include <QtCore/QUrl>
#include <QtCore/QtGlobal>
#include <cstdint>
#include <cmath>
#include <cfloat>
#include <climits>
#include <iostream>
#include <memory>
#include <vector>
#include <functional>
#include <stdexcept>
#include <sstream>
#include <typeindex>
#include <unordered_map>
#include <cstddef>
#include <type_traits>
#include <utility>
#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <QtCore/QRegularExpression>

namespace java {

inline QString fr_qstring(const char16_t* d, int n)
{
#if QT_VERSION >= QT_VERSION_CHECK(6, 0, 0)
    return QString::fromUtf16(d, n);
#else
    return QString::fromUtf16(reinterpret_cast<const ushort*>(d), n);
#endif
}

// MSVC rejects std::is_polymorphic<T> when T is incomplete (C2139). Nested
// `if constexpr (is_complete<T>::value && std::is_polymorphic<T>::value)` is
// not enough: MSVC still instantiates both operands of &&.
template<typename T, typename = void>
struct is_complete : std::false_type {};
template<typename T>
struct is_complete<T, std::void_t<decltype(sizeof(T))>> : std::true_type {};

template<typename T, bool Complete = is_complete<T>::value>
struct is_polymorphic_safe : std::false_type {};
template<typename T>
struct is_polymorphic_safe<T, true> : std::is_polymorphic<T> {};

// dynamic_cast across the virtual Object hierarchy walks all bases with
// type_info string compares. The result offset depends only on the vptr of
// the source subobject (it fixes the dynamic type and the subobject), so
// cache it per thread in a small direct-mapped table.
template<typename T, typename S>
inline T cached_dynamic_cast(S* p)
{
    static_assert(std::is_pointer<T>::value, "pointer target expected");
    if (!p)
        return nullptr;
    struct Slot { const void* vptr; std::ptrdiff_t off; };
    constexpr std::ptrdiff_t no_match = PTRDIFF_MIN;
    thread_local Slot cache[16];
    const void* vptr = *reinterpret_cast<const void* const*>(p);
    const std::uintptr_t h = reinterpret_cast<std::uintptr_t>(vptr);
    Slot& s = cache[((h >> 3) ^ (h >> 9)) & 15];
    const char* src = reinterpret_cast<const char*>(p);
    if (s.vptr == vptr) {
        if (s.off == no_match)
            return nullptr;
        return reinterpret_cast<T>(const_cast<char*>(src + s.off));
    }
    T r = dynamic_cast<T>(p);
    s.vptr = vptr;
    s.off = r ? reinterpret_cast<const char*>(r) - src : no_match;
    return r;
}

namespace lang {

using String = QString;

struct Class;

class Object {
public:
    virtual ~Object() = default;
    virtual bool equals(const Object* o) const { return this == o; }
    virtual bool equals(Object* o) { return this == o; }
    virtual int32_t hashCode() const { return static_cast<int32_t>(reinterpret_cast<uintptr_t>(this)); }
    virtual String toString()
    {
        return QStringLiteral("Object@%1").arg(reinterpret_cast<quintptr>(this), 0, 16);
    }
    String toString() const { return const_cast<Object*>(this)->toString(); }
    virtual int32_t compareTo(Object* o)
    {
        if (this == o)
            return 0;
        return this < o ? -1 : 1;
    }
    virtual Class* getClass() const;
    bool operator==(const Object& o) const { return equals(&o); }
};

/** java.lang.Enum: toString() is the constant name, not Object@hex. */
class Enum : public Object {
public:
    QString name;
    int32_t ord = 0;
    int32_t ordinal() const { return ord; }
    String toString() override { return name; }
};

class StringBox : public Object {
public:
    QString value;
    explicit StringBox(const QString& s = QString()) : value(s) {}
    String toString() override { return value; }
};

inline Object* box_string(const QString& s) { return new StringBox(s); }

struct ObjRef {
    Object* p = nullptr;
    QString s;
    bool has_str = false;
    ObjRef() = default;
    ObjRef(std::nullptr_t) : p(nullptr) {}
    ObjRef(Object* o) : p(o) {}
    ObjRef(const QString& str) : p(box_string(str)), s(str), has_str(true) {}
    template<typename T>
    operator T*() const
    {
        if constexpr (std::is_same<T, Object>::value)
            return p;
        else if constexpr (is_polymorphic_safe<T>::value)
            return cached_dynamic_cast<T*>(p);
        else
            return reinterpret_cast<T*>(p);
    }
    operator QString() const
    {
        if (has_str)
            return s;
        return p ? p->toString() : QString();
    }
    Object* get() const { return p; }
    Object* operator->() const { return p; }
};

using Comparable = Object;

class Throwable : public std::runtime_error {
public:
    explicit Throwable(const String& m = QString()) : std::runtime_error(m.toStdString()), message(m) {}
    String getMessage() const { return message; }
    void printStackTrace() const { std::cerr << what() << std::endl; }
    String message;
};

class Exception : public Throwable {
public:
    using Throwable::Throwable;
};
class RuntimeException : public Exception {
public:
    using Exception::Exception;
};
class SecurityException : public RuntimeException {
public:
    using RuntimeException::RuntimeException;
};
class NullPointerException : public RuntimeException {
public:
    using RuntimeException::RuntimeException;
};
class IllegalArgumentException : public RuntimeException {
public:
    using RuntimeException::RuntimeException;
};
class IndexOutOfBoundsException : public RuntimeException {
public:
    using RuntimeException::RuntimeException;
};
class ClassCastException : public RuntimeException {
public:
    using RuntimeException::RuntimeException;
};
class ArithmeticException : public RuntimeException {
public:
    using RuntimeException::RuntimeException;
};
class ArrayIndexOutOfBoundsException : public IndexOutOfBoundsException {
public:
    using IndexOutOfBoundsException::IndexOutOfBoundsException;
};
class Error : public Throwable {
public:
    using Throwable::Throwable;
};
class IOException;
}

namespace io {
class IOException : public lang::Exception {
public:
    using lang::Exception::Exception;
};
}

namespace lang {

struct Math {
    static constexpr double PI = 3.14159265358979323846;
    static constexpr double E = 2.71828182845904523536;
    static int32_t abs(int32_t v) { return v < 0 ? -v : v; }
    static int64_t abs(int64_t v) { return v < 0 ? -v : v; }
    static double abs(double v) { return std::fabs(v); }
    static float abs(float v) { return std::fabs(v); }
    static int32_t max(int32_t a, int32_t b) { return a > b ? a : b; }
    static int64_t max(int64_t a, int64_t b) { return a > b ? a : b; }
    static double max(double a, double b) { return a > b ? a : b; }
    static int32_t min(int32_t a, int32_t b) { return a < b ? a : b; }
    static int64_t min(int64_t a, int64_t b) { return a < b ? a : b; }
    static double min(double a, double b) { return a < b ? a : b; }
    static double sqrt(double v) { return std::sqrt(v); }
    static double pow(double a, double b) { return std::pow(a, b); }
    static double floor(double v) { return std::floor(v); }
    static double ceil(double v) { return std::ceil(v); }
    static int64_t round(double v) { return static_cast<int64_t>(std::round(v)); }
    static double sin(double v) { return std::sin(v); }
    static double cos(double v) { return std::cos(v); }
    static double tan(double v) { return std::tan(v); }
    static double atan2(double y, double x) { return std::atan2(y, x); }
    static double acos(double v) { return std::acos(v); }
    static double asin(double v) { return std::asin(v); }
    static double exp(double v) { return std::exp(v); }
    static double log(double v) { return std::log(v); }
    static double log10(double v) { return std::log10(v); }
    static double hypot(double x, double y) { return std::hypot(x, y); }
    static double rint(double v) { return std::rint(v); }
    static double max(double a, int32_t b) { return a > b ? a : b; }
    static double max(int32_t a, double b) { return a > b ? a : b; }
    static double min(double a, int32_t b) { return a < b ? a : b; }
    static double min(int32_t a, double b) { return a < b ? a : b; }
    static double toRadians(double d) { return d * PI / 180.0; }
    static double toDegrees(double d) { return d * 180.0 / PI; }
    static int32_t signum(int32_t v) { return v < 0 ? -1 : (v > 0 ? 1 : 0); }
    static int32_t round(float v) { return static_cast<int32_t>(std::round(v)); }
};

struct Number : public Object {
    double value = 0;
    Number() = default;
    explicit Number(double v) : value(v) {}
    virtual int32_t intValue() const { return static_cast<int32_t>(value); }
    virtual double doubleValue() const { return value; }
    virtual float floatValue() const { return static_cast<float>(value); }
    virtual int64_t longValue() const { return static_cast<int64_t>(value); }
    String toString() override { return QString::number(value, 'g', 8); }
};

struct Float : public Object {
    static constexpr float MAX_VALUE = FLT_MAX;
    static constexpr float MIN_VALUE = FLT_MIN;
    float value = 0;
    Float() = default;
    Float(float v) : value(v) {}
    float floatValue() const { return value; }
    double doubleValue() const { return value; }
    int32_t intValue() const { return static_cast<int32_t>(value); }
    int64_t longValue() const { return static_cast<int64_t>(value); }
    String toString() override { return QString::number(value, 'g', 8); }
    static String toString(float v) { return QString::number(v, 'g', 8); }
    static String toString(double v) { return QString::number(v, 'g', 17); }
    static Float* valueOf(float v) { return new Float(v); }
    static float parseFloat(const String& s) { return s.toFloat(); }
    int32_t compareTo(Object* o) override
    {
        if (auto* f = dynamic_cast<Float*>(o))
            return value < f->value ? -1 : (value > f->value ? 1 : 0);
        return Object::compareTo(o);
    }
};

struct Integer : public Object {
    static constexpr int32_t MAX_VALUE = 2147483647;
    static constexpr int32_t MIN_VALUE = static_cast<int32_t>(0x80000000);
    int32_t value = 0;
    Integer() = default;
    Integer(int32_t v) : value(v) {}
    String toString() override { return QString::number(value); }
    int32_t intValue() const { return value; }
    int64_t longValue() const { return value; }
    float floatValue() const { return static_cast<float>(value); }
    double doubleValue() const { return value; }
    static String toString(int32_t v) { return QString::number(v); }
    static int32_t parseInt(const String& s) { return s.toInt(); }
    static Integer* valueOf(int32_t v) { return new Integer(v); }
    static Integer* valueOf(const String& s) { return valueOf(s.toInt()); }
    int32_t compareTo(Object* o) override
    {
        if (auto* i = dynamic_cast<Integer*>(o))
            return value < i->value ? -1 : (value > i->value ? 1 : 0);
        return Object::compareTo(o);
    }
};

struct Long : public Object {
    static constexpr int64_t MAX_VALUE = 9223372036854775807LL;
    static constexpr int64_t MIN_VALUE = static_cast<int64_t>(0x8000000000000000ULL);
    int64_t value = 0;
    Long() = default;
    Long(int64_t v) : value(v) {}
    String toString() override { return QString::number(value); }
    int64_t longValue() const { return value; }
    int32_t intValue() const { return static_cast<int32_t>(value); }
    float floatValue() const { return static_cast<float>(value); }
    double doubleValue() const { return static_cast<double>(value); }
    static String toString(int64_t v) { return QString::number(v); }
    static int64_t parseLong(const String& s) { return s.toLongLong(); }
    static Long* valueOf(int64_t v) { return new Long(v); }
    int32_t compareTo(Object* o) override
    {
        if (auto* l = dynamic_cast<Long*>(o))
            return value < l->value ? -1 : (value > l->value ? 1 : 0);
        return Object::compareTo(o);
    }
};

struct Double : public Object {
    static constexpr double MAX_VALUE = DBL_MAX;
    static constexpr double MIN_VALUE = DBL_MIN;
    static constexpr double NaN = NAN;
    static constexpr double POSITIVE_INFINITY = INFINITY;
    static constexpr double NEGATIVE_INFINITY = -INFINITY;
    double value = 0;
    Double() = default;
    Double(double v) : value(v) {}
    double doubleValue() const { return value; }
    float floatValue() const { return static_cast<float>(value); }
    int32_t intValue() const { return static_cast<int32_t>(value); }
    int64_t longValue() const { return static_cast<int64_t>(value); }
    String toString() override { return QString::number(value, 'g', 17); }
    static String toString(double v) { return QString::number(v, 'g', 17); }
    static double parseDouble(const String& s) { return s.toDouble(); }
    static bool isNaN(double v) { return std::isnan(v); }
    static bool isInfinite(double v) { return std::isinf(v); }
    static Double* valueOf(double v) { return new Double(v); }
    static Double* valueOf(const String& s) { return valueOf(s.toDouble()); }
    int32_t compareTo(Object* o) override
    {
        if (auto* d = dynamic_cast<Double*>(o))
            return value < d->value ? -1 : (value > d->value ? 1 : 0);
        return Object::compareTo(o);
    }
};

struct Character {
    static int32_t digit(int32_t ch, int32_t radix)
    {
        if (radix < 2 || radix > 36)
            return -1;
        int32_t v = -1;
        if (ch >= '0' && ch <= '9')
            v = ch - '0';
        else if (ch >= 'a' && ch <= 'z')
            v = 10 + (ch - 'a');
        else if (ch >= 'A' && ch <= 'Z')
            v = 10 + (ch - 'A');
        if (v < 0 || v >= radix)
            return -1;
        return v;
    }
    static bool isDigit(int32_t ch) { return digit(ch, 10) >= 0; }
};

struct Boolean : public Object {
    bool value = false;
    Boolean() = default;
    explicit Boolean(bool v) : value(v) {}
    static Boolean* valueOf(bool v) { return new Boolean(v); }
    bool booleanValue() const { return value; }
    bool boolValue() const { return value; }
    String toString() override { return value ? QStringLiteral("true") : QStringLiteral("false"); }
};

struct Class : public Object {
    const std::type_info* ti = nullptr;
    Class() = default;
    explicit Class(const std::type_info& t) : ti(&t) {}
    String getName() const { return ti ? QString(ti->name()) : QString(); }
    QUrl getResource(const QString& name) const
    {
        QString p = name;
        if (!p.startsWith(':'))
            p = p.startsWith('/') ? (":" + p) : (":/" + p);
        return QUrl(p);
    }
    Class* getClass() const override { return const_cast<Class*>(this); }
};

inline bool operator==(Object* o, const QString& s)
{
    return o && o->toString() == s;
}
inline bool operator!=(Object* o, const QString& s)
{
    return !(o == s);
}

inline Class* Object::getClass() const
{
    static std::unordered_map<std::type_index, Class*> cache;
    std::type_index ix(typeid(*this));
    auto it = cache.find(ix);
    if (it != cache.end())
        return it->second;
    Class* c = new Class(typeid(*this));
    cache.emplace(ix, c);
    return c;
}

struct System {
    struct Out {
        Out& print(const String& s) { std::cout << s.toStdString(); return *this; }
        Out& print(int32_t v) { std::cout << v; return *this; }
        Out& print(int64_t v) { std::cout << v; return *this; }
        Out& print(double v) { std::cout << v; return *this; }
        Out& print(bool v) { std::cout << (v ? "true" : "false"); return *this; }
        Out& println(const String& s = QString()) { std::cout << s.toStdString() << std::endl; return *this; }
        Out& println(int32_t v) { std::cout << v << std::endl; return *this; }
        Out& println(int64_t v) { std::cout << v << std::endl; return *this; }
        Out& println(double v) { std::cout << v << std::endl; return *this; }
        Out& println(bool v) { std::cout << (v ? "true" : "false") << std::endl; return *this; }
        Out& println(const Object* o) { std::cout << (o ? o->toString().toStdString() : "null") << std::endl; return *this; }
    };
    static Out out;
    static Out err;
    static int64_t currentTimeMillis();
    static int64_t nanoTime();
    template<typename T>
    static void arraycopy(const std::vector<T>& src, int32_t srcPos, std::vector<T>& dest, int32_t destPos, int32_t length)
    {
        for (int32_t i = 0; i < length; ++i)
            dest[destPos + i] = src[srcPos + i];
    }
    struct RuntimeApi {
        void exit(int32_t code) { ::exit(code); }
    };
    static RuntimeApi* getRuntime() { static RuntimeApi r; return &r; }
};

inline System::Out System::out{};
inline System::Out System::err{};

class Runtime {
public:
    static Runtime& getRuntime() { static Runtime r; return r; }
    void exit(int32_t code) { ::exit(code); }
};

} // namespace lang

template<typename T>
class Array {
public:
    using Store = typename std::conditional<std::is_same<T, bool>::value, int8_t, T>::type;
private:
    struct Impl {
        std::vector<Store> v;
        int32_t length = 0;
    };
    std::shared_ptr<Impl> impl;
public:
    int32_t length = 0;
    bool is_null = true;
    Array() = default;
    explicit Array(int32_t n)
        : impl(std::make_shared<Impl>()), is_null(false)
    {
        const int32_t n0 = n > 0 ? n : 0;
        impl->v.resize(static_cast<size_t>(n0));
        impl->length = n0;
        length = n0;
    }
    Array(std::initializer_list<T> i)
        : impl(std::make_shared<Impl>()), is_null(false)
    {
        impl->v.resize(i.size());
        size_t k = 0;
        for (const T& x : i)
            impl->v[k++] = static_cast<Store>(x);
        impl->length = static_cast<int32_t>(i.size());
        length = impl->length;
    }
    Array& operator=(std::initializer_list<T> i)
    {
        *this = Array(i);
        return *this;
    }
    Array(std::nullptr_t) : is_null(true) {}
    Array(const Array&) = default;
    Array(Array&& o) noexcept
        : impl(std::move(o.impl)), length(o.length), is_null(o.is_null)
    {
        o.impl.reset();
        o.length = 0;
        o.is_null = true;
    }
    Array& operator=(const Array&) = default;
    Array& operator=(Array&& o) noexcept
    {
        if (this != &o)
        {
            impl = std::move(o.impl);
            length = o.length;
            is_null = o.is_null;
            o.impl.reset();
            o.length = 0;
            o.is_null = true;
        }
        return *this;
    }
    template<typename U, typename = std::enable_if_t<
        !std::is_same<U, T>::value &&
        (std::is_convertible<U, T>::value || std::is_same<T, lang::Object*>::value)>>
    Array(const Array<U>& o) : length(o.length), is_null(o.is_null)
    {
        if (is_null)
            return;
        impl = std::make_shared<Impl>();
        impl->v.resize(static_cast<size_t>(length > 0 ? length : 0));
        impl->length = length;
        for (int32_t i = 0; i < length; ++i)
        {
            if constexpr (std::is_convertible<U, T>::value)
                impl->v[static_cast<size_t>(i)] = static_cast<Store>(o[i]);
            else
                impl->v[static_cast<size_t>(i)] = Store{};
        }
    }
    template<typename U, typename = std::enable_if_t<!std::is_same<U, T>::value>>
    Array& operator=(const Array<U>& o)
    {
        *this = Array<T>(o);
        return *this;
    }
    Array& operator=(std::nullptr_t)
    {
        impl.reset();
        length = 0;
        is_null = true;
        return *this;
    }
    Store& operator[](int32_t i) { return impl->v[static_cast<size_t>(i)]; }
    const Store& operator[](int32_t i) const { return impl->v[static_cast<size_t>(i)]; }
    Store& operator[](QChar c) { return (*this)[static_cast<int32_t>(c.unicode())]; }
    const Store& operator[](QChar c) const { return (*this)[static_cast<int32_t>(c.unicode())]; }
    Array& operator*() { return *this; }
    const Array& operator*() const { return *this; }
    Array* operator->() { return this; }
    const Array* operator->() const { return this; }
    auto begin() { return impl->v.begin(); }
    auto end() { return impl->v.end(); }
    auto begin() const { return impl->v.cbegin(); }
    auto end() const { return impl->v.cend(); }
    bool operator!() const { return is_null; }
    explicit operator bool() const { return !is_null; }
    bool operator==(const Array& o) const { return impl == o.impl; }
    bool operator!=(const Array& o) const { return impl != o.impl; }
    friend bool operator==(const Array& a, std::nullptr_t) { return a.is_null; }
    friend bool operator!=(const Array& a, std::nullptr_t) { return !a.is_null; }
    friend bool operator==(std::nullptr_t, const Array& a) { return a.is_null; }
    friend bool operator!=(std::nullptr_t, const Array& a) { return !a.is_null; }
    void set_length(int32_t n)
    {
        is_null = false;
        if (!impl)
            impl = std::make_shared<Impl>();
        const int32_t n0 = n > 0 ? n : 0;
        impl->v.resize(static_cast<size_t>(n0));
        impl->length = n0;
        length = n0;
    }
};

template<typename> struct is_java_array : std::false_type {};
template<typename T> struct is_java_array<Array<T>> : std::true_type {};

inline QString as_string(const QString& s) { return s; }
inline QString as_string(lang::Object* o)
{
    if (auto* b = dynamic_cast<lang::StringBox*>(o))
        return b->value;
    return o ? o->toString() : QString();
}
inline QString as_string(const lang::ObjRef& r)
{
    if (r.has_str)
        return r.s;
    return as_string(r.p);
}
inline bool is_string(lang::Object* o) { return dynamic_cast<lang::StringBox*>(o) != nullptr; }
inline bool is_string(const QString&) { return true; }
inline bool is_string(const lang::ObjRef& r)
{
    return r.has_str || dynamic_cast<lang::StringBox*>(r.p) != nullptr;
}

template<typename T>
inline T& iterate(T* p) { return *p; }

template<typename T>
inline typename std::enable_if<!std::is_pointer<typename std::decay<T>::type>::value, T>::type
iterate(T&& r) { return std::forward<T>(r); }

template<typename T, typename U>
inline T narrow(U p)
{
    if constexpr (std::is_same<T, U>::value)
        return p;
    else if constexpr (std::is_pointer<T>::value && std::is_pointer<U>::value)
    {
        using Tp = typename std::remove_pointer<T>::type;
        using Up = typename std::remove_pointer<U>::type;
        if constexpr (std::is_convertible<U, T>::value)
            return p;
        else if constexpr (is_polymorphic_safe<Up>::value && is_polymorphic_safe<Tp>::value)
        {
            // Java instanceof / (T) across sibling interfaces (Item* → Connectable*).
            // Cast via the unique Object subobject so virtual MI cross-casts
            // do not depend on the static source pointer.
            if constexpr (std::is_base_of<lang::Object, Up>::value
                          || std::is_same<Up, lang::Object>::value)
            {
                lang::Object* o = p;
                if constexpr (!std::is_same<Up, lang::Object>::value)
                    o = dynamic_cast<lang::Object*>(p);
                if (!o)
                    return nullptr;
                return cached_dynamic_cast<T>(o);
            }
            return cached_dynamic_cast<T>(p);
        }
        else
            return reinterpret_cast<T>(p);
    }
    else if constexpr (std::is_same<T, lang::Object*>::value
                       && std::is_same<typename std::decay<U>::type, QString>::value)
        return lang::box_string(p);
    else if constexpr (std::is_pointer<T>::value && std::is_integral<typename std::decay<U>::type>::value)
    {
        if constexpr (std::is_same<T, lang::Integer*>::value)
            return lang::Integer::valueOf(static_cast<int32_t>(p));
        else if constexpr (std::is_same<T, lang::Float*>::value)
            return lang::Float::valueOf(static_cast<float>(p));
        else if constexpr (std::is_same<T, lang::Object*>::value)
            return lang::Integer::valueOf(static_cast<int32_t>(p));
        else
            return reinterpret_cast<T>(static_cast<uintptr_t>(p));
    }
    else if constexpr (std::is_same<T, lang::Object*>::value && std::is_floating_point<typename std::decay<U>::type>::value)
        return lang::Float::valueOf(static_cast<float>(p));
    else if constexpr (std::is_same<typename std::decay<U>::type, lang::ObjRef>::value)
    {
        if constexpr (std::is_pointer<T>::value)
        {
            using Pointee = typename std::remove_pointer<T>::type;
            if constexpr (std::is_same<Pointee, lang::Object>::value)
                return p.get();
            else if constexpr (is_polymorphic_safe<Pointee>::value)
                return cached_dynamic_cast<T>(p.get());
            else
                return reinterpret_cast<T>(p.get());
        }
        else if constexpr (std::is_same<T, QString>::value)
            return as_string(p);
        else
            return T{};
    }
    else if constexpr (std::is_same<T, lang::Boolean*>::value && (std::is_same<typename std::decay<U>::type, bool>::value || std::is_integral<typename std::decay<U>::type>::value))
        return lang::Boolean::valueOf(static_cast<bool>(p));
    else if constexpr (std::is_pointer<T>::value && std::is_same<typename std::decay<U>::type, std::nullptr_t>::value)
        return nullptr;
    else if constexpr (std::is_pointer<T>::value && !std::is_pointer<typename std::decay<U>::type>::value)
    {
        // Java: GeneralPath p = new GeneralPath();  /  (Rectangle2D) clip.getBounds()
        using Pointee = typename std::remove_pointer<T>::type;
        using U0 = typename std::decay<U>::type;
        if constexpr (is_complete<Pointee>::value && is_complete<U0>::value)
        {
            if constexpr (std::is_class<Pointee>::value && std::is_class<U0>::value)
            {
                if constexpr (std::is_copy_constructible<Pointee>::value
                              && (std::is_same<Pointee, U0>::value || std::is_base_of<Pointee, U0>::value))
                    return new Pointee(p);
                // Java Point extends Point2D: value types with a converting ctor
                // (Point → Point2D*, QPoint → Point2D*, …) must heap-allocate, not yield nullptr.
                else if constexpr (std::is_constructible<Pointee, const U0&>::value
                                   && !std::is_base_of<lang::Object, U0>::value)
                    return new Pointee(p);
            }
        }
        return nullptr;
    }
    else if constexpr (!std::is_pointer<T>::value && std::is_pointer<typename std::decay<U>::type>::value)
        return T{};
    else
        return static_cast<T>(p);
}

template<typename A, typename B>
inline auto fr_mod(A a, B b)
{
    if constexpr (std::is_floating_point<A>::value || std::is_floating_point<B>::value)
        return std::fmod(static_cast<double>(a), static_cast<double>(b));
    else
        return a % b;
}

template<typename A, typename B>
inline bool fr_eq(const A& a, const B& b)
{
    using A0 = typename std::decay<A>::type;
    using B0 = typename std::decay<B>::type;
    if constexpr (std::is_same<A0, lang::Integer*>::value && std::is_integral<B0>::value)
        return a != nullptr && a->intValue() == static_cast<int32_t>(b);
    else if constexpr (std::is_same<B0, lang::Integer*>::value && std::is_integral<A0>::value)
        return b != nullptr && b->intValue() == static_cast<int32_t>(a);
    else if constexpr (std::is_same<A0, lang::Float*>::value && (std::is_arithmetic<B0>::value))
        return a != nullptr && a->floatValue() == static_cast<float>(b);
    else if constexpr (std::is_same<B0, lang::Float*>::value && (std::is_arithmetic<A0>::value))
        return b != nullptr && b->floatValue() == static_cast<float>(a);
    else if constexpr (std::is_same<A0, lang::Double*>::value && (std::is_arithmetic<B0>::value))
        return a != nullptr && a->doubleValue() == static_cast<double>(b);
    else if constexpr (std::is_same<B0, lang::Double*>::value && (std::is_arithmetic<A0>::value))
        return b != nullptr && b->doubleValue() == static_cast<double>(a);
    else if constexpr (std::is_same<A0, lang::Long*>::value && std::is_integral<B0>::value)
        return a != nullptr && a->longValue() == static_cast<int64_t>(b);
    else if constexpr (std::is_same<B0, lang::Long*>::value && std::is_integral<A0>::value)
        return b != nullptr && b->longValue() == static_cast<int64_t>(a);
    else if constexpr (std::is_same<A0, lang::Boolean*>::value && (std::is_same<B0, bool>::value || std::is_integral<B0>::value))
        return a != nullptr && a->booleanValue() == static_cast<bool>(b);
    else if constexpr (std::is_same<B0, lang::Boolean*>::value && (std::is_same<A0, bool>::value || std::is_integral<A0>::value))
        return b != nullptr && b->booleanValue() == static_cast<bool>(a);
    else if constexpr (std::is_pointer<A0>::value && std::is_pointer<B0>::value)
    {
        if constexpr (std::is_same<A0, B0>::value)
            return a == b;
        else if constexpr (std::is_same<A0, std::nullptr_t>::value || std::is_same<B0, std::nullptr_t>::value)
            return a == b;
        else
            return static_cast<const void*>(dynamic_cast<const lang::Object*>(a))
                == static_cast<const void*>(dynamic_cast<const lang::Object*>(b));
    }
    else if constexpr (std::is_same<B0, std::nullptr_t>::value)
    {
        if constexpr (std::is_pointer<A0>::value)
            return a == nullptr;
        else if constexpr (std::is_same<A0, QString>::value)
            return a.isNull();
        else if constexpr (std::is_same<A0, QPoint>::value)
            return a.isNull();
        else if constexpr (is_java_array<A0>::value)
            return a.is_null;
        else
            return false;
    }
    else if constexpr (std::is_same<A0, std::nullptr_t>::value)
    {
        if constexpr (std::is_pointer<B0>::value)
            return b == nullptr;
        else if constexpr (std::is_same<B0, QString>::value)
            return b.isNull();
        else if constexpr (std::is_same<B0, QPoint>::value)
            return b.isNull();
        else if constexpr (is_java_array<B0>::value)
            return b.is_null;
        else
            return false;
    }
    else
        return a == b;
}

template<typename T>
inline auto fr_num(const T& v)
{
    if constexpr (std::is_same<typename std::decay<T>::type, lang::Integer*>::value)
        return v ? v->intValue() : 0;
    else if constexpr (std::is_same<typename std::decay<T>::type, lang::Long*>::value)
        return v ? v->longValue() : 0;
    else if constexpr (std::is_same<typename std::decay<T>::type, lang::Double*>::value)
        return v ? v->doubleValue() : 0.0;
    else if constexpr (std::is_same<typename std::decay<T>::type, QChar>::value)
        return static_cast<int32_t>(v.unicode());
    else if constexpr (std::is_same<typename std::decay<T>::type, lang::Float*>::value)
        return v ? v->floatValue() : 0.0f;
    else if constexpr (std::is_same<typename std::decay<T>::type, lang::Boolean*>::value)
        return v ? v->booleanValue() : false;
    else
        return v;
}

template<typename T>
inline auto fr_deref(T&& v)
{
    using D = typename std::decay<T>::type;
    if constexpr (std::is_pointer<D>::value)
    {
        using Pointee = typename std::remove_pointer<D>::type;
        return v ? *v : Pointee{};
    }
    else
        return std::forward<T>(v);
}

template<typename A, typename B>
inline int fr_cmp(const A& a, const B& b)
{
    auto x = fr_num(a);
    auto y = fr_num(b);
    return x < y ? -1 : (x > y ? 1 : 0);
}

template<typename L, typename R>
inline L& fr_assign(L& lhs, R rhs)
{
    using L0 = typename std::remove_reference<L>::type;
    using R0 = typename std::decay<R>::type;
    if constexpr (std::is_assignable<L&, R>::value)
        lhs = rhs;
    else if constexpr (std::is_same<L0, lang::Float*>::value)
        lhs = lang::Float::valueOf(static_cast<float>(fr_num(rhs)));
    else if constexpr (std::is_same<L0, lang::Double*>::value)
        lhs = lang::Double::valueOf(static_cast<double>(fr_num(rhs)));
    else if constexpr (std::is_same<L0, lang::Integer*>::value)
        lhs = lang::Integer::valueOf(static_cast<int32_t>(fr_num(rhs)));
    else if constexpr (std::is_same<L0, lang::Long*>::value)
        lhs = lang::Long::valueOf(static_cast<int64_t>(fr_num(rhs)));
    else if constexpr (std::is_same<L0, lang::Boolean*>::value)
        lhs = lang::Boolean::valueOf(static_cast<bool>(fr_num(rhs)));
    else if constexpr (std::is_pointer<L0>::value)
        lhs = narrow<L0>(rhs);
    else if constexpr (std::is_integral<L0>::value && std::is_same<R0, lang::Integer*>::value)
        lhs = rhs ? static_cast<L0>(rhs->intValue()) : L0();
    else if constexpr (std::is_integral<L0>::value && std::is_same<R0, lang::Long*>::value)
        lhs = rhs ? static_cast<L0>(rhs->longValue()) : L0();
    else if constexpr (std::is_floating_point<L0>::value && std::is_same<R0, lang::Double*>::value)
        lhs = rhs ? static_cast<L0>(rhs->doubleValue()) : L0();
    else if constexpr (std::is_integral<L0>::value && std::is_same<R0, QChar>::value)
        lhs = static_cast<L0>(rhs.unicode());
    else if constexpr (std::is_integral<L0>::value && std::is_same<R0, lang::Boolean*>::value)
        lhs = rhs ? static_cast<L0>(rhs->booleanValue()) : L0();
    else if constexpr (std::is_same<L0, bool>::value && std::is_same<R0, lang::Boolean*>::value)
        lhs = rhs ? rhs->booleanValue() : false;
    else if constexpr (std::is_floating_point<L0>::value && std::is_same<R0, lang::Integer*>::value)
        lhs = rhs ? static_cast<L0>(rhs->intValue()) : L0();
    else
        lhs = static_cast<L0>(rhs);
    return lhs;
}

template<typename T>
inline Array<T> array_cast(lang::Object* o)
{
    if (!o)
        return Array<T>();
    return Array<T>();
}

template<typename T, typename U>
inline Array<T> array_cast(const Array<U>& o)
{
    if (o.is_null)
        return Array<T>();
    Array<T> r(o.length);
    for (int32_t i = 0; i < o.length; ++i)
    {
        if constexpr (std::is_pointer<T>::value)
            r[i] = narrow<T>(o[i]);
        else
            r[i] = static_cast<T>(o[i]);
    }
    return r;
}

template<typename T>
inline Array<Array<T>> nested_array(int32_t n, int32_t m)
{
    Array<Array<T>> r(n);
    for (int32_t i = 0; i < n; ++i)
        r[i] = Array<T>(m);
    return r;
}

template<typename T>
void arraycopy(const Array<T>& src, int32_t srcPos, Array<T>& dest, int32_t destPos, int32_t n)
{
    for (int32_t i = 0; i < n; ++i)
        dest[destPos + i] = src[srcPos + i];
}

inline void arraycopy_bytes(const Array<int8_t>& src, int32_t srcPos, Array<int8_t>& dest, int32_t destPos, int32_t n)
{
    arraycopy(src, srcPos, dest, destPos, n);
}

} // namespace java

namespace java {
namespace lang {
inline int64_t System::currentTimeMillis()
{
    return static_cast<int64_t>(
        std::chrono::duration_cast<std::chrono::milliseconds>(
            std::chrono::system_clock::now().time_since_epoch())
            .count());
}
inline int64_t System::nanoTime()
{
    return static_cast<int64_t>(
        std::chrono::duration_cast<std::chrono::nanoseconds>(
            std::chrono::steady_clock::now().time_since_epoch())
            .count());
}
}
}

inline QString operator+(const QString& a, int32_t b) { return a + QString::number(b); }
inline QString operator+(const QString& a, int64_t b) { return a + QString::number(b); }
inline QString operator+(const QString& a, double b) { return a + QString::number(b, 'g', 17); }
inline QString operator+(int32_t a, const QString& b) { return QString::number(a) + b; }
inline QString operator+(const QString& a, bool b) { return a + (b ? QString("true") : QString("false")); }

namespace java {
namespace lang {
inline bool str_equals(const String& a, const String& b) { return a == b; }
inline int32_t str_compareTo(const String& a, const String& b) { return a.compare(b); }
inline int32_t str_compareToIgnoreCase(const String& a, const String& b)
{
    return a.compare(b, Qt::CaseInsensitive);
}
inline bool str_startsWith(const String& a, const String& b) { return a.startsWith(b); }
inline bool str_endsWith(const String& a, const String& b) { return a.endsWith(b); }
inline Array<String> str_split(const String& a, const String& regex, int32_t limit = 0)
{
    QStringList parts;
    if (regex == "\\.")
        parts = a.split('.');
    else if (regex.length() == 1)
        parts = a.split(regex[0]);
    else
        parts = a.split(QRegularExpression(regex));
    if (limit > 0 && static_cast<int32_t>(parts.size()) > limit)
    {
        QString sep = (regex == "\\.") ? QString(".") : regex;
        QString tail = parts.mid(limit - 1).join(sep);
        while (static_cast<int32_t>(parts.size()) >= limit)
            parts.removeLast();
        parts.append(tail);
    }
    Array<String> r(static_cast<int32_t>(parts.size()));
    for (int32_t i = 0; i < r.length; ++i)
        r[i] = parts[i];
    return r;
}

inline QString qstring_from(const QString& s) { return s; }
inline QString qstring_from(const char* s) { return QString::fromUtf8(s); }
template<typename T>
inline QString qstring_from(const Array<T>& a, int32_t off, int32_t len)
{
    QString s;
    s.resize(len > 0 ? len : 0);
    for (int32_t i = 0; i < len; ++i)
    {
        if constexpr (std::is_same<T, QChar>::value)
            s[i] = a[off + i];
        else
            s[i] = QChar(static_cast<ushort>(a[off + i]));
    }
    return s;
}
}
}

#endif
