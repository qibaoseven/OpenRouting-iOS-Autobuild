/*
 * Copyright (C) 2014 Alfons Wirtz — C++/Qt port of FreeRouting (GPLv3)
 */
#include "java_math.h"
#include <sstream>

namespace java {
namespace math {

const BigInteger BigInteger::ZERO = BigInteger();
const BigInteger BigInteger::ONE = BigInteger::valueOf(1);
const BigInteger BigInteger::TEN = BigInteger::valueOf(10);

void BigInteger::normalize()
{
    while (!mag.empty() && mag.back() == 0)
        mag.pop_back();
    if (mag.empty())
        sign = 0;
}

int BigInteger::cmpMag(const std::vector<uint32_t>& a, const std::vector<uint32_t>& b)
{
    if (a.size() != b.size())
        return a.size() > b.size() ? 1 : -1;
    for (int i = static_cast<int>(a.size()) - 1; i >= 0; --i)
    {
        if (a[i] != b[i])
            return a[i] > b[i] ? 1 : -1;
    }
    return 0;
}

std::vector<uint32_t> BigInteger::addMag(const std::vector<uint32_t>& a, const std::vector<uint32_t>& b)
{
    std::vector<uint32_t> r;
    const size_t n = std::max(a.size(), b.size());
    r.resize(n);
    uint64_t carry = 0;
    for (size_t i = 0; i < n; ++i)
    {
        uint64_t av = i < a.size() ? a[i] : 0;
        uint64_t bv = i < b.size() ? b[i] : 0;
        uint64_t s = av + bv + carry;
        r[i] = static_cast<uint32_t>(s);
        carry = s >> 32;
    }
    if (carry)
        r.push_back(static_cast<uint32_t>(carry));
    return r;
}

std::vector<uint32_t> BigInteger::subMag(const std::vector<uint32_t>& a, const std::vector<uint32_t>& b)
{
    std::vector<uint32_t> r(a.size(), 0);
    uint64_t borrow = 0;
    for (size_t i = 0; i < a.size(); ++i)
    {
        uint64_t av = a[i];
        uint64_t bv = (i < b.size() ? b[i] : 0) + borrow;
        if (av < bv)
        {
            r[i] = static_cast<uint32_t>(av + (1ULL << 32) - bv);
            borrow = 1;
        }
        else
        {
            r[i] = static_cast<uint32_t>(av - bv);
            borrow = 0;
        }
    }
    while (!r.empty() && r.back() == 0)
        r.pop_back();
    return r;
}

int32_t BigInteger::compareTo(const BigInteger& o) const
{
    if (sign != o.sign)
        return sign < o.sign ? -1 : 1;
    if (sign == 0)
        return 0;
    int c = cmpMag(mag, o.mag);
    return sign > 0 ? c : -c;
}

BigInteger BigInteger::add(const BigInteger& o) const
{
    if (sign == 0)
        return o;
    if (o.sign == 0)
        return *this;
    BigInteger r;
    if (sign == o.sign)
    {
        r.mag = addMag(mag, o.mag);
        r.sign = sign;
        return r;
    }
    int c = cmpMag(mag, o.mag);
    if (c == 0)
        return BigInteger();
    if (c > 0)
    {
        r.mag = subMag(mag, o.mag);
        r.sign = sign;
    }
    else
    {
        r.mag = subMag(o.mag, mag);
        r.sign = o.sign;
    }
    r.normalize();
    return r;
}

BigInteger BigInteger::multiply(const BigInteger& o) const
{
    if (sign == 0 || o.sign == 0)
        return BigInteger();
    BigInteger r;
    r.sign = sign * o.sign;
    r.mag.assign(mag.size() + o.mag.size(), 0);
    for (size_t i = 0; i < mag.size(); ++i)
    {
        uint64_t carry = 0;
        for (size_t j = 0; j < o.mag.size() || carry; ++j)
        {
            uint64_t cur = r.mag[i + j] + carry + static_cast<uint64_t>(mag[i]) * (j < o.mag.size() ? o.mag[j] : 0);
            r.mag[i + j] = static_cast<uint32_t>(cur);
            carry = cur >> 32;
        }
    }
    r.normalize();
    return r;
}

void BigInteger::divMod(const BigInteger& num, const BigInteger& den, BigInteger* quot, BigInteger* rem)
{
    if (den.sign == 0)
        throw lang::ArithmeticException("divide by zero");
    BigInteger n = num.abs();
    BigInteger d = den.abs();
    if (cmpMag(n.mag, d.mag) < 0)
    {
        if (quot)
            *quot = BigInteger();
        if (rem)
        {
            *rem = num;
        }
        return;
    }
    // bit-by-bit long division
    BigInteger q;
    q.sign = 1;
    BigInteger r;
    for (int bit = static_cast<int>(n.mag.size() * 32) - 1; bit >= 0; --bit)
    {
        r = r.shiftLeft(1);
        int limb = bit / 32;
        int b = bit % 32;
        if (limb < static_cast<int>(n.mag.size()) && ((n.mag[limb] >> b) & 1u))
        {
            if (r.mag.empty())
                r.mag.push_back(0);
            r.mag[0] |= 1u;
            r.sign = 1;
        }
        if (r.compareTo(d) >= 0)
        {
            r = r.subtract(d);
            if (static_cast<int>(q.mag.size()) <= limb)
                q.mag.resize(limb + 1, 0);
            q.mag[limb] |= (1u << b);
        }
    }
    q.normalize();
    r.normalize();
    if (quot)
    {
        q.sign = (q.sign == 0) ? 0 : num.sign * den.sign;
        q.normalize();
        *quot = q;
    }
    if (rem)
    {
        r.sign = (r.sign == 0) ? 0 : num.sign;
        r.normalize();
        *rem = r;
    }
}

BigInteger BigInteger::divide(const BigInteger& o) const
{
    BigInteger q;
    divMod(*this, o, &q, nullptr);
    return q;
}

BigInteger BigInteger::remainder(const BigInteger& o) const
{
    BigInteger r;
    divMod(*this, o, nullptr, &r);
    return r;
}

BigInteger BigInteger::gcd(const BigInteger& o) const
{
    BigInteger a = abs();
    BigInteger b = o.abs();
    while (b.sign != 0)
    {
        BigInteger t = b;
        b = a.remainder(b);
        a = t;
    }
    return a;
}

BigInteger BigInteger::shiftLeft(int32_t n) const
{
    if (sign == 0 || n == 0)
        return *this;
    if (n < 0)
        return shiftRight(-n);
    BigInteger r = *this;
    int limbs = n / 32;
    int bits = n % 32;
    r.mag.insert(r.mag.begin(), limbs, 0);
    if (bits)
    {
        uint32_t carry = 0;
        for (size_t i = 0; i < r.mag.size(); ++i)
        {
            uint64_t cur = (static_cast<uint64_t>(r.mag[i]) << bits) | carry;
            r.mag[i] = static_cast<uint32_t>(cur);
            carry = static_cast<uint32_t>(cur >> 32);
        }
        if (carry)
            r.mag.push_back(carry);
    }
    return r;
}

BigInteger BigInteger::shiftRight(int32_t n) const
{
    if (sign == 0 || n == 0)
        return *this;
    if (n < 0)
        return shiftLeft(-n);
    BigInteger r = *this;
    int limbs = n / 32;
    int bits = n % 32;
    if (limbs >= static_cast<int>(r.mag.size()))
        return BigInteger();
    r.mag.erase(r.mag.begin(), r.mag.begin() + limbs);
    if (bits && !r.mag.empty())
    {
        uint32_t carry = 0;
        for (int i = static_cast<int>(r.mag.size()) - 1; i >= 0; --i)
        {
            uint32_t next = r.mag[i] << (32 - bits);
            r.mag[i] = (r.mag[i] >> bits) | carry;
            carry = next;
        }
    }
    r.normalize();
    if (sign < 0 && !equals(r))
    {
        // Java arithmetic shift for negatives rounds toward -inf
        r = r.subtract(ONE);
        r.sign = -1;
    }
    return r;
}

int32_t BigInteger::intValue() const
{
    uint32_t v = mag.empty() ? 0 : mag[0];
    int32_t s = static_cast<int32_t>(v);
    return sign < 0 ? -s : s;
}

int64_t BigInteger::longValue() const
{
    uint64_t v = mag.empty() ? 0 : mag[0];
    if (mag.size() > 1)
        v |= static_cast<uint64_t>(mag[1]) << 32;
    int64_t s = static_cast<int64_t>(v);
    return sign < 0 ? -s : s;
}

double BigInteger::doubleValue() const
{
    if (sign == 0)
        return 0;
    double r = 0;
    double base = 1;
    for (uint32_t m : mag)
    {
        r += static_cast<double>(m) * base;
        base *= 4294967296.0;
    }
    return sign < 0 ? -r : r;
}

java::lang::String BigInteger::toString() const
{
    if (sign == 0)
        return QString("0");
    BigInteger n = abs();
    QString s;
    BigInteger ten = TEN;
    while (n.sign != 0)
    {
        BigInteger rem;
        BigInteger q;
        divMod(n, ten, &q, &rem);
        s.prepend(QChar('0' + rem.intValue()));
        n = q;
    }
    if (sign < 0)
        s.prepend('-');
    return s;
}

} // namespace math
} // namespace java
