#include "pch.h"
#include "CppUnitTest.h"
#include <string>
#include "../MyContainers.h" 

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace std;

namespace UnitTest
{
	TEST_CLASS(Lab66UnitTest)
	{
	public:

		TEST_METHOD(TestDequeStack)
		{

			MyStack<int, MyDeque<int>> stack;

			Assert::IsTrue(stack.empty(), L"Помилка: Стек не порожній при створенні.");

			stack.push(10);
			stack.push(20);
			stack.push(30);

			Assert::IsFalse(stack.empty(), L"Помилка: Стек порожній після додавання елементів.");

			Assert::AreEqual(30, stack.top(), L"Помилка: На верхівці має бути 30.");

			stack.pop();
			Assert::AreEqual(20, stack.top(), L"Помилка: На верхівці має бути 20 після одного pop().");

			stack.pop();
			Assert::AreEqual(10, stack.top(), L"Помилка: На верхівці має бути 10 після двох pop().");

			stack.pop();
			Assert::IsTrue(stack.empty(), L"Помилка: Стек має бути порожнім після видалення всіх елементів.");
		}

		TEST_METHOD(TestQueueStack)
		{
			MyStack<string, MyQueue<string>> stack;

			Assert::IsTrue(stack.empty());

			stack.push("Перший");
			stack.push("Другий");
			stack.push("Третій");

			Assert::AreEqual(string("Третій"), stack.top(), L"Помилка: Спеціалізація черги неправильно обробляє LIFO.");

			stack.pop();
			Assert::AreEqual(string("Другий"), stack.top());

			stack.pop();
			Assert::AreEqual(string("Перший"), stack.top());

			stack.pop();
			Assert::IsTrue(stack.empty());
		}

		TEST_METHOD(TestIterator)
		{
			MyStack<int, MyQueue<int>> stack;

			stack.push(1);
			stack.push(2);
			stack.push(3);

			int expectedOrder[] = { 3, 2, 1 };
			int index = 0;

			for (MyStack<int, MyQueue<int>>::iterator it = stack.begin(); it != stack.end(); ++it)
			{
				Assert::AreEqual(expectedOrder[index], *it, L"Помилка: Ітератор видає неправильний порядок елементів.");
				index++;
			}

			Assert::AreEqual(3, index, L"Помилка: Ітератор пройшов неправильну кількість елементів.");
		}
	};
}