// QuaternionProject.cpp : This file contains the 'main' function. Program execution begins and ends there.

#include "QuaternionProject.h"

#include <iostream>
#include <string>
#include <cmath>
#include <numbers>
#include <raylib.h>
#include <raymath.h>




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

vec3 vec3::eulerRotate(double angle_x, double angle_y, double angle_z) {

	Vector3 v(this->x, this->y, this->z);
	Vector3 angles(angle_x, angle_y, angle_z);
	
	vec3 v_rot(Vector3Transform(v, MatrixRotateZYX(angles)).x, Vector3Transform(v, MatrixRotateZYX(angles)).y, Vector3Transform(v, MatrixRotateZYX(angles)).z); //kunne bedre lide at lave en vec3 der hed v_rot med det samme end at lave en Vector3 og så returnerer en vec3 uden navn der havde x, y og z komponenterne af den Vector3.

	return v_rot;
	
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
	result.w = this->w * Q.w - (this->a * Q.a + this->b * Q.b + this->c * Q.c); //parentesen er prikproduktet af vektordelen
	result.a = this->w * Q.a + this->a * Q.w + (this->b * Q.c - this->c * Q.b); //parentesen er krydsproduktet af vektordelen
	result.b = this->w * Q.b + this->b * Q.w + -(this->a * Q.c - this->c * Q.a); //parentesen er krydsproduktet af vektordelen
	result.c = this->w * Q.c + this->c * Q.w + (this->a * Q.b - this->b * Q.a); //parentesen er krydsproduktet af vektordelen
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


// FIRKANT FUNKTION DEFINITIONER
//--------------------------------------
cube::cube(vec3 bottomLeftBack, double sideLength) {
    this->bottomLeftBack = bottomLeftBack;
    this->sideLength = sideLength;

    const double left = bottomLeftBack.x;
    const double right = left + sideLength;

    const double bottom = bottomLeftBack.y;
    const double top = bottom + sideLength;

    const double back = bottomLeftBack.z;
    const double front = back + sideLength;

	// Bagsiden
	corners[0] = bottomLeftBack;
	corners[1] = vec3(right, bottom, back);
	corners[2] = vec3(right, top, back);
	corners[3] = vec3(left, top, back);

	// Forsiden
	corners[4] = vec3(left, bottom, front);
	corners[5] = vec3(right, bottom, front);
	corners[6] = vec3(right, top, front);
	corners[7] = vec3(left, top, front);

    for (int i = 0; i < sizeof(corners) / sizeof(corners[0]); i++) {
        this->cornersToDraw[i] = this->corners[i];
    }
}

vec3 cube::getCenter() const {
	const double halfSideLength = this->sideLength / 2;

	vec3 center(this->bottomLeftBack.x + halfSideLength, this->bottomLeftBack.y + halfSideLength, this->bottomLeftBack.z + halfSideLength);
	return center;
}

void cube::rotate(vec3 axis, double angle) {

	const vec3 center = this->getCenter();
	const int cornerCount = sizeof(corners) / sizeof(corners[0]);

	for (int i = 0; i < cornerCount; i++) {
		vec3 corner = this->corners[i];
		vec3 relativeCorner(corner.x - center.x, corner.y - center.y, corner.z - center.z);
		vec3 rotatedCorner = relativeCorner.toQuaternion().rotate(axis, angle).toVector();

		this->cornersToDraw[i] = vec3(rotatedCorner.x + center.x, rotatedCorner.y + center.y, rotatedCorner.z + center.z);
	}
}

void cube::eulerRotate(double angle_x, double angle_y, double angle_z) {
	const vec3 center = this->getCenter();
	const int cornerCount = sizeof(corners) / sizeof(corners[0]);

	for (int i = 0; i < cornerCount; i++) {
		vec3 corner = this->corners[i];
		vec3 relativeCorner(corner.x - center.x, corner.y - center.y, corner.z - center.z);

		vec3 rotatedCorner = relativeCorner.eulerRotate(angle_x, angle_y, angle_z);

		this->cornersToDraw[i] = vec3(rotatedCorner.x + center.x, rotatedCorner.y + center.y, rotatedCorner.z + center.z);
	}
}


void cube::draw() const {

	//Hvilke hjørner skal forbindes
	const int edges[12][2] = {
		{0, 1}, {1, 2}, {2, 3}, {3, 0}, // Bagsiden
		{4, 5}, {5, 6}, {6, 7}, {7, 4}, // Forsiden
		{0, 4}, {1, 5}, {2, 6}, {3, 7}  // Mellem fladerne
	};
	

	const int cornerCount = sizeof(this->cornersToDraw) / sizeof(this->cornersToDraw[0]);
	Vector3 points[cornerCount];

	for (int i = 0; i < cornerCount; i++) {
		vec3 corner = this->cornersToDraw[i];
		points[i] = Vector3((float)corner.x, (float)corner.y, (float)corner.z);
	}

	const int edgeCount = sizeof(edges) / sizeof(edges[0]);

	for (int i = 0; i < edgeCount; i++) {
		int start = edges[i][0];
		int end = edges[i][1];
		DrawLine3D(points[start], points[end], RED);
	}

	DrawSphere(points[0], 0.1f, BLUE);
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

std::ostream& operator<<(std::ostream& out, vec3 v)
{
	return out << '(' << v.x << ", " << v.y << ", " << v.z << ')';
}


double DegToRad(double degrees) {
	return degrees * (std::numbers::pi / 180);
}

double RadToDeg(double radians) {
	return radians * (180 / std::numbers::pi);
}


void Draw() {

	//initialisering
	const int windowWidth = 1280;
	const int windowHeight = 720;

	InitWindow(windowWidth, windowHeight, "Quaternion Project");
	SetTargetFPS(60);

	Camera3D camera{};
	camera.position = Vector3(6.0f, 5.0f, 8.0f);	// Kamera position
	camera.target = Vector3(0.0f, 0.0f, 0.0f);		// Hvilket punkt kigger kameraet på?
	camera.up = Vector3(0.0f, 1.0f, 0.0f);			// Hvilken retning er op for kameraet?
	camera.fovy = 45.0f;							// Kamera field of view
	camera.projection = CAMERA_PERSPECTIVE;			// Kamera type

	cube AwesomeQuaternionCube(vec3(-3, -1, -1), 2);
	cube LessAwesomeEulerCube(vec3(1, -1, -1), 2);
	
	vec3 axis(0, 0, 1);
	double angle = 0;
	double rotationSpeed = DegToRad(45);

	bool gimbalLockExampleActive = false;

	//Tegneloop
	while (!WindowShouldClose())
	{
		BeginDrawing();

		
		angle += rotationSpeed * GetFrameTime();
		AwesomeQuaternionCube.rotate(axis, angle);

		if (IsKeyPressed(KEY_SPACE)) {
			gimbalLockExampleActive = !gimbalLockExampleActive;
		}

		double angle_y = 0.0;
		if (gimbalLockExampleActive) {
			angle_y = DegToRad(90.0);
		}

		LessAwesomeEulerCube.eulerRotate(angle, angle_y, angle);


		
		ClearBackground(RAYWHITE);

		BeginMode3D(camera);
	//	DrawCube(cubePosition, 2.0f, 2.0f, 2.0f, RED);
	//	DrawCubeWires(cubePosition, 2.0f, 2.0f, 2.0f, BLACK);



		
		DrawGrid(10, 1.0f);
		
		//DrawLine3D(Vector3(0.0f, 0.0f, -50.0f), Vector3(0.0f, 0.0f, 50.0f), BLUE);	// z-akse
		
		AwesomeQuaternionCube.draw();
		LessAwesomeEulerCube.draw();



		EndMode3D();

		std::string xzText = std::to_string(std::lround(RadToDeg(angle)));
		std::string yText = std::to_string(std::lround(RadToDeg(angle_y)));
		std::string angleText = "Euler   x = " + xzText + "   y = " + yText + "   z = " + xzText + " grader";
		DrawText(angleText.c_str(), 20, 20, 24, BLACK);

		EndDrawing();
	}
	CloseWindow();
}


int main()
{
	


	//quaternion q_1(0, 1, 0, 0);
	//quaternion q_2(0, 0.5, 2, 3);
	//quaternion q = q_1*q_2;

	//vec3 axis(0, 0, 2);

	//std::cout << q_1.rotate(axis, std::numbers::pi * 1.5) << " og " << q_1.rotate(axis, DegToRad(270));
	



	

	Draw();
}

