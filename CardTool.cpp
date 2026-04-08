#include "stdafx.h"
#include "CardTool.h"

BOOL CardTool::m_bGetIniStatu = false;
CString CardTool::m_mTableDatastrPath = L"";

CardTool::CardTool()
{
}
CardTool::~CardTool()
{
}

/*
函数说明：解析获取写入数据到配置的文件路径
参数：
	@csCfgName：配置文件名
返回值：false 失败，反之成功
*/
bool CardTool::OnParseConfig(CString csCfgName){
	CString strCfgFile;
	GetModuleFileName(NULL, strCfgFile.GetBufferSetLength(MAX_PATH), MAX_PATH);
	strCfgFile.ReleaseBuffer();
	WCHAR* pTmp = wcsrchr(strCfgFile.GetBuffer(), L'\\');
	if (pTmp)
	{
		*pTmp = 0;
	}
	PathAppend(strCfgFile.GetBufferSetLength(MAX_PATH), csCfgName);//cfg.ini
	strCfgFile.ReleaseBuffer();
	GetPrivateProfileString(_T("datapath"), _T("value"), _T(""), m_mTableDatastrPath.GetBufferSetLength(MAX_PATH), MAX_PATH, strCfgFile.GetBuffer());
	//m_mTableDatastrPath.ReleaseBuffer();

	m_bGetIniStatu = GetPrivateProfileInt(_T("writedata"), _T("value"), 0, strCfgFile.GetBuffer());
	return m_bGetIniStatu;
}


/*
函数说明：写入牌数据
参数：
	@TableId：房间号
	@nPlaycount：配牌对应局数
	@cbRepertoryCard：牌数据
	@nCardCount：牌个数
返回值：false 失败，反之成功
*/
bool CardTool::OnWritePaiCardData(TCHAR* TableId, int nPlaycount, void* cbRepertoryCard, int nCardCount)
{

	if (!m_bGetIniStatu)
	{
		return m_bGetIniStatu;
	}
	SYSTEMTIME stTime;
	GetLocalTime(&stTime);
	CString sTimerDir;
	sTimerDir.Format(_T("%d月%d日-%d时"), stTime.wMonth, stTime.wDay, stTime.wHour);
	CString strFileName;
	if (m_mTableDatastrPath.IsEmpty())
	{
		strFileName.Format(_T("TableData\\%s\\Table_%s_%d.dat"), TableId, sTimerDir.GetBuffer(), nPlaycount);
	}
	else
	{
		strFileName.Format(_T("%s\\TableData\\%s\\Table_%s_%d.dat"), m_mTableDatastrPath.GetBuffer(), sTimerDir.GetBuffer(), TableId, nPlaycount);
	}

	CString strCreate;
	strCreate = m_mTableDatastrPath;
	PathAppend(strCreate.GetBufferSetLength(MAX_PATH), _T("\\TableData"));
	strCreate.ReleaseBuffer();

	if (!PathFileExists(strCreate.GetBuffer()))
	{
		CreateDirectory(strCreate.GetBuffer(), NULL);
	}
	PathAppend(strCreate.GetBufferSetLength(MAX_PATH), sTimerDir.GetBuffer());
	strCreate.ReleaseBuffer();
	if (!PathFileExists(strCreate.GetBuffer()))
	{
		CreateDirectory(strCreate.GetBuffer(), NULL);
	}

	//HANDLE hFile = CreateFile(strFileName, GENERIC_WRITE, FILE_SHARE_WRITE, NULL, CREATE_NEW, NULL, NULL);
	HANDLE hFile = CreateFile(strFileName, GENERIC_WRITE, FILE_SHARE_WRITE, NULL, CREATE_ALWAYS, NULL, NULL);
	if (hFile != INVALID_HANDLE_VALUE)
	{
		DWORD dwWrite;
		WriteFile(hFile, cbRepertoryCard, nCardCount, &dwWrite, NULL);
		//switch (bGameType)//不同玩法，用不同的牌
		//{
		//case huapai:
		//{
		//	WriteFile(hFile, m_cbRepertoryCard_Two, MAX_REPERTORY_HUA_TWO, &dwWrite, NULL);
		//}
		//case huapai2:
		//{
		//	WriteFile(hFile, m_cbRepertoryCard_One, MAX_REPERTORY_HUA_ONE, &dwWrite, NULL);
		//}
		//case huapai3:
		//{
		//	WriteFile(hFile, m_cbRepertoryCard, MAX_REPERTORY_HUA, &dwWrite, NULL);
		//}
		//default:
		//	break;
		//}
		CloseHandle(hFile);
		return true;
	}
	//创建文件失败
	return false;

}

/*
函数说明：读取牌数据
参数：
	@csTableName：同一目录下的配牌文件名称
	@cbRepertoryCard：获取牌数据库存
	@nCardCount：牌总数
返回值：false 失败，反之成功
*/
bool CardTool::OnReadGameData(CString csTableName,void* cbRepertoryCard, int nCardCount)
{
	CString strFileName;
	strFileName = csTableName;
	if (!PathFileExists(csTableName))//_T("Table.dat")
	{
		return false;
	}

	HANDLE hFile = CreateFile(strFileName, GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_ALWAYS, NULL, NULL);

	if (hFile != INVALID_HANDLE_VALUE)
	{
		DWORD dwRead;
		DWORD dwFileSize;
		DWORD fileSize = GetFileSize(hFile, &dwFileSize);
		if (fileSize != nCardCount)
		{
			CloseHandle(hFile);
			return false;
		}
		SetFilePointer(hFile, 0, 0, FILE_BEGIN);

		ReadFile(hFile, cbRepertoryCard, nCardCount, &dwRead, NULL);
		//switch (bGameType)//不同玩法，用不同的牌
		//{
		//case huapai:
		//{
		//	ReadFile(hFile, m_cbRepertoryCard_Two, MAX_REPERTORY_HUA_TWO, &dwRead, NULL);
		//	break;
		//}
		//case huapai2:
		//{
		//	ReadFile(hFile, m_cbRepertoryCard_One, MAX_REPERTORY_HUA_ONE, &dwRead, NULL);
		//	break;
		//}
		//case huapai3:
		//{
		//	ReadFile(hFile, m_cbRepertoryCard, MAX_REPERTORY_HUA, &dwRead, NULL);
		//	break;
		//}
		//default:
		//	break;
		//}
		CloseHandle(hFile);
		return true;
	}
	return false;
}
