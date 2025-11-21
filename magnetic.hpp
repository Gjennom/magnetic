#pragma once

#include <iostream>
#include <vector>
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <string>
#include "raylib.h"
#include "rlgl.h"
#include "raymath.h"

/*	Creates a 3d vector field B given a line of current
 *
 *	Current lines are given by a pair of vectors, the line being
 *	defined as the line which passes through both
 *
 * */

inline double mu_0 = 1.25664e-6;
inline double pi = 3.14159;
inline double elementary_charge = 1.60217663e-19;
inline double electron_mass = 9.109384e-31;
inline int screen_height = 1000;
inline int screen_width = 1800;
inline float pixel_size = 0.005; // side length and height of a pixel, 2d proj
inline float vector_region = 10.0; // side length of cube of vectors
inline int vsc = 10; // num of vectors in a side length of cube
inline int FPS = 600;
inline float time_step = 0.01;
inline double longest_mag = 1e-100;
inline int global_clock = 0;
inline bool debug = false;

struct V3{
	double x;
	double y;
	double z;
};

struct Charge{
	V3 pos;
	V3 vel;
	double mass;
	double q;
};

struct Line{
	V3 pos_1;
	V3 pos_2;
	V3 dir;
	double current;
};

struct Vector{
	V3 position;
	V3 value;
	V3 unit_normal;
	Vector3 axis;
	float angle;
	double magnitude;
};

double dot(V3 a, V3 b);

V3 cross(V3 a, V3 b);

V3 scale(V3 a, double b);

V3 add(V3 a, V3 b);

V3 sub(V3 a, V3 b);

double mag(V3 a);

V3 norm(V3 a);

bool is_eq(V3 a, V3 b);

Vector3 to_Vector3(V3 a);

V3 nearest_point(Line line, V3 point);

V3 unit_along(Line line);

V3 magnetic_vector(V3 point, std::vector<Line> lines);

std::pair<float, Vector3> get_orientation(V3 unit_normal);

V3 get_position_from_voxel(V3 voxel);

Color mag_equation(double average, double mag);

double average_mag(const std::vector<Vector> & vectors);

void fill_vectors(std::vector<Vector> & vectors, std::vector<Line> lines);

double update_vectors(std::vector<Vector> & vectors, std::vector<Line> lines);

void update_charges(std::vector<Charge> & charges, std::vector<Line> lines, double time_step);

void update_lines(std::vector<Line> & lines);
