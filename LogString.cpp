#include "stdafx.h"
#include "LogString.h"


LogString::LogString()
{
}


LogString::~LogString()
{
}


// 获取子协议解析
bool LogString::GetString(WORD wCommend, const PVOID pData, int iLen, PVOID pOutData, int iOutLen)
{
	//int a = 1;
	//switch (wCommend)
	//{
	////case SUB_S_SEND_LAIZIGANG:
	////{
	////	return ((CMD_S_OutCard*)pData)->ToString((TCHAR*)pOutData, iOutLen);
	////}
	//case SUB_C_OPERATE_CARD:
	//{
	//	return ((CMD_C_OperateCard*)pData)->ToString((TCHAR*)pOutData, iOutLen);
	//}
	//case SUB_S_GAME_START:
	//{
	//	return ((CMD_S_GameStart*)pData)->ToString((TCHAR*)pOutData, iOutLen);
	//}
	//case SUB_S_OUT_CARD:
	//{
	//	return ((CMD_S_OutCard*)pData)->ToString((TCHAR*)pOutData, iOutLen);
	//}
	//case SUB_S_SEND_CARD:
	//{
	//	return ((CMD_S_SendCard*)pData)->ToString((TCHAR*)pOutData, iOutLen);
	//}
	//case SUB_S_OPERATE_NOTIFY:
	//{
	//	return ((CMD_S_OperateNotify*)pData)->ToString((TCHAR*)pOutData, iOutLen);
	//}
	//case SUB_S_OPERATE_RESULT:
	//{
	//	return ((CMD_S_OperateResult*)pData)->ToString((TCHAR*)pOutData, iOutLen);
	//}
	//case SUB_S_CARD_NSENT:
	//{
	//	return ((CMD_S_CardNsent*)pData)->ToString((TCHAR*)pOutData, iOutLen);
	//}
	//case SUB_S_LIANG_FENG:
	//{
	//	return ((CMD_S_LiangFeng*)pData)->ToString((TCHAR*)pOutData, iOutLen);
	//}
	//case SUB_S_TING_CARD:
	//{
	//	return ((CMD_S_TingCard*)pData)->ToString((TCHAR*)pOutData, iOutLen);
	//}
	//case SUB_S_PANGGUAN:
	//{
	//	return ((CMD_S_PangGuan*)pData)->ToString((TCHAR*)pOutData, iOutLen);
	//}
	//case SUB_S_MENGSZ_NOTIFY:
	//{
	//	return ((CMD_S_MENG_NOTIFY*)pData)->ToString((TCHAR*)pOutData, iOutLen);
	//}
	//case SUB_S_MENGSZ_RESULT:
	//{
	//	return ((CMD_S_MENG_RESULT*)pData)->ToString((TCHAR*)pOutData, iOutLen);
	//}
	//default:
	//	break;
	//}
	
	return true;
}
