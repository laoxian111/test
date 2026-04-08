#pragma once
class CardTool
{
private:
	static CString m_mTableDatastrPath;//tabledata 所在路径
	static BOOL	m_bGetIniStatu;//ini文件获取成功
public:
	CardTool();
	~CardTool();
	static bool OnParseConfig(CString csCfgName);
	static bool OnReadGameData(CString csTableName, void* cbRepertoryCard, int nCardCount);
	static bool OnWritePaiCardData(TCHAR* TableId, int nPlaycount, void* cbRepertoryCard, int nCardCount);
};

