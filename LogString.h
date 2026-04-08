#pragma once
class LogString
{
public:
	LogString();
	~LogString();
	// 获取子协议解析
	static bool __stdcall GetString(WORD wCommend, const PVOID pData, int iLen, PVOID pOutData, int iOutLen);
};

