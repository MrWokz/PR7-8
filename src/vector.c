#include "vector.h"
#include <math.h>
#include <stdio.h>

Vec3 vec3_create(double x, double y, double z) {
    return (Vec3){x, y, z};
}

Vec3 vec3_add(Vec3 a, Vec3 b) {
    return (Vec3){a.x + b.x, a.y + b.y, a.z + b.z};
}

Vec3 vec3_sub(Vec3 a, Vec3 b) {
    return (Vec3){a.x - b.x, a.y - b.y, a.z - b.z};
}

Vec3 vec3_scale(Vec3 v, double s) {
    return (Vec3){v.x * s, v.y * s, v.z * s};
}

double vec3_dot(Vec3 a, Vec3 b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

Vec3 vec3_cross(Vec3 a, Vec3 b) {
    return (Vec3){
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    };
}

double vec3_length(Vec3 v) {
    return sqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

Vec3 vec3_normalize(Vec3 v) {
    double len = vec3_length(v);
    if (len == 0.0) return (Vec3){0.0, 0.0, 0.0};
    return (Vec3){v.x / len, v.y / len, v.z / len};
}

double vec3_angle(Vec3 a, Vec3 b) {
    double len_a = vec3_length(a);
    double len_b = vec3_length(b);
    if (len_a == 0.0 || len_b == 0.0) return 0.0;
    
    double dot = vec3_dot(a, b);
    double cos_theta = dot / (len_a * len_b);
    
    if (cos_theta > 1.0) cos_theta = 1.0;
    if (cos_theta < -1.0) cos_theta = -1.0;
    
    return acos(cos_theta);
}

void vec3_print(Vec3 v) {
    printf("Vec3(%.4f, %.4f, %.4f)\n", v.x, v.y, v.z);
}