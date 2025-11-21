#include "magnetic.hpp"

double dot(V3 a, V3 b){
	if (debug) std::cout << "dot\n";
	return a.x * b.x + a.y * b.y + a.z * b.z;
}

V3 cross(V3 a, V3 b){
	if (debug) std::cout << "cross\n";
	return (V3){
		a.y * b.z - a.z * b.y,
		a.z * b.x - a.x * b.z,
		a.x * b.y - a.y * b.x
	};
}

V3 scale(V3 a, double b){
	if (debug) std::cout << "scale\n";	
	return (V3){
		a.x * b,
		a.y * b,
		a.z * b
	};
}

V3 add(V3 a, V3 b){
	if (debug) std::cout << "add\n";
	return (V3){
		a.x + b.x,
		a.y + b.y,
		a.z + b.z
	};
}

V3 sub(V3 a, V3 b){
	if (debug) std::cout << "sub\n";
	// sub(a,b) returns a - b, or the vector pointing from b to a
	return (V3){
		a.x - b.x,
		a.y - b.y,
		a.z - b.z
	};
}

double mag(V3 a){
	if (debug) std::cout << "mag\n";	
	return std::sqrt(
		a.x * a.x +
		a.y * a.y +
		a.z * a.z
	);
}

V3 norm(V3 a){
	if (debug) std::cout << "norm\n";
	double m = mag(a);
	return (V3){
		a.x / m,
		a.y / m,
		a.z / m
	};
}

bool is_eq(V3 a, V3 b){
	if (debug) std::cout << "is_eq\n";
	return (
		(a.x == b.x) &&
		(a.y == b.y) &&
		(a.z == b.z)		
	);
}

Vector3 to_Vector3(V3 a){
	if (debug) std::cout << "to_Vector3\n";
	return (Vector3){
		(float)a.x,
		(float)a.y,
		(float)a.z
	};
}

V3 nearest_point(Line line, V3 point){
	if (debug) std::cout << "nearest_point\n";
	if (mag(line.pos_1) == mag(line.pos_2)) return (V3){0,0,0};
	V3 AB = sub(line.pos_2, line.pos_1);
	V3 AC = sub(point, line.pos_1);
	double val = dot(AC, AB) / dot(AB, AB);
	return add(line.pos_1, scale(AB, val));
}

V3 unit_along(Line line){
	if (debug) std::cout << "unit_along\n";
	// points from pos_1 to pos_2
	V3 from_origin = sub(line.pos_1,line.pos_2);
	return norm(from_origin);
}

V3 magnetic_vector(V3 point, std::vector<Line> lines){
	if (debug) std::cout << "magnetic_vector\n";	
	V3 near, result, unit = (V3){0,0,0};
	double length, distance;
	for(Line line : lines){
		// point on line nearest to point
		near = nearest_point(line, point);
		std::cout << near.x << ' ' << near.y << ' ' << near.z << '\n';
		// distance from nearest point on line to point
		distance = mag(sub(point,near));
		// magnitude of vector B, = mu_0 * I / (2 * pi * radius)
		length = (mu_0 * line.current) / (2 * pi * distance);
		// unit vector, = I hat X R hat / mag(I hat X R hat)
		unit = cross(line.dir,norm(sub(point,near)));
		unit = scale(unit,mag(unit)); // normalising
		unit = scale(unit, length);
		result = add(result,unit);
	}
	return result;
}

std::pair<float, Vector3> get_orientation(V3 unit_normal){
	if (debug) std::cout << "get_orientation\n";
	Vector3 unit = to_Vector3(unit_normal);
	Vector3 def = {0,1.0,0};
	std::pair<float, Vector3> result;
	result.second = Vector3CrossProduct(unit, def);
	result.first = (180 / pi) * (acosf(Vector3DotProduct(unit, def)));
	result.second.y = result.second.y;
	return result;
}

V3 get_position_from_voxel(V3 voxel){
	if (debug) std::cout << "get_position_from_voxel\n";
	V3 result;
	double gap = vector_region / vsc;
	result.x = voxel.x * gap - vector_region / 2 - gap / 4;
	result.y = voxel.y * gap - vector_region / 2 - gap / 4;
	result.z = voxel.z * gap - vector_region / 2 - gap / 4;
	return result;
}

Color mag_equation(double average, double mag){
	if (debug) std::cout << "mag_equation\n";
	if (average == 0) return BLUE;
	return (Color){
		(unsigned char)(std::min(255.0,25 * mag)),
		(unsigned char)(std::min(255.0,25 - 25 * mag / average)),
		(unsigned char)0,
		(unsigned char)255
	};
}

void fill_vectors(std::vector<Vector> & vectors, std::vector<Line> lines){
	if (debug) std::cout << "fill_vectors\n";
	V3 pos, val, unit;
	std::pair<float, Vector3> orientation;
	double magnitude;
	for(double i = 0; i < vsc; i++){
	for(double j = 0; j < vsc; j++){
	for(double k = 0; k < vsc; k++){
		pos = get_position_from_voxel(V3{i,j,k});
		val = magnetic_vector(pos, lines);
		unit = norm(val);
		orientation = get_orientation(unit);
		vectors.push_back((Vector){
			pos,
			val,
			unit,
			orientation.second,
			orientation.first,
			mag(val)		
		});
	}}}
}

double update_vectors(std::vector<Vector> & vectors, std::vector<Line> lines){
	if (debug) std::cout << "update_vectors\n";
	V3 pos, val, unit;
	std::pair<float, Vector3> orientation;
	double magnitude;
	int count = 1;
	double total_mag = 0;
	for(double i = 0; i < vsc; i++){
	for(double j = 0; j < vsc; j++){
	for(double k = 0; k < vsc; k++){
		count++;
		pos = get_position_from_voxel(V3{i,j,k});
		val = magnetic_vector(pos, lines);
		total_mag += mag(val);
		unit = norm(val);
		orientation = get_orientation(unit);
		vectors[count] = (Vector){
			pos,
			val,
			unit,
			orientation.second,
			orientation.first,
			mag(val)		
		};
	}}}
	std::cout << total_mag << ' ';
	return total_mag / (double)count;
}

void update_charges(std::vector<Charge> & charges, std::vector<Line> lines, double time_step){
	
}

void update_lines(std::vector<Line> & lines){
	lines[0].pos_1.x = 100.0 * std::cos((float)global_clock / 100.0);
	lines[0].pos_1.y = 100.0 * std::sin((float)global_clock / 100.0);
	lines[0].dir = unit_along(lines[0]);
}
