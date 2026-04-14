#include "pch.h"
#include "CppUnitTest.h"
#include "../../lab_5_1_B/lab_5_1_B.cpp"
#include "../Matrix.h"
#include "../Matrix.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTestMatrix
{
	TEST_CLASS(UnitTestMatrix)
	{
	public:

		TEST_METHOD(TestIncrementAndElement)
		{
			Matrix m(2, 2);
			m++;
			int res = m.GetElm(0, 1);

			Assert::AreEqual(1, res);
		}
	};
}