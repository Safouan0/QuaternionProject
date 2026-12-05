// QuaternionProject.cpp : This file contains the 'main' function. Program execution begins and ends there.

#include <iostream>
#include <string>
#include <cmath>
#include <raylib.h>


class vec3 {
public:
	double x;
	double y;
	double z;

};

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


		quaternion conjugate() const {

			quaternion q_conj = *this;
			q_conj.a *= -1;
			q_conj.b *= -1;
			q_conj.c *= -1;

			return q_conj;
		}

		double length() const {
			quaternion q = *this;
			double length = std::sqrt(q.w*q.w+ q.a * q.a + q.b * q.b + q.c * q.c);
			return length;
		}

		//husk at tilføje 0 tjek
		quaternion normalize() { 
			quaternion q_norm = *this;
			q_norm.w = q_norm.w / this->length();
			q_norm.a = q_norm.a / this->length();
			q_norm.b = q_norm.b / this->length();
			q_norm.c = q_norm.c / this->length(); 
			return q_norm;
		}

};

std::ostream& operator<<(std::ostream& out, quaternion q) {
	
	std::string sign_a;
	std::string sign_b;
	std::string sign_c;

	if (q.a > 0) {

		sign_a = " + ";

	}
	else {

		sign_a = " - ";
		
	}
	if (q.b > 0) {

		sign_b = " + ";

	}
	else {

		sign_b = " - ";
		
	}
	if (q.c > 0) {

		sign_c = " + ";

	}
	else {

		sign_c = " - ";
		
	}


	out << q.w << sign_a << std::abs(q.a) << "i" << sign_b << std::abs(q.b) << "j" << sign_c << std::abs(q.c) << "k"; //kunne have brugt en ternær funktion men har aldrig brugt dem før så skrev bare hvad jeg følte var logisk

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
	quaternion q_2(0, 0.5, 2, 3);
	quaternion q = q_1*q_2;

	std::cout << q_2.normalize().length();
	
	

	//DrawLoop();
}

