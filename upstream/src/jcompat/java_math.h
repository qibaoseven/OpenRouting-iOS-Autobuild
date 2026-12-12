/*
 * Copyright (C) 2014 Alfons Wirtz — C++/Qt port of FreeRouting (GPLv3)
 * java.math.BigInteger subset matching Java semantics for geometry.
 */
#ifndef FR_JAVA_MATH_H
#define FR_JAVA_MATH_H

#include "java_lang.h"
#include <vector>

namespace java {
namespace math {

class BigInteger {
public:
    static const BigInteger ZERO;
    static const BigInteger ONE;
    static const BigInteger TEN;

    BigInteger() : sign(0) {}
    explicit BigInteger(int32_t v) { *this = valueOf(static_cast<int64_t>(v)); }
    explicit BigInteger(int64_t v) { *this = valueOf(v); }

    static BigInteger valueOf(int64_t v)
    {
        BigInteger r;
        if (v == 0)
            return r;
        r.sign = v < 0 ? -1 : 1;
        uint64_t u = v < 0 ? static_cast<uint64_t>(-v) : static_cast<uint64_t>(v);
        while (u)
        {
            r.mag.push_back(static_cast<uint32_t>(u));
            u >>= 32;
        }
        return r;
    }

    int32_t signum() const { return sign; }
    BigInteger negate() const
    {
        BigInteger r = *this;
        r.sign = -r.sign;
        return r;
    }
    BigInteger abs() const
    {
        BigInteger r = *this;
        if (r.sign < 0)
            r.sign = 1;
        return r;
    }
    BigInteger add(const BigInteger& o) const;
    BigInteger subtract(const BigInteger& o) const { return add(o.negate()); }
    BigInteger multiply(const BigInteger& o) const;
    BigInteger divide(const BigInteger& o) const;
    BigInteger remainder(const BigInteger& o) const;
    BigInteger mod(const BigInteger& m) const
    {
        BigInteger r = remainder(m);
        if (r.sign < 0)
            r = r.add(m.abs());
        return r;
    }
    BigInteger gcd(const BigInteger& o) const;
    BigInteger shiftLeft(int32_t n) const;
    BigInteger shiftRight(int32_t n) const;
    int32_t compareTo(const BigInteger& o) const;
    bool equals(const BigInteger& o) const { return compareTo(o) == 0; }
    bool operator==(const BigInteger& o) const { return equals(o); }
    bool operator!=(const BigInteger& o) const { return !equals(o); }
    int32_t intValue() const;
    int64_t longValue() const;
    double doubleValue() const;
    java::lang::String toString() const;

private:
    int32_t sign = 0;
    std::vector<uint32_t> mag; // little-endian, no leading zeros
    void normalize();
    static int cmpMag(const std::vector<uint32_t>& a, const std::vector<uint32_t>& b);
    static std::vector<uint32_t> addMag(const std::vector<uint32_t>& a, const std::vector<uint32_t>& b);
    static std::vector<uint32_t> subMag(const std::vector<uint32_t>& a, const std::vector<uint32_t>& b);
    static void divMod(const BigInteger& num, const BigInteger& den, BigInteger* quot, BigInteger* rem);
};

} // namespace math
} // namespace java

#endif
