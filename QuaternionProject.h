#pragma once

class quaternion;

class vec3 {
public:
    double x;
    double y;
    double z;

    vec3(double x = 0.0, double y = 0.0, double z = 0.0);
    quaternion toQuaternion();
    vec3 normalize();
    vec3 eulerRotate(double angle_x, double angle_y, double angle_z);


};

class quaternion {
public:
    double w;
    double a;
    double b;
    double c;

    quaternion(double w = 0.0, double a = 0.0, double b = 0.0, double c = 0.0);
    quaternion operator*(const quaternion& Q);
    quaternion conjugate() const;
    double length() const;
    quaternion normalize();
    quaternion rotate(vec3 axis, double angle) const;
    vec3 toVector();
};


class cube {
public:
    vec3 bottomLeftBack;
    double sideLength;
    vec3 corners[8];
    vec3 cornersToDraw[8];

    cube(vec3 bottomLeftFront, double sideLength = 2);

    void draw() const;
    vec3 getCenter() const;
    void rotate(vec3 axis, double angle);
    void eulerRotate(double angle_x, double angle_y, double angle_z);



    

};