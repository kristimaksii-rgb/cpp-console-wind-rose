#include "pch.h"
#include "CppUnitTest.h"
#include "../main-project/wind_rose.h"
#include "../main-project/processing.h"
#include "../main-project/processing.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace unittestproject
{
	TEST_CLASS(unittestproject)
	{
	public:
		TEST_METHOD(TestAverageSpeedNormal)
		{
			const int size = 4;
			wind_record* records[size];
			for (int i = 0; i < size; i++) records[i] = new wind_record();

			records[0]->month = 5; records[0]->speed = 4.0;
			records[1]->month = 5; records[1]->speed = 6.0;
			records[2]->month = 6; records[2]->speed = 10.0;
			records[3]->month = 5; records[3]->speed = 5.0;

			Assert::AreEqual(5.0, process(records, size, 5), 0.001);

			for (int i = 0; i < size; i++) delete records[i];
		}

		TEST_METHOD(TestSingleRecordInMonth)
		{
			const int size = 3;
			wind_record* records[size];
			for (int i = 0; i < size; i++) records[i] = new wind_record();

			records[0]->month = 1; records[0]->speed = 3.5;
			records[1]->month = 2; records[1]->speed = 7.2;
			records[2]->month = 3; records[2]->speed = 4.1;

			Assert::AreEqual(7.2, process(records, size, 2), 0.001);

			for (int i = 0; i < size; i++) delete records[i];
		}

		TEST_METHOD(TestFractionalAverage)
		{
			const int size = 2;
			wind_record* records[size];
			for (int i = 0; i < size; i++) records[i] = new wind_record();

			records[0]->month = 10; records[0]->speed = 2.5;
			records[1]->month = 10; records[1]->speed = 4.0;

			Assert::AreEqual(3.25, process(records, size, 10), 0.001);

			for (int i = 0; i < size; i++) delete records[i];
		}
	};
}