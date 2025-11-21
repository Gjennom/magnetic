#include "magnetic.hpp"

int main(int argc, char*argv){
	InitWindow(screen_width, screen_height, "Fields and such");
	
	Image cone_c = LoadImage("resources/cone_color.png");
	Texture2D cone_color = LoadTextureFromImage(cone_c);
	UnloadImage(cone_c);

	Mesh cone_mesh = GenMeshCone(
		vector_region / (20 * vsc),
		vector_region / (2 * vsc),
		10
	);
	
	Model cone_model = LoadModelFromMesh(cone_mesh);
	cone_model.materials[0].maps[MATERIAL_MAP_DIFFUSE].texture = cone_color;
	DisableCursor();
	SetTargetFPS(FPS);

	Camera3D camera = {0};
	camera.position = (Vector3){10.0f,10.0f,10.0f};
	camera.target = (Vector3){0.0f,0.0f,0.0f};
	camera.up = (Vector3){0.0f,1.0f,0.0f};
	camera.fovy = 45.0f;
	camera.projection = CAMERA_PERSPECTIVE;

	std::vector<Vector> vectors;

	std::vector<Line> lines = {
		(Line){
			(V3){10.0,0.0,0.0},
			(V3){-10.0,0.0,0.0},
			(V3){0.0,0.0,0.0},
			1
		}
	};
	for(Line & line : lines){
		line.dir = unit_along(line);
	}

	std::vector<Charge> charges;

	fill_vectors(vectors, lines);
	Vector3 pos, val, dir, axis, unit_normal;
	float angle, len, avg;

	size_t counter = 0;

	while(!WindowShouldClose()){
		counter++;
		global_clock++;

		UpdateCamera(&camera, CAMERA_FREE);
		avg = update_vectors(vectors, lines);
		update_charges(charges,lines,1/(double)FPS);
		update_lines(lines);
		BeginDrawing();
		ClearBackground(BLACK);
		BeginMode3D(camera);

		DrawGrid(10,vector_region / 10);
		for(const Vector & vec : vectors){
			pos = to_Vector3(vec.position);
			val = to_Vector3(vec.value);
			DrawModelEx(cone_model, pos, vec.axis, vec.angle,
				(Vector3){1.0,1.0,1.0},
				mag_equation(vec.magnitude,avg)
			);
		}
		for(const Line & line : lines){
			DrawLine3D(
				to_Vector3(line.pos_1),
				to_Vector3(line.pos_2),
				RED		
			);
		}
		for(const Charge & charge : charges){
			DrawSphere(
				to_Vector3(charge.pos),
				vector_region / (20 * vsc),
				(charge.q > 0)? RED : BLUE		
			);
		}

		EndMode3D();
		DrawText((std::to_string(GetFPS())).c_str(),10,10,20,GREEN);
		EndDrawing();
	}
	UnloadMesh(cone_mesh);
	UnloadModel(cone_model);
	return 0;
}
