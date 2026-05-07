#include "pch.h"
#include "CppUnitTest.h"

#include "../oop6.5/oop6.5.cpp"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace QueueUnitTests
{
	TEST_CLASS(QueueTests)
	{
	public:

		TEST_METHOD(TestQueueIntBasicOperations)
		{
			Queue<int> q;
			q.enqueue(10);
			q.enqueue(20);
			q.enqueue(30);

			Assert::AreEqual(10, q.peek());
			Assert::AreEqual((size_t)3, q.getSize());

			q.dequeue();
			Assert::AreEqual(20, q.peek());
			Assert::AreEqual((size_t)2, q.getSize());
		}

		TEST_METHOD(TestQueueDouble)
		{
			Queue<double> q;
			q.enqueue(5.5);
			q.enqueue(10.1);

			Assert::AreEqual(5.5, q.peek());
			q.dequeue();
			Assert::AreEqual(10.1, q.peek());
		}

		TEST_METHOD(TestQueueString)
		{
			Queue<std::string> q;
			q.enqueue("First");
			q.enqueue("Second");

			Assert::AreEqual(std::string("First"), q.peek());
			q.dequeue();
			Assert::AreEqual(std::string("Second"), q.peek());
		}

		TEST_METHOD(TestQueueDequeueException)
		{
			Queue<int> q;

			auto func = [&q] { q.dequeue(); };

			Assert::ExpectException<std::out_of_range>(func);
		}

		TEST_METHOD(TestQueuePeekException)
		{
			Queue<double> q;

			auto func = [&q] { q.peek(); };

			Assert::ExpectException<std::out_of_range>(func);
		}

		TEST_METHOD(TestQueueIsEmpty)
		{
			Queue<int> q;
			Assert::IsTrue(q.isEmpty());

			q.enqueue(100);
			Assert::IsFalse(q.isEmpty());

			q.dequeue();
			Assert::IsTrue(q.isEmpty());
		}
	};
}