#include "pch.h"
#include "CppUnitTest.h"
#include "../Lab_PDS_6/Lab_PDS_6.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTestPDS6
{
	TEST_CLASS(UnitTestPDS6)
	{
	public:

		TEST_METHOD(TestAdjacencyMatrix)
		{
			int n = 3, m = 3;
			int edges[3][2] = { {1,2}, {2,3}, {1,3} };
			int A[50][50];

			buildAdjacencyMatrix(n, m, edges, A);

			Assert::AreEqual(0, A[0][0]);
			Assert::AreEqual(1, A[0][1]);
			Assert::AreEqual(1, A[0][2]);
			Assert::AreEqual(0, A[1][0]);
			Assert::AreEqual(0, A[1][1]);
			Assert::AreEqual(1, A[1][2]);
			Assert::AreEqual(0, A[2][0]);
			Assert::AreEqual(0, A[2][1]);
			Assert::AreEqual(0, A[2][2]);
		}

		TEST_METHOD(TestIncidenceMatrix)
		{
			int n = 3, m = 3;
			int edges[3][2] = { {1,2}, {2,3}, {1,3} };
			int B[50][50];

			buildIncidenceMatrix(n, m, edges, B);

			Assert::AreEqual(1, B[0][0]);
			Assert::AreEqual(0, B[0][1]);
			Assert::AreEqual(1, B[0][2]);
			Assert::AreEqual(-1, B[1][0]);
			Assert::AreEqual(1, B[1][1]);
			Assert::AreEqual(0, B[1][2]);
			Assert::AreEqual(0, B[2][0]);
			Assert::AreEqual(-1, B[2][1]);
			Assert::AreEqual(-1, B[2][2]);
		}
	};
}
