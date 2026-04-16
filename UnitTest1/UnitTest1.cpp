#include "pch.h"
#include "CppUnitTest.h"
#include "../ООП РІ-13 Резниченко ЛР-5.1I/Date.h"
#include "../ООП РІ-13 Резниченко ЛР-5.1I/Exceptions.h"
#include "../ООП РІ-13 Резниченко ЛР-5.1I/Goods.h"
#include "../ООП РІ-13 Резниченко ЛР-5.1I/Object.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace UnitTest1
{
	TEST_CLASS(UnitTest1)
	{
	public:
		
		TEST_METHOD(TestMethod1)
		{
			auto func = [] {
				throw std::invalid_argument("Error");
				};

			Assert::ExpectException<std::invalid_argument>(func, L"Очікувався виняток std::invalid_argument, але його не було.");
        }
	};
}
