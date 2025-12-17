#include "MysqlConn.h"

MysqlConn::MysqlConn()
{
	m_conn = mysql_init(nullptr);
}

MysqlConn::~MysqlConn()
{
	if (m_conn != nullptr)
	{
		mysql_close(m_conn);
	}
	freeResult();
}

bool MysqlConn::connect(string userName, string ip, string dbName, string password, unsigned short port)
{
	m_conn = mysql_real_connect(m_conn,ip.c_str(), userName.c_str(),
password.c_str(),dbName.c_str(),port,nullptr,0);
	mysql_query(m_conn,"set names 'gb2312'");
	if (m_conn != nullptr)
		return true;
	return false;
}

bool MysqlConn::update(string sql)
{
	if (mysql_query(m_conn, sql.c_str()))
		return false;
	return true;
}

bool MysqlConn::query(string sql)
{
	freeResult();
	if (mysql_query(m_conn, sql.c_str()))
		return false;
	m_result = mysql_store_result(m_conn);
	return true;
}

bool MysqlConn::next()
{
	if (m_result)
	{
		m_row = mysql_fetch_row(m_result);
		if (m_row)
			return true;
	}
	return false;
}

string MysqlConn::value(int index)
{
	int count = mysql_num_fields(m_result);
	if (index >= count || index < 0)
		return string();
	char* val = m_row[index];
	unsigned long length = mysql_fetch_lengths(m_result)[index];
	return string(val, length);
}

bool MysqlConn::commit()
{
	return mysql_commit(m_conn);
}

bool MysqlConn::transaction()
{
	return mysql_autocommit(m_conn,false);
}

bool MysqlConn::rollback()
{
	return mysql_rollback(m_conn);
}

void MysqlConn::refreshAliveTime()
{
	m_alivetime = steady_clock::now();
}

long long MysqlConn::getAliveTime()
{
	nanoseconds res = steady_clock::now() - m_alivetime;
	milliseconds millsec = duration_cast<milliseconds>(res);
	return millsec.count();
}

void MysqlConn::freeResult()
{
	if (m_result)
	{
		mysql_free_result(m_result);
		m_result = nullptr;
	}
}
