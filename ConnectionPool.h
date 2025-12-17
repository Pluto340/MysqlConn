#pragma once
#include<queue>
#include<mutex>
#include<condition_variable>
#include"MysqlConn.h"
#include"json/json.h"

class ConnectionPool
{
public:
	static ConnectionPool* getConnectionPool();
	shared_ptr<MysqlConn>getConnection();
	ConnectionPool(const ConnectionPool& obj) = delete;
	ConnectionPool& operator=(const ConnectionPool& obj) = delete;
	~ConnectionPool();
private:
	ConnectionPool();
	bool parseJsonFile();
	void produceConnection();
	void recycleConnection();
	void addConnection();

	string m_ip;
	string m_user;
	string m_passwd;
	string m_dbName;
	unsigned int m_port;
	int m_minSize;
	int m_maxSize;
	int m_timeout;
	int m_maxIdleTime;
	queue<MysqlConn*>m_connectionQ;
	mutex m_mutexQ;
	condition_variable m_condConn;
	condition_variable m_condProduce;
};