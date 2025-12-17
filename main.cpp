#include"ConnectionPool.h"
#include<chrono>
using namespace chrono;
//单线程，非连接池
void op1(int begin,int end)
{
	for (int i = begin; i < end; i++)
	{
		MysqlConn conn;
		conn.connect( "root", "localhost", "testdb", "123456", 3306);
		char sql[1024];
		sprintf(sql,"insert into Student_information values('薛之谦',%d)",0731+i);
		conn.update(sql);
	}
}

//单线程，连接池
void op2(ConnectionPool *pool,int begin, int end)
{
	for (int i = begin; i < end; i++)
	{
		shared_ptr<MysqlConn> conn=pool->getConnection();
		char sql[1024];
		sprintf(sql, "insert into Student_information values('周杰伦',%d)", 22334 + i);
		conn->update(sql);
	}
}

//单线程
void test1()
{
#if 0
	//单线程，非连接池，耗时：26418891600 纳秒 26418 毫秒
	steady_clock::time_point begin = steady_clock::now();
	op1(0,5000);
	steady_clock::time_point end = steady_clock::now();
	auto length = end - begin;
	cout << "单线程，非连接池，耗时：" << length.count() << " 纳秒 "
		<< length.count() / 1000000 << " 毫秒" << endl;
#else
	//单线程，连接池，耗时：6152342200 纳秒 6152 毫秒
	ConnectionPool* pool = ConnectionPool::getConnectionPool();
	steady_clock::time_point begin = steady_clock::now();
	op2(pool,0, 5000);
	steady_clock::time_point end = steady_clock::now();
	auto length = end - begin;
	cout << "单线程，连接池，耗时：" << length.count() << " 纳秒 "
		<< length.count() / 1000000 << " 毫秒" << endl;
#endif
}

void test2()
{
#if 0
	//多线程，非连接池，耗时：6689407700 纳秒 6689 毫秒
	steady_clock::time_point begin = steady_clock::now();
	MysqlConn conn;
	conn.connect("root", "localhost", "testdb", "123456", 3306);
	thread t1(op1,0,1000);
	thread t2(op1, 1000, 2000);
	thread t3(op1, 2000, 3000);
	thread t4(op1, 3000, 4000);
	thread t5(op1, 4000, 5000);
	t1.join();
	t2.join();
	t3.join();
	t4.join();
	t5.join();
	steady_clock::time_point end = steady_clock::now();
	auto length = end - begin;
	cout << "多线程，非连接池，耗时：" << length.count() << " 纳秒 "
		<< length.count() / 1000000 << " 毫秒" << endl;
#else
	//多线程，连接池，耗时：1940762100 纳秒 1940 毫秒
	ConnectionPool *pool = ConnectionPool::getConnectionPool();
	steady_clock::time_point begin = steady_clock::now();
	thread t1(op2, pool, 0, 1000);
	thread t2(op2, pool, 1000, 2000);
	thread t3(op2, pool, 2000, 3000);
	thread t4(op2, pool, 3000, 4000);
	thread t5(op2, pool, 4000, 5000);
	t1.join();
	t2.join();
	t3.join();
	t4.join();
	t5.join();
	steady_clock::time_point end = steady_clock::now();
	auto length = end - begin;
	cout << "多线程，连接池，耗时：" << length.count() << " 纳秒 "
		<< length.count() / 1000000 << " 毫秒" << endl;
#endif
}

void query()
{
	MysqlConn conn;
	conn.connect("root", "localhost", "testdb", "123456", 3306);
	conn.update("insert into Student_information values('薛之谦',100)");
	conn.query("select * from Student_information");
	while (conn.next())
	{
		cout << conn.value(0) << " "
			<< conn.value(1) << endl;
	}
}

int main()
{
	test2();
	
	return 0;
}