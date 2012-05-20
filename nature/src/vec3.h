#ifndef INCLUDED_VEC3_H
#define INCLUDED_VEC3_H


class Vec3 {
public:
    float x;
    float y;
    float z;

    Vec3();
    Vec3(float x, float y, float z = 0);

    Vec3 operator+(const Vec3&) const;
    Vec3 operator-(const Vec3&) const;
    Vec3 operator*(float) const;
    friend Vec3 operator*(float, const Vec3&);
    Vec3 operator-() const;
    Vec3 operator^(const Vec3&) const;
    float operator*(const Vec3&) const;

    void operator+=(const Vec3&);
    void operator-=(const Vec3&);
    void operator*=(float);

    Vec3 normalized() const;
    bool normalize();

    float length() const;
    float lengthSquared() const;
};


#endif // INCLUDED_Vec3_H
