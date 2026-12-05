// QuaternionProject.cpp : This file contains the 'main' function. Program execution begins and ends there.

#include <iostream>
#include <raylib.h>


class quaternion {

	public:
		double w;
		double a;
		double b;
		double c;

		quaternion(double w = 0.0, double a = 0.0, double b = 0.0, double c = 0.0) {
			this->w = w;
			this->a = a;
			this->b = b;
			this->c = c;
		}


		quaternion operator*(const quaternion& q) {
			quaternion result;
			result.w = w * q.w - (a * q.a + b * q.b + c * q.c); //parentesen er prikproduktet af vektordelen
			result.a = w * q.a + a * q.w + (b * q.c - c * q.b); //parentesen er krydsproduktet af vektordelen
			result.b = w * q.b + b * q.w + -(a * q.c - c * q.a); //parentesen er krydsproduktet af vektordelen
			result.c = w * q.c + c * q.w + (a * q.b - b * q.a); //parentesen er krydsproduktet af vektordelen
			return result;
		}

};

std::ostream& operator<<(std::ostream& out, quaternion q) {
	
	std::string sign_a;
	std::string sign_b;
	std::string sign_c;

	if (q.a >= 0) {

		sign_a = " + ";

	}
	else {

		sign_a = " - ";
		q.a *= -1;
	}
	if (q.b >= 0) {

		sign_b = " + ";

	}
	else {

		sign_b = " - ";
		q.b *= -1;
	}
	if (q.c >= 0) {

		sign_c = " + ";

	}
	else {

		sign_c = " - ";
		q.c *= -1;
	}


	out << q.w << sign_a << q.a << "i" << sign_b << q.b << "j" << sign_c << q.c << "k"; //kunne have brugt en ternær funktion men har aldrig brugt dem før så skrev bare hvad jeg følte var logisk

	return out;
}



void DrawLoop() {
	

	InitWindow(800, 600, "Quaternion Project");
	SetTargetFPS(60);

	while (!WindowShouldClose())
	{
		BeginDrawing();
		ClearBackground(RAYWHITE);
		EndDrawing();
	}
	CloseWindow();
}


int main()
{
	quaternion q_1(0, 0, 0, -1);
	quaternion q_2(0, 1, 0, 0);
	quaternion q = q_1*q_2;

	std::cout << q;
	
	

	//DrawLoop();
}

