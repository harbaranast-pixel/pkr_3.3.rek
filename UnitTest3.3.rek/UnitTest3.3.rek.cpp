#include "pch.h"
#include "CppUnitTest.h"
#include "../pkr_3.3.rek/Source.cpp"


using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest33it
{
	TEST_CLASS(UnitTest33it)
	{
	public:

		TEST_METHOD(TestMethod1)
		{
			Elem* first = NULL;
			Elem* last = NULL;

			enqueue(first, last, 10);
			enqueue(first, last, 20);
			enqueue(first, last, 30);

			Remove(first, last, 30);

			Assert::IsNotNull(first);
			Assert::AreEqual(10, first->info);

			Assert::IsNotNull(first->next);
			Assert::AreEqual(30, first->next->info);

			Assert::AreEqual(first->next->prev->info, 10);

			while (first != NULL) {
				Elem* tmp = first;
				first = first->next;
				delete tmp;
			}
		}
	};
}