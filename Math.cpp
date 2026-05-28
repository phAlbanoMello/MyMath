#include <iostream>
#include "Vector3D.h"
#include "Matrix3D.h"

static void Print(std::string string);
static void Print(float value);

void RunScalingPrompt(Vector3D& vC);
void TestBaseVectorOperations();
void RunMovementSystem();
void RunDividingPrompt(Vector3D& vC);

void PromptFloat(float& scalar);

bool running;

Vector3D mPosition;

int main()
{
	//TestBaseVectorOperations();
	running = true;
	mPosition = Vector3D();

	Matrix3D matrixA(Vector3D(1, 0, 0),
					 Vector3D(0, 1, 0), 
					 Vector3D(0, 0, 1));

	Matrix3D& mRefA = matrixA;

	Matrix3D matrixB(Vector3D(1, 2, 3),
				     Vector3D(4, 5, 6), 
					 Vector3D(7, 8, 9));

	Matrix3D& mRefB = matrixB;

	//Print(ToString(Vector3D(mRefB[0][1], mRefB[0][2], mRefB[1][1])));

	while (running) {
		/*RunScalingPrompt(vC);
		RunDividingPrompt(vC);*/
		

		//RunMovementSystem();
		Print("Matriz A");
		Print(MToString(mRefA));
		Print("Matriz B");
		Print(MToString(mRefB));
		Print("----------------");
		Print("A por B = ");
		Matrix3D resultA = mRefA * mRefB;
		Print(MToString(resultA));
		Print("----------------");
		Print("B por A = ");
		Matrix3D resultB = mRefB * mRefA;
		Print(MToString(resultB));




		//std::cout << MToString(mRefB);
		std::string input;
		std::cin >> input;
	}
}

void RunMovementSystem()
{
	Print("Player is at " + ToString(mPosition));


	std::string input;
	std::cin >> input;

	Vector3D movement(0, 0, 0);

	for (size_t i = 0; i < input.size(); i++)
	{
		if (input[i] == 'a')
		{
			movement.x -= 1;
		}if (input[i] == 'd')
		{
			movement.x += 1;
		}if (input[i] == 'w')
		{
			movement.y += 1;
		}if (input[i] == 's')
		{
			movement.y -= 1;
		}
	}

	mPosition += movement;
	system("cls");
}

void TestBaseVectorOperations()
{
	Vector3D vA(1.0f, 1.0f, 1.0f);
	Vector3D vB(3.0f, 3.0f, 3.0f);
	Vector3D vC(9.0f, 9.0f, 9.0f);

	Vector3D vAmB = vA - vB;
	Vector3D vApB = vA + vB;
	Vector3D vAmbB = vA * vB;
	Vector3D vCdbB = vC / vB;

	Print("VectorA - VectorB = " + ToString(vAmB));
	Print("VectorA + VectorB = " + ToString(vApB));
	Print("VectorA * VectorB = " + ToString(vAmbB));
	Print("VectorC / VectorB = " + ToString(vCdbB));
}

void RunScalingPrompt(Vector3D& vC)
{
	Print("Vector C is " + ToString(vC));
	Print("Give a scalar to multiply it by : ");
	float scalar;
	PromptFloat(scalar);

	Vector3D result = vC * scalar;

	Print("Result is : " + ToString(result));
}

void RunDividingPrompt(Vector3D& vC)
{
	Print("Vector C is " + ToString(vC));
	Print("Give a scalar to divide it by : ");
	float scalar;
	PromptFloat(scalar);

	Vector3D result = vC / scalar;

	Print("Result is : " + ToString(result));
}

void PromptFloat(float& scalar)
{
	while (true) {

		std::cin >> scalar;

		if (std::cin.fail()) {
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			std::cout << "Invalid input. Please enter a valid floating-point number: ";
		}
		else { break; }
	}
}

static void Print(std::string string) {
	std::cout << string << std::endl;
}
static void Print(float value) {
	std::cout << value << std::endl;
}