#pragma once

#define EPS 1e-7

#include <math.h>

class Vec3D {
public:
    double x, y, z;

    constexpr Vec3D(double xi = 0.0, double yi = 0.0, double zi = 0.0) : x{xi}, y{yi}, z{zi} {}

    static const Vec3D X_UNIT;
    static const Vec3D Y_UNIT;
    static const Vec3D Z_UNIT;
    static const Vec3D ZERO;

    inline Vec3D &operator+=(const Vec3D &v) {
        this->x += v.x;
        this->y += v.y;
        this->z += v.z;

        return *this;
    }

    inline Vec3D &operator-=(const Vec3D &v) {
        this->x -= v.x;
        this->y -= v.y;
        this->z -= v.z;

        return *this;
    }

    inline Vec3D &operator*=(double scalar) {
        this->x *= scalar;
        this->y *= scalar;
        this->z *= scalar;

        return *this;
    }

    inline Vec3D &operator/=(double scalar) {
        this->x /= scalar;
        this->y /= scalar;
        this->z /= scalar;

        return *this;
    }

    inline double sq_length() const {
        return this->x * this->x + this->y * this->y + this->z * this->z;
    }

    inline double length() const {
        return sqrt(this->sq_length());
    }

    inline Vec3D &norm() {
        *this /= this->length();
        return *this;
    }

    inline Vec3D &clamp(double value) {
        double sq_length = this->sq_length();
        if (sq_length > value * value) {
//            *this /= sqrt(sq_length);
            *this *= value/sqrt(sq_length);
        }

        return *this;
    }

    inline Vec3D &clamp(double value, double sq_value) {
        double sq_length = this->sq_length();
        if (sq_length > sq_value) {
//            *this /= sqrt(sq_length);
//            *this *= value;
            *this *= value/sqrt(sq_length);
        }

        return *this;
    }

    inline Vec3D &abs(){
        this->x=fabs(this->x);
        this->y=fabs(this->y);
        this->z=fabs(this->z);

        return *this;
    }
};

inline Vec3D operator+(Vec3D a, const Vec3D &b) {
    return a += b;
}

inline Vec3D operator-(Vec3D a, const Vec3D &b) {
    return a -= b;
}

inline double operator*(const Vec3D &a, const Vec3D &b) {
    return a.x * b.x +
           a.y * b.y +
           a.z * b.z;
}

inline Vec3D operator*(Vec3D a, double scalar) {
    return a *= scalar;
}

inline Vec3D operator*(double scalar, Vec3D a) {
    return a *= scalar;
}

inline Vec3D operator/(Vec3D a, double scalar) {
    return a /= scalar;
}

inline Vec3D operator/(double scalar, Vec3D a) {
    return a /= scalar;
}

inline bool operator==(const Vec3D &a, const Vec3D &b) {
    return a.x == b.x && a.y == b.y && a.z == b.z;
}

inline bool operator!=(const Vec3D &a, const Vec3D &b) {
    return a.x != b.x || a.y != b.y || a.z != b.z;
}

inline bool equal(const Vec3D &a, const Vec3D &b, double eps = EPS) {
    Vec3D t = a - b;
    return abs(t.x) < eps && abs(t.y) < eps && abs(t.z) < eps;
}

inline Vec3D unit(Vec3D a) {
    return a.norm();
}

inline double cos_between(const Vec3D &a, const Vec3D &b) {
    return a * b / (a.length() * b.length());
}

inline Vec3D clamp(Vec3D v, double value) {
    return v.clamp(value);
}
