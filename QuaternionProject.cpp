// QuaternionProject.cpp : This file contains the 'main' function. Program execution begins and ends there.

#include "QuaternionProject.h"

#include <iostream>
#include <string>
#include <cmath>
#include <numbers>
#include <raylib.h>


// VEKTOR FUNKTION DEFINITIONER
//--------------------------------------

vec3::vec3(double x, double y, double z) {
	this->x = x;
	this->y = y;
	this->z = z;
}

quaternion vec3::toQuaternion() {

	quaternion q(0, this->x, this->y, this->z);
	return q;

}


vec3 vec3::normalize() {

	quaternion q = this->toQuaternion().normalize();
	return q.toVector();

}
//--------------------------------------



// KVATERNION FUNKTION DEFINITIONER
//--------------------------------------

quaternion::quaternion(double w, double a, double b, double c) {
	this->w = w;
	this->a = a;
	this->b = b;
	this->c = c;
}

quaternion quaternion::operator*(const quaternion& Q) {
	quaternion result;
	result.w = w * Q.w - (a * Q.a + b * Q.b + c * Q.c); //parentesen er prikproduktet af vektordelen
	result.a = w * Q.a + a * Q.w + (b * Q.c - c * Q.b); //parentesen er krydsproduktet af vektordelen
	result.b = w * Q.b + b * Q.w + -(a * Q.c - c * Q.a); //parentesen er krydsproduktet af vektordelen
	result.c = w * Q.c + c * Q.w + (a * Q.b - b * Q.a); //parentesen er krydsproduktet af vektordelen
	return result;
}


quaternion quaternion::conjugate() const {

	quaternion q_conj = *this;
	q_conj.a *= -1;
	q_conj.b *= -1;
	q_conj.c *= -1;

	return q_conj;
}

double quaternion::length() const {
	quaternion q = *this;
	double length = std::sqrt(q.w * q.w + q.a * q.a + q.b * q.b + q.c * q.c);
	return length;
}


//husk at tilføje 0 tjek
quaternion quaternion::normalize() {
	quaternion q_norm = *this;
	q_norm.w = q_norm.w / this->length();
	q_norm.a = q_norm.a / this->length();
	q_norm.b = q_norm.b / this->length();
	q_norm.c = q_norm.c / this->length();
	return q_norm;
}




quaternion quaternion::rotate(vec3 axis, double angle) const {

	axis = axis.normalize();
	quaternion q = *this;
	quaternion Q(std::cos(angle / 2), std::sin(angle / 2) * axis.x, std::sin(angle / 2) * axis.y, std::sin(angle / 2) * axis.z);
	quaternion Q_conj = Q.conjugate();

	quaternion q_rot = Q * q * Q_conj;


	return q_rot;
}


vec3 quaternion::toVector() {
	if (this->w != 0) {
		//Throw exception
	}

	vec3 vector(this->a, this->b, this->c);
	return vector;
}


//--------------------------------------

std::ostream& operator<<(std::ostream& out, quaternion q) {
	
	std::string sign_a;
	std::string sign_b;
	std::string sign_c;

	if (q.a >= 0) {

		sign_a = " + ";

	}
	else {

		sign_a = " - ";
		
	}
	if (q.b >= 0) {

		sign_b = " + ";

	}
	else {

		sign_b = " - ";
		
	}
	if (q.c >= 0) {

		sign_c = " + ";

	}
	else {

		sign_c = " - ";
		
	}


	out << q.w << sign_a << std::abs(q.a) << "i" << sign_b << std::abs(q.b) << "j" << sign_c << std::abs(q.c) << "k"; //kunne have brugt en ternær funktion men har aldrig brugt dem før så skrev bare hvad jeg følte var logisk

	return out;
}



void Draw() {

	//initialisering
	const int windowWidth = 800;
	const int windowHeight = 600;

	InitWindow(windowWidth, windowHeight, "Quaternion Project");
	SetTargetFPS(60);

	Camera3D camera{};
	camera.position = Vector3(0.0f, 10.0f, 10.0f);	//Kamera position
	camera.target = Vector3(0.0f, 0.0f, 0.0f);		//Hvilket punkt kigger kameraet på?
	camera.up = Vector3(0.0f, 1.0f, 0.0f);			//Hvilken retning er op for kameraet?
	camera.fovy = 45.0f;							// Kamera field of view
	camera.projection = CAMERA_PERSPECTIVE;			// Kamera type

	Vector3 cubePosition(0.0f, 0.0f, 0.0f);



	//Tegneloop
	while (!WindowShouldClose())
	{
		BeginDrawing();

		ClearBackground(RAYWHITE);

		//BeginMode3D(camera);
		//DrawCube(cubePosition, 2.0f, 2.0f, 2.0f, MAROON);
		//DrawCubeWires(cubePosition, 2.0f, 2.0f, 2.0f, RED);
		//EndMode3D();

		EndDrawing();
	}
	CloseWindow();
}


int main()
{
	


	quaternion q_1(0, 1, 0, 0);
	quaternion q_2(0, 0.5, 2, 3);
	quaternion q = q_1*q_2;

	vec3 axis(0, 0, 2);

	std::cout << q_1.rotate(axis, std::numbers::pi*1.5);
	



	

	Draw();
}

