#pragma once
#include <vector>
#include <unordered_map>





class ReplayRecordManager
{

public:
	static ReplayRecordManager& Instance()
	{
		static ReplayRecordManager instance;
		return instance;
	}
	~ReplayRecordManager();

private:
	ReplayRecordManager();
	
	std::unordered_map<UINT32, std::list<CMD_GR_ReplayRecordResp>>	 m_userRecords;
};

