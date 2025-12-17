#include "ConnectionPool.h"
#include<iostream>
using namespace std;
using namespace Json;
#include<fstream>


ConnectionPool* ConnectionPool::getConnectionPool()
{
	static ConnectionPool pool;
	return &pool;
}

shared_ptr<MysqlConn> ConnectionPool::getConnection()
{
	unique_lock<mutex>locker(m_mutexQ);
	while (m_connectionQ.empty())
	{
		if (cv_status::timeout == m_condConn.wait_for(locker, chrono::milliseconds(m_timeout)))
		{
			if (m_connectionQ.empty())
			{
				continue;
			}
		}
	}
	shared_ptr<MysqlConn>conn(m_connectionQ.front(), [this](MysqlConn* conn) {
		unique_lock<mutex>lcoker(m_mutexQ);
		conn->refreshAliveTime();
		m_connectionQ.push(conn);
		});
	m_connectionQ.pop();
	m_condProduce.notify_one();
	return conn;
}

ConnectionPool::~ConnectionPool()
{
	while (!m_connectionQ.empty())
	{
		MysqlConn* conn = m_connectionQ.front();
		m_connectionQ.pop();
		delete conn;
	}
}

ConnectionPool::ConnectionPool()
{
	if (!parseJsonFile())
	{
		return;
	}
	for (int i = 0; i < m_minSize; i++)
	{
		addConnection();
	}
	thread t1(&ConnectionPool::produceConnection,this);
	thread t2(&ConnectionPool::recycleConnection,this);
	t1.detach();
	t2.detach();
}

bool ConnectionPool::parseJsonFile()
{
	ifstream ifs("dbconf.json");
	Reader rd;
	Value root;
	rd.parse(ifs,root);
	if (root.isObject())
	{
		m_ip = root["ip"].asString();
		m_user = root["userName"].asString();
		m_passwd = root["password"].asString();
		m_dbName = root["dbName"].asString();
		m_minSize = root["minSize"].asInt();
		m_maxSize = root["maxSize"].asInt();
		m_maxIdleTime = root["maxIdelTime"].asInt();
		m_timeout = root["timeout"].asInt();
		m_port = root["port"].asInt();
		return true;
	}
	return false;
}

void ConnectionPool::produceConnection()
{
	while (true)
	{
		unique_lock<mutex>locker(m_mutexQ);
		while (m_connectionQ.size() >= m_minSize)
		{
			m_condProduce.wait(locker);
		}
		addConnection();
		m_condConn.notify_one();
	}
}

void ConnectionPool::recycleConnection()
{
	while (true)
	{
		this_thread::sleep_for(chrono::milliseconds(500));
		lock_guard<mutex>locker(m_mutexQ);
		while (m_connectionQ.size() > m_maxSize)
		{
			MysqlConn* conn = m_connectionQ.front();
			if (conn->getAliveTime() >= m_maxIdleTime)
			{
				m_connectionQ.pop();
				delete conn;
			}
			else
				break;
		}
	}
}

void ConnectionPool::addConnection()
{
	MysqlConn* conn = new MysqlConn;
	if (conn->connect(m_user, m_ip, m_dbName, m_passwd, m_port))
	{
		conn->refreshAliveTime();
		m_connectionQ.push(conn);
	}
}
