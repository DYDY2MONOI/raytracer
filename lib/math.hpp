/*
** EPITECH PROJECT, 2025
** raytracer
** File description:
** vector.cpp
*/

namespace Math {
    class Vector3D {
        private:
            float x = 0;
            float y = 0;
            float z = 0;
        public:
            Vector3D() = default;
            Vector3D(float x, float y, float z) : x(x), y(y), z(z) {}
            ~Vector3D() {}
            float length() const;
            Vector3D operator+(const Vector3D &other) const;
            Vector3D operator+=(const Vector3D &other) const;
            Vector3D operator-(const Vector3D &other) const;
            Vector3D operator-=(const Vector3D &other) const;
            Vector3D operator*(const Vector3D &other) const;
            Vector3D operator*=(const Vector3D &other) const;
            Vector3D operator/(const Vector3D &other) const;
            Vector3D operator/=(const Vector3D &other) const;
            Vector3D operator*(float scalar) const;
            Vector3D operator*=(float scalar) const;
            Vector3D operator/(float scalar) const;
            Vector3D operator/=(float scalar) const;
            float getX() const { return x; }
            float getY() const { return y; }
            float getZ() const { return z; }
    };
    class Point3D {
        private:
            float x = 0;
            float y = 0;
            float z = 0;
        public:
            Point3D() = default;
            Point3D(float x, float y, float z) : x(x), y(y), z(z) {}
            ~Point3D() {}
            Point3D operator+(const Vector3D &other) const;
            Point3D operator+=(const Vector3D &other) const;
            Point3D operator-(const Vector3D &other) const;
            Point3D operator-=(const Vector3D &other) const;
    };
}
