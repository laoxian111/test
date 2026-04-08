#include "StdAfx.h"
#include "TableFrameSinkZhiPai.h"

//BYTE	g_cbValueIndex[MAX_HANDVALUE_NUM] = {
//	0, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 1, 2, 14, 15
//};		//牌值数组

//构造函数
TableFrameSinkZhiPai::TableFrameSinkZhiPai()
{
	m_pITableFrame = NULL;
	m_pGameServiceOption = NULL;

	//牌值数组
	g_cbValueIndex[0] = 0;
	g_cbValueIndex[1] = 3;
	g_cbValueIndex[2] = 4;
	g_cbValueIndex[3] = 5;
	g_cbValueIndex[4] = 6;
	g_cbValueIndex[5] = 7;
	g_cbValueIndex[6] = 8;
	g_cbValueIndex[7] = 9;
	g_cbValueIndex[8] = 10;
	g_cbValueIndex[9] = 11;
	g_cbValueIndex[10] = 12;
	g_cbValueIndex[11] = 13;
	g_cbValueIndex[12] = 1;
	g_cbValueIndex[13] = 2;
	g_cbValueIndex[14] = 14;
	g_cbValueIndex[15] = 15;

	//游戏标示
	memset(&m_gameConfig, 0, sizeof(CMD_S_GameConfig));
	m_cbGameType = 0;
	//m_cbPlayerNum = 0; GAME_PLAY;
	//m_cbCardNum = 0; MAX_REPERTORY_DDZ;

	m_cbPlayerNum = m_gameConfig.playNum;
	if (m_gameConfig.playNum == 2)
	{
		m_cbPlayerNum = 3;
	}
	m_cbCardNum = MAX_REPERTORY_FD;
	m_wFengding = 255;
	//是否明牌
	for (int i = 0; i < GAME_PLAYER; ++i)
	{
		m_Ming[i] = 0;
	}
	m_Mings = false;
	ZeroMemory(m_MingState, sizeof(m_MingState));

	//用户状态
	ZeroMemory(m_cbTrustee, sizeof(m_cbTrustee));
	ZeroMemory(m_cbTimeOutCount, sizeof(m_cbTimeOutCount));
	ZeroMemory(m_cbOffline, sizeof(m_cbOffline));
	ZeroMemory(m_IsStatus, sizeof(m_IsStatus));

	//玩家分数
	ZeroMemory(m_lGameTatolScore, sizeof(m_lGameTatolScore));
	ZeroMemory(m_lGameScore, sizeof(m_lGameScore));
	for (int i = 0; i < GAME_PLAYER; ++i)
		m_lUserTmpScore[i] = TEMP_MAX_SCORE;	//用户临时积分
	ZeroMemory(m_HuPaiLiuShui, sizeof(m_HuPaiLiuShui));
	ZeroMemory(m_cbVictories, sizeof(m_cbVictories));

	//游戏回放
	m_bReplayRecordStart = false;

	m_cbHuiTiCount = 0;
	//单局游戏标识      
	m_wBankerUser = INVALID_CHAIR;
	m_wCurrentUser = INVALID_CHAIR;
	m_wCurrentOperate = 0;
	m_nGameStatus = GAME_STATUS_NOTSTART_T;
	memset(&m_struGameMulriple, 0, sizeof(GameMulriple_T));

	// 开局状态
	memset(&m_cbDoubleStatus, 0, sizeof(m_cbDoubleStatus));
	memset(&m_cbJiaoStatus, 0, sizeof(m_cbJiaoStatus));
	memset(&m_cbQiangStatus, 0, sizeof(m_cbQiangStatus));

	//出牌信息
	for (BYTE i = 0; i < GAME_PLAYER; ++i)
		m_cbCardIndex[i].clear();
	ZeroMemory(m_cbResponse, sizeof(m_cbResponse));
	memset(&m_struOutCard, 0, sizeof(OutCard_T));
	memset(&m_cbOutCount, 0, sizeof(m_cbOutCount));

	//出牌提示
	m_cbHintNum = 0;
	m_cbCurrentHintNum = 0;
	ZeroMemory(m_cbHintCard, sizeof(m_cbHintCard));

	//发牌信息
	m_cbLeftCardCount = 0;
	ZeroMemory(m_cbRepertoryCard, sizeof(m_cbRepertoryCard));
	CardTool::OnParseConfig(L"cfg.ini");

	//翻蹲变量初始化
	ZeroMemory(m_cbCardIndexFD, sizeof(m_cbCardIndexFD));
	ZeroMemory(m_cbZhongJiangCardData, sizeof(m_cbZhongJiangCardData));
	ZeroMemory(m_cbZhongJiangGroup, sizeof(m_cbZhongJiangGroup));
	ZeroMemory(m_cbCurrScore, sizeof(m_cbCurrScore));
	ZeroMemory(m_cbDao, sizeof(m_cbDao));
	ZeroMemory(m_cbWanJiaTotalScore, sizeof(m_cbWanJiaTotalScore));
	ZeroMemory(m_cbWinCount, sizeof(m_cbWinCount));
	m_bFinish = false;
	m_playGameNum = 0;
	ZeroMemory(m_IGameScoureDetail, sizeof(m_IGameScoureDetail));
	m_WinPlayNum = 0;
}

//析构函数
TableFrameSinkZhiPai::~TableFrameSinkZhiPai(void)
{
	m_listOutCard.clear();
}

//接口查询
void * TableFrameSinkZhiPai::QueryInterface(const IID & Guid, DWORD dwQueryVer)
{
	if ((Guid == IID_ITableFrameSink) && (InterfaceVersionCompare(dwQueryVer, VER_ITableFrameSinkWhEgg/*VER_ITableFrameSinkZhiPai*/)))
		return static_cast<ITableFrameSink *>(this);
	QUERYINTERFACE(ITableUserAction, Guid, dwQueryVer);
	if ((Guid == IID_IUnknownEx) && (InterfaceVersionCompare(dwQueryVer, VER_IUnknownEx)))
		return static_cast<IUnknownEx *>(static_cast<ITableFrameSink *>(this));
	return NULL;
}

//初始化
bool TableFrameSinkZhiPai::Initialization(IUnknownEx * pIUnknownEx)
{
	//查询接口
	ASSERT(pIUnknownEx != NULL);
	m_pITableFrame = QUERY_OBJECT_PTR_INTERFACE(pIUnknownEx, ITableFrame);
	if (m_pITableFrame == NULL)
		return false;

	//获取参数
	m_pGameServiceOption = m_pITableFrame->GetGameServiceOption();
	ASSERT(m_pGameServiceOption != NULL);

	//开始模式
	m_pITableFrame->SetStartMode(START_MODE_FULL_READY);

	return true;
}

//复位桌子
VOID TableFrameSinkZhiPai::RepositionSink()
{
	//用户状态
	ZeroMemory(m_cbTrustee, sizeof(m_cbTrustee));
	ZeroMemory(m_cbTimeOutCount, sizeof(m_cbTimeOutCount));
	ZeroMemory(m_cbOffline, sizeof(m_cbOffline));

	//游戏回放
	m_bReplayRecordStart = false;

	//单局游戏标识
	//m_wBankerUser = INVALID_CHAIR;
	m_wCurrentUser = INVALID_CHAIR;
	m_wCurrentOperate = 0;
	//memset(&m_struGameMulriple, 0, sizeof(GameMulriple_T));
	ZeroMemory(m_lGameScore, sizeof(m_lGameScore));

	// 开局状态
	m_wMingStatus.clear();
	memset(&m_cbDoubleStatus, 0, sizeof(m_cbDoubleStatus));
	memset(&m_cbJiaoStatus, 0, sizeof(m_cbJiaoStatus));
	memset(&m_cbQiangStatus, 0, sizeof(m_cbQiangStatus));
	ZeroMemory(m_IsStatus, sizeof(m_IsStatus));

	//出牌信息
	for (BYTE i = 0; i < GAME_PLAYER; ++i)
		m_cbCardIndex[i].clear();
	ZeroMemory(m_cbResponse, sizeof(m_cbResponse));
	memset(&m_struOutCard, 0, sizeof(OutCard_T));
	memset(&m_cbOutCount, 0, sizeof(m_cbOutCount));

	//出牌提示
	m_cbHintNum = 0;
	m_cbCurrentHintNum = 0;
	ZeroMemory(m_cbHintCard, sizeof(m_cbHintCard));
	m_cbHuiTiCount = 0;
	//发牌信息
	m_cbLeftCardCount = 0;
	ZeroMemory(m_cbRepertoryCard, sizeof(m_cbRepertoryCard));
	//是否明牌
	ZeroMemory(m_Ming, sizeof(m_Ming));
	ZeroMemory(m_MingState, sizeof(m_MingState));
	m_Mings = false;

	//翻蹲变量初始化
	ZeroMemory(m_cbCardIndexFD, sizeof(m_cbCardIndexFD));
	ZeroMemory(m_cbZhongJiangCardData, sizeof(m_cbZhongJiangCardData));
	ZeroMemory(m_cbZhongJiangGroup, sizeof(m_cbZhongJiangGroup));
	ZeroMemory(m_cbCurrScore, sizeof(m_cbCurrScore));
	ZeroMemory(m_cbDao, sizeof(m_cbDao));
	//ZeroMemory(m_cbWinCount, sizeof(m_cbWinCount));
	m_bFinish = false;
	m_WinPlayNum = 0;
}

//删除桌子
void TableFrameSinkZhiPai::DeletePrivateTable(bool bSendState)
{
	tagScoreInfo ScoreInfoArray[GAME_PLAYER];
	ZeroMemory(&ScoreInfoArray, sizeof(ScoreInfoArray));

	WORD wChairCount = m_pITableFrame->GetChairCount();
	for (int i = 0; i < wChairCount; ++i)
	{
		IServerUserItem *pIUserItem = m_pITableFrame->GetTableUserItem(i);
		if (pIUserItem == NULL)
			continue;
		ScoreInfoArray[i].cbType = SCORE_TYPE_END;
		//ScoreInfoArray[i].lScore = m_lUserTmpScore[i] - TEMP_MAX_SCORE;			//记录临时分
		ScoreInfoArray[i].lScore = m_cbCurrScore[i];
	}
	m_pITableFrame->WriteTableScore(ScoreInfoArray, CountArray(ScoreInfoArray));

	ConcludeGame(GAME_STATUS_DELETE, bSendState);
	m_pITableFrame->DeletePrivateTableNow();
}

//回放记录相关
bool TableFrameSinkZhiPai::RepayRecordStart()
{
	TRACE("回放 RepayRecordStart \n");
	m_bReplayRecordStart = true;
	for (GameRecordPacket grp : m_UserReplayRecord)
	{
		delete[] grp.pData;
		grp.pData = nullptr;
	}
	m_UserReplayRecord.clear();
	m_UserReplayRecord.shrink_to_fit();
	return true;
}

bool TableFrameSinkZhiPai::RepayRecordEnd()
{
	TRACE("回放 RepayRecordEnd：m_bReplayRecordStart = %d \n", m_bReplayRecordStart);
	if (!m_bReplayRecordStart)
		return false;

	m_bReplayRecordStart = false;

	CMD_GR_ReplayRecordResp urr;
	ZeroMemory(&urr, sizeof(CMD_GR_ReplayRecordResp));

	urr.m_UUID = 0;
	urr.m_UserId = 0;
	urr.m_startTime = time(0);
	urr.m_endTime = time(0);
	urr.m_gameconfig = m_gameConfig;
	//urr.m_UserId = pIServerUserItem->GetUserID();

	for (int j = 0; j < m_cbPlayerNum; ++j)
	{
		IServerUserItem * pIServerUserItem = m_pITableFrame->GetTableUserItem(j);
		if ((pIServerUserItem == NULL) /*|| (pIServerUserItem->IsClientReady() == false)*/)
			continue;
		auto& chairInfo = urr.m_chairList[j];
		chairInfo.dwUserId = pIServerUserItem->GetUserID();
		chairInfo.wChairId = pIServerUserItem->GetChairID();
		lstrcpy(chairInfo.userName, pIServerUserItem->GetNickName());
		lstrcpy(chairInfo.headUrl, pIServerUserItem->GetUserInfo()->szHeadUrl);
	}
	urr.m_recordCount = m_UserReplayRecord.size();

	int GameRecordPacketSize = sizeof(GameRecordPacket) - sizeof(void*);//每条记录头长度
	int totalSize = sizeof(CMD_GR_ReplayRecordResp);//总记录头长度
	for (GameRecordPacket grp : m_UserReplayRecord)
		totalSize += (GameRecordPacketSize + grp.wSize);

	char* replyRecordData = new char[totalSize];
	ZeroMemory(replyRecordData, totalSize);

	CopyMemory(replyRecordData, &urr, sizeof(CMD_GR_ReplayRecordResp));
	int nOffset = sizeof(CMD_GR_ReplayRecordResp);


	for (GameRecordPacket &grp : m_UserReplayRecord)
	{
		CopyMemory(replyRecordData + nOffset, &grp, GameRecordPacketSize);
		nOffset += GameRecordPacketSize;
		CopyMemory(replyRecordData + nOffset, grp.pData, grp.wSize);
		nOffset += grp.wSize;
		delete[] grp.pData;
		grp.pData = NULL;
	}
	//m_UserReplayRecord.clear();
	//std::vector<GameRecordPacket>(m_UserReplayRecord).swap(m_UserReplayRecord);

	//FILE *fp = NULL;
	//fp = fopen("test.bin", "wb");
	//fwrite(replyRecordData, totalSize, 1, fp);
	//fclose(fp);

	m_pITableFrame->SaveReplayRecord(replyRecordData, totalSize);

	//delete replyRecordData;不能删除，已托管给SaveReplayRecord函数
	return true;
}

bool TableFrameSinkZhiPai::RepayRecord(WORD wChairID, WORD wSubCmdId, void* pData, WORD wSize)
{
	GameRecordPacket record;
	record.wSize = wSize;
	record.wChairID = wChairID;
	record.wSubCmdID = wSubCmdId;
	record.wMainCmdID = MDM_GF_GAME;
	record.pData = new char[wSize];
	CopyMemory(record.pData, pData, wSize);
	m_UserReplayRecord.push_back(record);

	//FILE *fp = NULL;
	//fp = fopen("testonebyone.bin", "ab");
	//fwrite(pData, wSize, 1, fp);
	//fclose(fp);

	return true;
}

//游戏开始
bool TableFrameSinkZhiPai::OnEventGameStart()
{
	m_wBankerUser = INVALID_CHAIR;
	m_pITableFrame->SetGameStatus(GS_MJ_FREE);

	m_gameConfig.wHadPlayCount++;
	m_playGameNum = m_gameConfig.wHadPlayCount;

	/*TCHAR szBuffer[128] = TEXT("");
	_sntprintf(szBuffer, CountArray(szBuffer), TEXT("游戏开始函数调用 %d 次"), m_playGameNum);
	CTraceService::TraceString(szBuffer, TraceLevel_Warning);*/

	//开始记录回放数据
	RepayRecordStart();
	
	if (1 == m_gameConfig.wHadPlayCount || m_wNextBankerUser == INVALID_CHAIR)
	{
		//确定庄家
		srand(time(0));
		m_wBankerUser = rand() % m_cbPlayerNum;
		if (m_bIsTwoPlayer && m_wBankerUser == 1)
		{
			m_wBankerUser = 0;
		}
	}
	else
	{
		//确定庄家
		m_wBankerUser = m_wNextBankerUser;
	}
	m_wNextBankerUser = INVALID_CHAIR;



	//洗牌
	WORD wRoomId = m_gameConfig.RoomId;
	if (m_cbCardNum == MAX_REPERTORY_FD)
	{
		BYTE CardData[] = {
			0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x01, 0x02, 		//黑桃
			0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x11, 0x12,		//红桃
			0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x21, 0x22,		//梅花
			0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3a, 0x3b, 0x3c, 0x3d, 0x31, 0x32,		//方块
			0x4e, 0x4f,																			//小大王

			0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x01, 0x02, 		//黑桃
			0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x11, 0x12,		//红桃
			0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x21, 0x22,		//梅花
			0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3a, 0x3b, 0x3c, 0x3d, 0x31, 0x32,		//方块
			0x4e, 0x4f,																			//小大王

			0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x01, 0x02, 		//黑桃
			0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x11, 0x12,		//红桃
			0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x21, 0x22,		//梅花
			0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3a, 0x3b, 0x3c, 0x3d, 0x31, 0x32,		//方块
		};
		m_cbLeftCardCount = RandCardData(CardData, wRoomId);

		//配牌处理
		if (setCardData(CardData))
			memcpy(m_cbRepertoryCard, CardData, m_cbCardNum*sizeof(BYTE));
		CardTool::OnWritePaiCardData(m_gameConfig.sPrivateTableID, m_gameConfig.wHadPlayCount, CardData, (int)MAX_REPERTORY_DDZ);
		CardTool::OnReadGameData(L"Table48.dat", (void*)CardData, (int)MAX_REPERTORY_DDZ);
	}
	

	//分发扑克
	for (BYTE i = 0; i < m_cbPlayerNum; i++)
	{
		if (m_bIsTwoPlayer&&i == 1) continue;
		m_cbLeftCardCount -= HANDCARD_NUM_FD;	//每一个玩家都发出去40张牌

		for (BYTE j = 0; j < HANDCARD_NUM_FD; j++)
		{
			m_cbCardIndexFD[i][j] = m_cbRepertoryCard[m_cbLeftCardCount + j];
		}

		std::sort(m_cbCardIndexFD[i], m_cbCardIndexFD[i] + HANDCARD_NUM_FD,
			[](BYTE a, BYTE b) 
		{
			int valueA = a & 0x0F;
			int valueB = b & 0x0F;

			if (a == 0x4f) valueA = 21;       
			else if (a == 0x4e) valueA = 20; 
			else if (valueA == 0x02) valueA = 19; 
			else if (valueA == 0x01) valueA = 18;

			if (b == 0x4f) valueB = 21;        
			else if (b == 0x4e) valueB = 20; 
			else if (valueB == 0x02) valueB = 19;
			else if (valueB == 0x01) valueB = 18;

			if (valueA != valueB)
			{
				return valueA > valueB;  
			}

			int suitA = (a & 0xF0) >> 4;
			int suitB = (b & 0xF0) >> 4;
			return suitA < suitB;
		});
	}


	std::vector<std::vector<CardAndColor_T>> TempMap(4, std::vector<CardAndColor_T>(16));

	Transformation(TempMap);

	if (m_gameConfig.wHadPlayCount == 1)
	{
		m_pITableFrame->SetGameTimer(10, 1000, 1, 0);
	}
	else
	{
		OnEventGameConclude(0, NULL, GER_NORMAL);
	}

	return true;
}

//洗牌、配牌
BYTE TableFrameSinkZhiPai::RandCardData(BYTE* CardData, WORD wRoomId)
{
	BYTE* cbCardData = m_cbRepertoryCard;
	BYTE* cbCardDataTemp = CardData;
	BYTE cbMaxCount = m_cbCardNum;

	//混乱扑克
	srand(time(0) * wRoomId); //随机种子由当前时间和房间ID生成
	BYTE cbRandCount = 0, cbPosition = 0;
	do
	{
		cbPosition = rand() % (cbMaxCount - cbRandCount);
		cbCardData[cbRandCount++] = cbCardDataTemp[cbPosition];
		cbCardDataTemp[cbPosition] = cbCardDataTemp[cbMaxCount - cbRandCount];
	} while (cbRandCount < cbMaxCount);
	cbRandCount = 0, cbPosition = 0;
	ZeroMemory(cbCardDataTemp, sizeof(cbCardDataTemp));
	CopyMemory(cbCardDataTemp, cbCardData, m_cbCardNum*sizeof(BYTE));
	ZeroMemory(cbCardData, sizeof(cbCardData));
	do//洗牌了两次
	{
		cbPosition = rand() % (cbMaxCount - cbRandCount);
		cbCardData[cbRandCount++] = cbCardDataTemp[cbPosition];
		cbCardDataTemp[cbPosition] = cbCardDataTemp[cbMaxCount - cbRandCount];
	} while (cbRandCount < cbMaxCount);
	return cbMaxCount;
}
bool TableFrameSinkZhiPai::setCardData(BYTE* CardData)
{
	ifstream in;
	string filename = "zuopai.dat";
	if (m_cbCardNum == MAX_REPERTORY_DDZ)
		filename = "zuopai54.dat";

	in.open(filename);
	if (!in.is_open())
	{
		return false;
		//ASSERT(false);
	}
	static BYTE TempCardData[MAX_REPERTORY_DDZ];
	ZeroMemory(TempCardData, sizeof(TempCardData));

	BYTE tempCount = 0;
	char ch[1];
	while (!in.eof())
		//for (BYTE i = 0; i < m_cbCardNum; ++i)
		//while (in.peek() != EOF)
	{
		in.read(ch, 1);
		if (ch[0] == 0x41) ch[0] = 0x1a; //特殊处理红桃10
		TempCardData[tempCount++] = ch[0];
	}

	in.close();
	for (BYTE i = 0; i < m_cbCardNum; i++)
	{
		ASSERT(i < m_cbCardNum);
		CardData[i] = TempCardData[m_cbCardNum - i - 1];
	}
	return true;
}

//游戏结束
bool TableFrameSinkZhiPai::OnEventGameConclude(WORD wChairID, IServerUserItem * pIServerUserItem, BYTE cbReason, bool bSendState)
{
	TRACE("游戏结束 wChairID = %d cbReason = %#X \n", wChairID, cbReason);
	bool bFinish = (m_gameConfig.wHadPlayCount >= m_gameConfig.wPlayCountRule) ? 1 : 0;
	bool bDelete = false;

	switch (cbReason)
	{
	case GER_DELETE_PRIVATE:
		bFinish = 1;
		bDelete = true;
		ConcludeGame(GS_MJ_FREE);
		DeletePrivateTable(bSendState);
		return true;

		//return true;
		//下坠
	case GER_NORMAL:		//常规结束
	{

		if (bSendState && cbReason == GER_NORMAL)
		{
			bSendState = true;
		}

		CMD_S_FanDun_GameEnd GameStart = { 0 };

		for (int i = 0; i <m_cbPlayerNum; i++)
		{
			if (m_bIsTwoPlayer && i == 1)continue;

			std::copy(m_cbCardIndexFD[i], m_cbCardIndexFD[i]+40,GameStart.cbCardData[i]);
			std::copy(m_cbZhongJiangCardData[i],m_cbZhongJiangCardData[i] + 40, GameStart.cbZhongJiangCardData[i]);
			std::copy(m_cbZhongJiangGroup[i], m_cbZhongJiangGroup[i]+20, GameStart.cbZhongJiangGroup[i]);
			GameStart.cbDao[i] = m_cbDao[i];
			GameStart.cbCurrScore[i]= m_cbCurrScore[i];
			GameStart.cbWanJiaTotalScore[i] = m_cbWanJiaTotalScore[i];
			GameStart.cbWinCount[i] = m_cbWinCount[i];
			GameStart.bFinish = bFinish;
			GameStart.playGameNum = m_playGameNum; 
		}
		std::copy(m_IGameScoureDetail, m_IGameScoureDetail + (4 * m_playGameNum), GameStart.IGameScoureDetail);

		RepayRecord(INVALID_CHAIR, SUB_S_GAME_END_FanDun, &GameStart, sizeof(GameStart));
		//发送结束信息
		m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_GAME_END_FanDun, &GameStart, sizeof(GameStart));
		m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_GAME_END_FanDun, &GameStart, sizeof(GameStart));

		tagScoreInfo ScoreInfoArray[GAME_PLAYER];
		ZeroMemory(&ScoreInfoArray, sizeof(ScoreInfoArray));
		for (WORD i = 0; i < m_cbPlayerNum; i++)
		{
			//if (bIsTwoPlayer && i == 1)continue;
			IServerUserItem *pUserItem = m_pITableFrame->GetTableUserItem(i);
			if (NULL == pUserItem) continue;

			BYTE ScoreKind;
			if (m_cbCurrScore[i] > 0L) ScoreKind = SCORE_TYPE_WIN;
			else if (m_cbCurrScore[i] < 0L) ScoreKind = SCORE_TYPE_LOSE;
			else ScoreKind = SCORE_TYPE_DRAW;

			ScoreInfoArray[i].lScore = m_cbCurrScore[i];
			ScoreInfoArray[i].cbType = ScoreKind;

			/*TCHAR szBuffer[128] = TEXT("");
			_sntprintf(szBuffer, CountArray(szBuffer), TEXT("这是第%d局，玩家%d 赢了 他的赢局为： %d"), m_playGameNum, i, m_cbWinCount[i]);
			CTraceService::TraceString(szBuffer, TraceLevel_Warning);*/
		}

		m_pITableFrame->WriteTableScore(ScoreInfoArray, CountArray(ScoreInfoArray));

		ConcludeGame(GS_MJ_FREE);
		
		/*if (m_playGameNum < m_gameConfig.wPlayCountRule)
		{
			if (m_bIsTwoPlayer)
			{
				m_pITableFrame->SetGameTimer(11, 11000, 1, 0);
			}
			else
			{
				if (m_cbPlayerNum == 3)
				{
					m_pITableFrame->SetGameTimer(11, 12000, 1, 0);
				}
				else if (m_cbPlayerNum == 4)
				{
					m_pITableFrame->SetGameTimer(11, 13000, 1, 0);
				}
			}
		}
*/
		if (bFinish)
		{
			DeletePrivateTable(true);
		}
		return true;
	}
	case GER_DISMISS:		//游戏解散
	{


		CMD_S_FanDun_GameEnd GameStart = { 0 };

		for (int i = 0; i <m_cbPlayerNum; i++)
		{
			if (m_bIsTwoPlayer && i == 1)continue;

			std::copy(m_cbCardIndexFD[i], m_cbCardIndexFD[i] + 40, GameStart.cbCardData[i]);
			std::copy(m_cbZhongJiangCardData[i], m_cbZhongJiangCardData[i] + 40, GameStart.cbZhongJiangCardData[i]);
			std::copy(m_cbZhongJiangGroup[i], m_cbZhongJiangGroup[i] + 20, GameStart.cbZhongJiangGroup[i]);
			GameStart.cbDao[i] = m_cbDao[i];
			GameStart.cbCurrScore[i] = m_cbCurrScore[i];
			GameStart.cbWanJiaTotalScore[i] = m_cbWanJiaTotalScore[i];
			GameStart.cbWinCount[i] = m_cbWinCount[i];
			GameStart.bFinish = bFinish;
			GameStart.playGameNum = m_playGameNum;
		}
		std::copy(m_IGameScoureDetail, m_IGameScoureDetail + (4 * m_playGameNum), GameStart.IGameScoureDetail);

		//CMD_S_GameEnd_DDZ GameEnd = { 0 };
		//GameEnd.cbEndType = 3;
		////统计积分、倍数、玩家牌值
		//int nMutualMulriple = MutualMulriple();
		//for (WORD i = 0; i < m_cbPlayerNum; i++)
		//{
		//	m_lGameTatolScore[i] += m_lGameScore[i];
		//	GameEnd.nWanJiaScore[i] = m_lGameScore[i];
		//	GameEnd.cbWanJiaTotalScore[i] = m_lGameTatolScore[i];
		//	GameEnd.cbVictories[i] = m_cbVictories[i];
		//	TRACE("积分变换 wChairID = %d m_lGameScore = %d \n", i, m_lGameScore[i]);
		//	GameEnd.nMulriple[i] = PersonMulriple(i, nMutualMulriple);
		//	SwitchCardData(m_cbCardIndex[i], GameEnd.cbCardData[i]);
		//}
		//GameEnd.playGameNum = m_gameConfig.wHadPlayCount;
		//GameEnd.bFinish = 1;
		//for (BYTE i = 0; i < m_cbPlayerNum; i++)
		//	m_HuPaiLiuShui[(m_gameConfig.wHadPlayCount - 1) * 3 + i] = m_lGameScore[i];
		//CopyMemory(GameEnd.lGameScoreDetail, m_HuPaiLiuShui, sizeof(m_HuPaiLiuShui));//游戏流水，10…………
		//RepayRecord(INVALID_CHAIR, SUB_S_GAME_END_DDZ, &GameEnd, sizeof(GameEnd));
		////发送结束信息
		//m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_GAME_END_DDZ, &GameEnd, sizeof(GameEnd));
		//m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_GAME_END_DDZ, &GameEnd, sizeof(GameEnd));
		//if (m_pITableFrame->GetGameStatus() == GS_MJ_FREE)
		//{
		//	DeletePrivateTable(true);
		//	return true;
		//}
		
		//写入积分
		if (m_pITableFrame->GetGameStatus() == GS_MJ_FREE)
		{
			DeletePrivateTable(true);
			return true;
		}
		tagScoreInfo ScoreInfoArray[GAME_PLAYER];
		ZeroMemory(&ScoreInfoArray, sizeof(ScoreInfoArray));
		for (WORD i = 0; i < m_cbPlayerNum; i++)
		{
			IServerUserItem *pUserItem = m_pITableFrame->GetTableUserItem(i);
			if (NULL == pUserItem) continue;

			BYTE ScoreKind;
			if (m_cbCurrScore[i] > 0L) ScoreKind = SCORE_TYPE_WIN;
			else if (m_cbCurrScore[i] < 0L) ScoreKind = SCORE_TYPE_LOSE;
			else ScoreKind = SCORE_TYPE_DRAW;

			ScoreInfoArray[i].lScore = m_cbCurrScore[i];
			ScoreInfoArray[i].cbType = ScoreKind;
		}
		m_pITableFrame->WriteTableScore(ScoreInfoArray, CountArray(ScoreInfoArray));
		
		ConcludeGame(GS_MJ_FREE);
		DeletePrivateTable(true);
		return true;
	}
	case GER_NETWORK_ERROR:		//网络错误
	case GER_USER_LEAVE:		//用户强退
	{
		DWORD dwUserID = pIServerUserItem->GetUserID();
		m_cbOffline[dwUserID] = 1;
		return true;

	}
	}

	//错误断言
	ASSERT(FALSE);
	return false;
}

//发送场景duanxian
bool TableFrameSinkZhiPai::OnEventSendGameScene(WORD wChiarID, IServerUserItem * pIServerUserItem, BYTE cbGameStatus, bool bSendSecret)
{
	if (cbGameStatus == GS_MJ_FREE) //空闲状态
	{
		TRACE("发送场景 wChairID = %d 空闲状态 \n", wChiarID);

		//发送场景
		/*CMD_S_StatusFree_DDZ StatusFree = { 0 };
		CopyMemory(&StatusFree.gameConfig, &m_gameConfig, sizeof(CMD_S_GameConfig));
		StatusFree.gameConfig.IsOwner = m_pITableFrame->GetPrivateTableOwnerID() == pIServerUserItem->GetUserID() ? 1 : 0;
		CopyMemory(StatusFree.lUserTmpScore, m_lGameTatolScore, sizeof(m_lGameTatolScore));
		StatusFree.cbUserStatus = pIServerUserItem->GetUserInfo()->cbUserStatus;
		StatusFree.IsStatus = m_IsStatus[wChiarID];
		return m_pITableFrame->SendGameScene(pIServerUserItem, &StatusFree, sizeof(StatusFree));*/

		//变量定义
		CMD_S_FanDun_StatusFree StatusFree;
		memset(&StatusFree, 0, sizeof(StatusFree));

		//游戏房主基础配置
		CopyMemory(&StatusFree.gameConfig, &m_gameConfig, sizeof(CMD_S_GameConfig));

		for (int i = 0; i < m_cbPlayerNum; i++)
		{
			StatusFree.lUserTmpScore[i] = (INT)m_cbWanJiaTotalScore[i];
		}

		StatusFree.gameConfig.IsOwner = m_pITableFrame->GetPrivateTableOwnerID() == pIServerUserItem->GetUserID() ? 1 : 0;
		//构造数据
		StatusFree.UserStat = pIServerUserItem->GetUserInfo()->cbUserStatus;

		//发送场景
		return m_pITableFrame->SendGameScene(pIServerUserItem, &StatusFree, sizeof(StatusFree));
	}
	else if (cbGameStatus == GS_MJ_PLAY) //游戏状态
	{
		CMD_S_StatusPlay_DDZ StatusPlay = { 0 };
		StatusPlay.gameConfig.IsOwner = m_pITableFrame->GetPrivateTableOwnerID() == pIServerUserItem->GetUserID() ? 1 : 0;
		CopyMemory(&StatusPlay.gameConfig, &m_gameConfig, sizeof(CMD_S_GameConfig));
		CopyMemory(StatusPlay.lUserTmpScore, m_lGameTatolScore, sizeof(m_lGameTatolScore));
		if (m_gameConfig.wHadPlayCount == 1)
		{
			for (BYTE i = 0; i < m_cbPlayerNum; i++)
			{
				if (m_Ming[i] == 0)//表示游戏还没开始，处于选炮阶段
				{
					StatusPlay.m_Ming[i] = 255;
				}
			}
			for (BYTE i = 0; i < m_cbPlayerNum; i++)
			{
				if (m_Ming[i] == 0)//表示游戏还没开始，处于选炮阶段
				{
					return m_pITableFrame->SendGameScene(pIServerUserItem, &StatusPlay, sizeof(CMD_S_StatusPlay_DDZ));
				}
				else
				{
					StatusPlay.m_Ming[i] = 0;
				}
			}
		}
		//剩余时间
		GetLocalTime(&m_sysEndTime);
		//int nTime = m_sysEndTime.wSecond - m_sysStartTime.wSecond;
		//while (nTime < 0)
		//	nTime += 60;
		int nTime = (m_sysEndTime.wSecond - m_sysStartTime.wSecond) + (m_sysEndTime.wMinute - m_sysStartTime.wMinute) * 60 + (m_sysEndTime.wHour - m_sysStartTime.wHour) * 3600;

		switch (m_nGameStatus)
		{
		case GAME_STATUS_NOTSTART_T:  //未开始
			break;
		case GAME_STATUS_DEALING_T:  //发牌中
		{
			TRACE("发送场景 wChairID = %d 发牌中 \n", wChiarID);

			//发送场景
			StatusPlay.wBankerUser = INVALID_CHAIR;
			StatusPlay.wCurrentUser = INVALID_CHAIR;
			StatusPlay.cbLeftOptTime = GAME_TIMESELECT - nTime;
			//if (StatusPlay.cbLeftOptTime > GAME_TIMESELECT) StatusPlay.cbLeftOptTime = 0;
			if (nTime > GAME_TIMESELECT) StatusPlay.cbLeftOptTime = 0;
			StatusPlay.cbGameStatus = GAME_STATUS_DEALING_T;
			StatusPlay.cbOperateType = OPERATE_MASK_SHOW;
			for (BYTE i = 0; i < m_wMingStatus.size(); i++)
			{
				if (m_wMingStatus[i] == wChiarID)
				{
					StatusPlay.cbOperateType = OPERATE_MASK_NULL;
					break;
				}
			}
			StatusPlay.nMulriple = MutualMulriple();
			break;
		}
		case GAME_STATUS_CALLING_T: //叫地主
		{
			TRACE("发送场景 wChairID = %d 叫地主 \n", wChiarID);

			//发送场景
			StatusPlay.wBankerUser = INVALID_CHAIR;
			StatusPlay.wCurrentUser = m_wCurrentUser;
			StatusPlay.cbLeftOptTime = GAME_TIMEOPERATE - nTime;
			StatusPlay.cbGameStatus = GAME_STATUS_CALLING_T;
			//if (StatusPlay.cbLeftOptTime > GAME_TIMEOPERATE) StatusPlay.cbLeftOptTime = 0;
			if (nTime > GAME_TIMEOPERATE) StatusPlay.cbLeftOptTime = 0;
			for (BYTE i = 0; i < m_cbPlayerNum; i++)
				StatusPlay.cbOtherOperate[i] = m_cbJiaoStatus[i];
			StatusPlay.nMulriple = MutualMulriple();
			break;
		}
		case GAME_STATUS_VLEING_T: //抢地主
		{
			TRACE("发送场景 wChairID = %d 抢地主 \n", wChiarID);

			//发送场景
			StatusPlay.wBankerUser = INVALID_CHAIR;
			StatusPlay.wCurrentUser = m_wCurrentUser;
			StatusPlay.cbLeftOptTime = GAME_TIMEOPERATE - nTime;
			StatusPlay.cbGameStatus = GAME_STATUS_VLEING_T;
			//if (StatusPlay.cbLeftOptTime > GAME_TIMEOPERATE) StatusPlay.cbLeftOptTime = 0;
			if (nTime > GAME_TIMEOPERATE) StatusPlay.cbLeftOptTime = 0;
			for (BYTE i = 0; i < m_cbPlayerNum; i++)
			{
				if (m_cbQiangStatus[i] == 0)
					StatusPlay.cbOtherOperate[i] = m_cbJiaoStatus[i] + 3;
				else
					StatusPlay.cbOtherOperate[i] = m_cbQiangStatus[i];
			}
			if (m_wCurrentUser == wChiarID)
				StatusPlay.cbOtherOperate[wChiarID] = m_cbQiangStatus[wChiarID];
			StatusPlay.nMulriple = MutualMulriple();
			break;
		}
		case GAME_STATUS_SHOWING_T: //起底牌
		{
			TRACE("发送场景 wChairID = %d 起底牌 \n", wChiarID);

			//发送场景
			StatusPlay.wBankerUser = INVALID_CHAIR;
			StatusPlay.wCurrentUser = INVALID_CHAIR;
			StatusPlay.cbLeftOptTime = 1 - nTime;
			StatusPlay.cbGameStatus = GAME_STATUS_SHOWING_T;
			//if (StatusPlay.cbLeftOptTime > 1) StatusPlay.cbLeftOptTime = 0;
			if (nTime > 1) StatusPlay.cbLeftOptTime = 0;
			for (BYTE i = 0; i < BOTTOMCARD_NUM; i++)
				StatusPlay.cbBottomCard[i] = m_cbRepertoryCard[i];
			StatusPlay.cbBottomMulriple = m_struGameMulriple.cbDiPaiMulriple;
			StatusPlay.cbBottomCardType = m_struGameMulriple.cbBottomCardType;
			StatusPlay.nMulriple = PersonMulriple(wChiarID, MutualMulriple());
			break;
		}
		case GAME_STATUS_DOUBLEING_T: //加倍阶段
		{
			TRACE("发送场景 wChairID = %d 加倍阶段 \n", wChiarID);

			//发送场景
			StatusPlay.wBankerUser = m_wBankerUser;
			StatusPlay.wCurrentUser = INVALID_CHAIR;
			StatusPlay.cbLeftOptTime = GAME_TIMESELECT - nTime;
			StatusPlay.cbGameStatus = GAME_STATUS_DOUBLEING_T;
			//if (nTime > GAME_TIMESELECT) StatusPlay.cbLeftOptTime = 0;
			if (StatusPlay.cbLeftOptTime > GAME_TIMESELECT) StatusPlay.cbLeftOptTime = 0;
			for (BYTE i = 0; i < BOTTOMCARD_NUM; i++)
				StatusPlay.cbBottomCard[i] = m_cbRepertoryCard[i];
			StatusPlay.cbBottomMulriple = m_struGameMulriple.cbDiPaiMulriple;
			StatusPlay.cbBottomCardType = m_struGameMulriple.cbBottomCardType;
			if (m_cbDoubleStatus[wChiarID] == 0)
			{
				if (GetDoubleType(wChiarID))
					StatusPlay.cbOtherOperate[wChiarID] = 0;
				else
					StatusPlay.cbOtherOperate[wChiarID] = 3;
			}
			else
				StatusPlay.cbOtherOperate[wChiarID] = m_cbDoubleStatus[wChiarID];
			for (BYTE i = 0; i < m_cbPlayerNum; i++)
			{
				if (i == wChiarID) continue;
				StatusPlay.cbOtherOperate[i] = m_cbDoubleStatus[i];
			}
			StatusPlay.nMulriple = PersonMulriple(wChiarID, MutualMulriple());
			TRACE("加倍状态 %#X %#X %#X \n", StatusPlay.cbOtherOperate[0], StatusPlay.cbOtherOperate[1], StatusPlay.cbOtherOperate[2]);
			break;
		}
		case GAME_STATUS_PLAYING_T: //游戏中
		{
			TRACE("发送场景 wChairID = %d 游戏中 \n", wChiarID);

			//发送场景
			StatusPlay.wBankerUser = m_wBankerUser;
			StatusPlay.wCurrentUser = m_wCurrentUser;
			if (m_wCurrentOperate & OPERATE_MASK_NOOUT)
			{
				StatusPlay.cbLeftOptTime = GAME_TIMEOPERATE - nTime;
				//if (StatusPlay.cbLeftOptTime > GAME_TIMEOPERATE) StatusPlay.cbLeftOptTime = 0;
				if (nTime > GAME_TIMEOPERATE) StatusPlay.cbLeftOptTime = 0;
			}
			else
			{
				StatusPlay.cbLeftOptTime = GAME_TIMEOUT - nTime;
				//if (StatusPlay.cbLeftOptTime > GAME_TIMEOUT) StatusPlay.cbLeftOptTime = 0;
				if (nTime > GAME_TIMEOUT) StatusPlay.cbLeftOptTime = 0;
			}
			StatusPlay.cbGameStatus = GAME_STATUS_PLAYING_T;
			for (BYTE i = 0; i < BOTTOMCARD_NUM; i++)
				StatusPlay.cbBottomCard[i] = m_cbRepertoryCard[i];
			StatusPlay.cbBottomMulriple = m_struGameMulriple.cbDiPaiMulriple;
			StatusPlay.cbBottomCardType = m_struGameMulriple.cbBottomCardType;
			if (m_wCurrentUser == wChiarID)
				StatusPlay.cbOperateType = m_wCurrentOperate;
			BYTE tmpUser = wChiarID;
			for (BYTE i = 0; i < m_cbPlayerNum; i++)
			{
				tmpUser = (tmpUser + 2) % m_cbPlayerNum;
				if (tmpUser == wChiarID && wChiarID == m_wCurrentUser)
					continue;
				if (m_cbResponse[tmpUser] == 1)
					StatusPlay.cbOtherOperate[tmpUser] = OPERATE_MASK_PASS;
				else if (m_cbResponse[tmpUser] == 2)
				{
					StatusPlay.cbCardType = m_struOutCard.cbOutCardType;
					StatusPlay.cbOtherOperate[tmpUser] = OPERATE_MASK_OUT;
					std::list<OutCard_T>::reverse_iterator rIt;
					for (rIt = m_listOutCard.rbegin(); rIt != m_listOutCard.rend(); rIt++)
					{
						if (rIt->wOutCardUser == tmpUser)
						{
							memcpy(StatusPlay.cbOutCardData[tmpUser], rIt->cbOutCardData, MAX_HANDCARD_NUM*sizeof(BYTE));
							break;
						}
					}
				}
			}
			StatusPlay.nMulriple = PersonMulriple(wChiarID, MutualMulriple());
			TRACE("上家出牌类型 %d \n", StatusPlay.cbCardType);
			break;
		}
		default:
			break;
		}

		//扑克数目、玩家手牌、个人倍数
		for (BYTE i = 0; i < m_cbPlayerNum; i++)
		{
			StatusPlay.cbTrusteeStatus[i] = m_cbTrustee[i];
			StatusPlay.cbCardCount[i] = m_cbCardIndex[i].size();
		}
		for (BYTE j = 0; j < m_wMingStatus.size(); j++)
		{
			BYTE tmp = m_wMingStatus[j];
			StatusPlay.cbMingPlayer[tmp] = 1;
			SwitchCardData(m_cbCardIndex[tmp], StatusPlay.cbCardData[tmp]);
		}
		for (BYTE i = 0; i < m_cbPlayerNum; i++)
		{
			if (m_MingState[i] == 1)
			{
				StatusPlay.cbMingPlayer[i] = 1;
				SwitchCardData(m_cbCardIndex[i], StatusPlay.cbCardData[i]);
			}
		}
		SwitchCardData(m_cbCardIndex[wChiarID], StatusPlay.cbCardData[wChiarID]);
		return m_pITableFrame->SendGameScene(pIServerUserItem, &StatusPlay, sizeof(StatusPlay));
	}

	return true;
}

//定时器事件
bool TableFrameSinkZhiPai::OnTimerMessage(DWORD wTimerID, WPARAM wBindParam)
{
	switch (wTimerID)
	{
	case 10:   //叫地主定时
	{
		m_pITableFrame->KillGameTimer(10);		//翻吨延迟
		OnEventGameConclude(0, NULL, GER_NORMAL);
		////叫地主通知
		//CMD_S_CallLandlord CallLandlord = { 0 };
		//if (m_wMingStatus.size() > 0)
		//	CallLandlord.cbCallUser = m_wMingStatus[0];
		//else
		//	CallLandlord.cbCallUser = rand() % 3;
		//CallLandlord.cbOptTime = GAME_TIMEOPERATE;
		//m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_CALLLANDLORD_DDZ, &CallLandlord, sizeof(CallLandlord));//发送数据

		//TRACE("叫地主定时 首叫玩家：%d \n", CallLandlord.cbCallUser);
		//// 发牌结束，进入叫地主阶段
		//m_nGameStatus = GAME_STATUS_CALLING_T;
		//m_wCurrentUser = CallLandlord.cbCallUser;

		////检测断线、托管
		////if (m_cbOffline[m_wCurrentUser])
		////{
		////	m_pITableFrame->SetGameTimer(17, 1000, -1, m_wCurrentUser);
		////	return true;
		////}
		//if (m_cbTrustee[m_wCurrentUser])
		//{
		//	m_pITableFrame->SetGameTimer(18, 1000, -1, m_wCurrentUser);
		//	return true;
		//}

		////m_pITableFrame->SetGameTimer(13, 10300, -1, m_wCurrentUser);
		GetLocalTime(&m_sysStartTime);
		return true;
	}
	case 11:	//加倍定时
	{
		m_pITableFrame->KillGameTimer(11);
		RepositionSink();
		OnEventGameStart();
		


		//TRACE("加倍定时 \n");

		//加倍通知
		//CMD_S_Double Double = { 0 };
		//Double.cbOptTime = GAME_TIMESELECT;
		//for (BYTE i = 0; i < GAME_PLAY; i++)
		//{
		//	Double.wDoubleType = GetDoubleType(i);
		//	m_pITableFrame->SendTableData(i, SUB_S_DOUBLE_DDZ, &Double, sizeof(Double));//发送数据
		//}

		//// 进入加倍阶段
		//m_nGameStatus = GAME_STATUS_DOUBLEING_T;

		//for (BYTE i = 0; i < GAME_PLAY; i++)
		//{
		//	//检测断线、托管
		//	//if (m_cbOffline[i])
		//	//	TrusteeOperate(i);
		//	if (m_cbTrustee[i])
		//	{
		//		//m_pITableFrame->SetGameTimer(18, 1000, -1, i);
		//		//continue;
		//		TrusteeOperate(i);
		//	}
		//}

		////m_pITableFrame->SetGameTimer(15, 5300, -1, 0);
		GetLocalTime(&m_sysStartTime);
		return true;
	}
	case 12:	//结束定时
	{
		//m_pITableFrame->KillGameTimer(12);
		//WORD wChairId = (WORD)wBindParam;
		//TRACE("结束定时 胜利玩家：%d \n", wChairId);

		////积分变换
		//CalculateScore(wChairId);
		//// 游戏结束
		//OnEventGameConclude(wChairId, NULL, GER_NORMAL);
		//m_nGameStatus = GAME_STATUS_NOTSTART_T;
		return true;
	}
	case 13:	//叫地主超时
	{
		m_pITableFrame->KillGameTimer(13);
		WORD wChairId = (WORD)wBindParam;
		m_cbJiaoStatus[wChairId] = 1;
		TRACE("叫地主超时 超时玩家：%d \n", wChairId);

		//叫地主广播
		CMD_S_CallLandlord_Broadcast CallLandlordBroadcast;
		CallLandlordBroadcast.cbCallUser = wChairId;
		CallLandlordBroadcast.cbCallStatus = m_cbJiaoStatus[wChairId];
		m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_CALLLANDLORD_BROADCAST_DDZ, &CallLandlordBroadcast, sizeof(CallLandlordBroadcast));
		m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_CALLLANDLORD_BROADCAST_DDZ, &CallLandlordBroadcast, sizeof(CallLandlordBroadcast));
		RepayRecord(INVALID_CHAIR, SUB_S_CALLLANDLORD_BROADCAST_DDZ, &CallLandlordBroadcast, sizeof(CallLandlordBroadcast));

		return NextCallLord(wChairId);
	}
	case 14:	//抢地主超时
	{
		m_pITableFrame->KillGameTimer(14);
		WORD wChairId = (WORD)wBindParam;
		m_cbQiangStatus[wChairId] = 1;
		TRACE("抢地主超时 超时玩家：%d \n", wChairId);

		//抢地主广播
		CMD_S_VieLandlord_Broadcast VieLandlordBroadcast;
		VieLandlordBroadcast.cbVieUser = wChairId;
		VieLandlordBroadcast.cbVieStatus = m_cbQiangStatus[wChairId];
		VieLandlordBroadcast.nMulriple = MutualMulriple();
		for (BYTE i = 0; i < GAME_PLAY; i++)
			m_pITableFrame->SendTableData(i, SUB_S_VIELANDLORD_BROADCAST_DDZ, &VieLandlordBroadcast, sizeof(VieLandlordBroadcast));
		m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_VIELANDLORD_BROADCAST_DDZ, &VieLandlordBroadcast, sizeof(VieLandlordBroadcast));
		RepayRecord(INVALID_CHAIR, SUB_S_VIELANDLORD_BROADCAST_DDZ, &VieLandlordBroadcast, sizeof(VieLandlordBroadcast));

		return NextVieLord(wChairId);
	}
	case 15:	//加倍超时
	{
		m_pITableFrame->KillGameTimer(15);
		TRACE("加倍超时 \n");

		for (BYTE i = 0; i < GAME_PLAY; i++)
		{
			if (m_cbDoubleStatus[i] == 0)
			{
				m_cbDoubleStatus[i] = 1;
				m_struGameMulriple.cbMulriple[i] = 1;

				//加倍广播
				CMD_S_Double_Broadcast DoubleBroadcast;
				DoubleBroadcast.wDoubleUser = i;
				DoubleBroadcast.cbDoubleStatus = 1;
				int nMutualMulriple = MutualMulriple();
				for (BYTE j = 0; j < GAME_PLAY; j++)
				{
					DoubleBroadcast.nMulriple = PersonMulriple(j, nMutualMulriple);
					m_pITableFrame->SendTableData(j, SUB_S_DOUBLE_BROADCAST_DDZ, &DoubleBroadcast, sizeof(DoubleBroadcast));
				}
				m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_DOUBLE_BROADCAST_DDZ, &DoubleBroadcast, sizeof(DoubleBroadcast));
				RepayRecord(INVALID_CHAIR, SUB_S_DOUBLE_BROADCAST_DDZ, &DoubleBroadcast, sizeof(DoubleBroadcast));
			}
		}

		return LordOperate();
	}
	case 16:	//操作超时
	{
		m_pITableFrame->KillGameTimer(16);
		WORD wChairId = (WORD)wBindParam;
		TRACE("操作超时 超时玩家：%d \n", wChairId);

		//连续两次超时触发托管
		m_cbTimeOutCount[wChairId]++;
		if (m_cbTimeOutCount[wChairId] == 2)
		{
			m_cbTrustee[wChairId] = 1;
			m_cbTimeOutCount[wChairId] = 0;
			//托管广播
			CMD_S_Trustee_DDZ Trustee = { 0 };
			Trustee.cbTrustee = 1;
			Trustee.wChairID = wChairId;
			RepayRecord(INVALID_CHAIR, SUB_S_TRUSTEE_DDZ, &Trustee, sizeof(Trustee));
			m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_TRUSTEE_DDZ, &Trustee, sizeof(Trustee));
			m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_TRUSTEE_DDZ, &Trustee, sizeof(Trustee));
		}

		if (BeOutCardFree(wChairId))
			return TrusteeOut(wChairId);
		else //超时不出
		{
			//出牌广播
			m_cbResponse[wChairId] = 1;
			CMD_S_Out_Broadcast OutCard_T = { 0 };
			OutCard_T.wOutCardUser = wChairId;
			OutCard_T.cbOperateType = OPERATE_MASK_PASS;
			OutCard_T.cbIsTrusteeOut = 1;
			OutCard_T.cbLeftCount = m_cbCardIndex[wChairId].size();
			int nMutualMulriple = MutualMulriple();
			for (BYTE i = 0; i < GAME_PLAY; i++)
			{
				OutCard_T.nMulriple = PersonMulriple(i, nMutualMulriple);
				m_pITableFrame->SendTableData(i, SUB_S_OUT_BROADCAST_DDZ, &OutCard_T, sizeof(OutCard_T));
			}
			m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_OUT_BROADCAST_DDZ, &OutCard_T, sizeof(OutCard_T));
			RepayRecord(INVALID_CHAIR, SUB_S_OUT_BROADCAST_DDZ, &OutCard_T, sizeof(OutCard_T));

			return NextOperate(wChairId);
		}
	}
	case 17:	//断线操作定时
	{
		m_pITableFrame->KillGameTimer(17);
		WORD wChairId = (WORD)wBindParam;
		return TrusteeOperate(wChairId);
	}
	case 18:	//托管操作定时
	{
		m_pITableFrame->KillGameTimer(18);
		WORD wChairId = (WORD)wBindParam;
		if (m_nGameStatus == GAME_STATUS_PLAYING_T)
			return TrusteeOut(wChairId);
		else
			return TrusteeOperate(wChairId);
	}
	default:
		break;
	}
	return false;
}

//游戏消息处理
void TableFrameSinkZhiPai::SetGameConfig(VOID * pDataBuffer, WORD wDataSize, std::wstring sPrivateRoomId)
{
	TRACE("游戏配置设置 \n");
	memset(&m_gameConfig, 0, sizeof(CMD_S_GameConfig));
	tagGameConfig* ppConfig = (tagGameConfig*)pDataBuffer;
	m_gameConfig.wSubGameID = ppConfig->wSubGameID;
	m_gameConfig.wDiScore = ppConfig->wPlayRule;
	m_gameConfig.wFanFei = ppConfig->wMaxFanRule;
	m_gameConfig.wIpLimit = ppConfig->wMaxScore;
	m_gameConfig.wPlayCountRule = ppConfig->wPlayCountRule;
	m_gameConfig.RoomId = ppConfig->wHadPlayCount;
	m_gameConfig.wHadPlayCount = 0;
	lstrcpy(m_gameConfig.sPrivateTableID, sPrivateRoomId.c_str());
	m_gameConfig.winChoice = ppConfig->bDuoLai; // 固定分，叫分
	m_gameConfig.playNum = ppConfig->tmp1; //细分玩法
	//m_gameConfig.playNum = ppConfig->tmp1;		//封顶值
	//m_gameConfig.playNum = 3;//ppConfig->tmp2;	//斗地主人数  
	//m_cbPlayerNum = m_gameConfig.wSubGameID == 14 ? GAME_PLAY : m_gameConfig.playNum;
	//m_wFengding = m_gameConfig.wSubGameID == 14 ? m_gameConfig.winChoice : m_gameConfig.playNum;
	//m_cbCardNum = m_gameConfig.wSubGameID == 14 ? MAX_REPERTORY_DDZ : MAX_REPERTORY_LAIZIDDZ;
	m_cbCardNum = MAX_REPERTORY_FD;
	//TRACE("底分 %d 封顶 %d\n", m_gameConfig.wDiScore, m_gameConfig.winChoice);

	//ASSERT(m_gameConfig.wSubGameID >= 0 && m_gameConfig.wSubGameID < MahJongType::count);
	m_bIsTwoPlayer = false;
	if (m_gameConfig.playNum == 2)
	{
		m_cbPlayerNum = GAME_PLAYER_3;
		m_pITableFrame->SetStartMode(START_MODE_ALL_READY);
		m_pITableFrame->SetChairCount(GAME_PLAYER_3);
		m_bIsTwoPlayer = true;
	}
	else
	{
		m_cbPlayerNum = m_gameConfig.playNum;
		m_pITableFrame->SetChairCount(m_cbPlayerNum);
	}

	m_pITableFrame->SetChairCount(m_cbPlayerNum);
}

//游戏消息处理
bool TableFrameSinkZhiPai::OnGameMessage(WORD wSubCmdID, VOID* pDataBuffer, WORD wDataSize, IServerUserItem * pIServerUserItem)
{
	//用户效验
	//if (pIServerUserItem->GetUserStatus() != US_PLAYING)
	//	return true;
	WORD wChairId = pIServerUserItem->GetChairID();
	//if (wSubCmdID != SUB_C_TRUSTEE && m_cbTrustee[wChairId])
	//	return false;

	switch (wSubCmdID)
	{
	case SUB_C_MING_CALLBACK_DDZ:		//明牌回调
	{
		//效验消息
		ASSERT(wDataSize == sizeof(CMD_C_MING_CALLBACK));
		if (wDataSize != sizeof(CMD_C_MING_CALLBACK))
			return false;

		//消息处理
		CMD_C_MING_CALLBACK* pMingCallback = (CMD_C_MING_CALLBACK *)pDataBuffer;
		bool ret = OnUserShowCard(wChairId, pMingCallback);
		return ret;
	}
	case SUB_C_CALL_CALLBACK_DDZ:		//叫地主回调
	{
		//效验消息
		ASSERT(wDataSize == sizeof(CMD_C_CALL_CALLBACK));
		if (wDataSize != sizeof(CMD_C_CALL_CALLBACK))
			return false;

		//消息处理
		CMD_C_CALL_CALLBACK * pCallCallback = (CMD_C_CALL_CALLBACK *)pDataBuffer;
		bool ret = OnUserCallLord(wChairId, pCallCallback);
		return ret;
	}
	case SUB_C_VIE_CALLBACK_DDZ:		//抢地主回调
	{
		//效验消息
		ASSERT(wDataSize == sizeof(CMD_C_VIE_CALLBACK));
		if (wDataSize != sizeof(CMD_C_VIE_CALLBACK))
			return false;

		//消息处理
		CMD_C_VIE_CALLBACK * pVieCallback = (CMD_C_VIE_CALLBACK *)pDataBuffer;
		bool ret = OnUserVieLord(wChairId, pVieCallback);
		return ret;
	}
	case SUB_C_DOUBLE_CALLBACK_DDZ:		//加倍回调
	{
		//效验消息
		ASSERT(wDataSize == sizeof(CMD_C_DOUBLE_CALLBACK));
		if (wDataSize != sizeof(CMD_C_DOUBLE_CALLBACK))
			return false;

		//消息处理
		CMD_C_DOUBLE_CALLBACK * pDoubleCallback = (CMD_C_DOUBLE_CALLBACK *)pDataBuffer;
		bool ret = OnUserDouble(wChairId, pDoubleCallback);
		return ret;
	}
	case SUB_C_OPERATE_CALLBACK_DDZ:   //操作回调
	{
		//效验消息
		ASSERT(wDataSize == sizeof(CMD_C_OPERATE_CALLBACK_DDZ));
		if (wDataSize != sizeof(CMD_C_OPERATE_CALLBACK_DDZ))
			return false;

		//消息处理
		CMD_C_OPERATE_CALLBACK_DDZ * pOperateCallback = (CMD_C_OPERATE_CALLBACK_DDZ *)pDataBuffer;
		bool ret = OnUserOperate(wChairId, pOperateCallback);
		return ret;
	}
	case SUB_C_MULRIPE_DDZ:   //获取倍数
	{
		//效验消息
		ASSERT(wDataSize == sizeof(CMD_C_MULRIPE));
		if (wDataSize != sizeof(CMD_C_MULRIPE))
			return false;

		//消息处理
		bool ret = OnUserMulriple(wChairId);
		return ret;
	}
	case SUB_C_TRUSTEE_DDZ:  //托管
	{
		//效验消息
		ASSERT(wDataSize == sizeof(CMD_C_Trustee_DDZ));
		if (wDataSize != sizeof(CMD_C_Trustee_DDZ))
			return false;

		CMD_C_Trustee_DDZ *pTrustee = (CMD_C_Trustee_DDZ *)pDataBuffer;
		m_cbTrustee[wChairId] = pTrustee->cbTrustee;
		m_cbTimeOutCount[wChairId] = 0;
		//托管广播
		CMD_S_Trustee_DDZ Trustee = { 0 };
		Trustee.cbTrustee = pTrustee->cbTrustee;
		Trustee.wChairID = wChairId;
		RepayRecord(INVALID_CHAIR, SUB_S_TRUSTEE_DDZ, &Trustee, sizeof(Trustee));
		m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_TRUSTEE_DDZ, &Trustee, sizeof(Trustee));
		m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_TRUSTEE_DDZ, &Trustee, sizeof(Trustee));

		TRACE("用户托管 %d 是否托管 %d \n", wChairId, pTrustee->cbTrustee);
		//当前玩家托管、立刻响应
		if (m_cbTrustee[wChairId])
		{
			if (m_wCurrentUser == wChairId)
			{
				if (m_nGameStatus == GAME_STATUS_PLAYING_T)
					return TrusteeOut(wChairId);
				else if (m_nGameStatus < GAME_STATUS_PLAYING_T && m_nGameStatus > GAME_STATUS_NOTSTART_T)
					return TrusteeOperate(wChairId);
			}

			if (m_nGameStatus == GAME_STATUS_DOUBLEING_T)
				return TrusteeOperate(wChairId);
		}
		else if (m_cbTrustee[wChairId] == 0 && m_wCurrentUser == wChairId)
		{
			//m_pITableFrame->KillGameTimer(17);
			//m_pITableFrame->KillGameTimer(18);
		}

		return true;
	}
	case SUB_C_HUITI_DDZ:
	{
		//效验消息
		ASSERT(wDataSize == sizeof(CMD_C_HuiTi_DDZ));
		if (wDataSize != sizeof(CMD_C_HuiTi_DDZ))
			return false;

		CMD_C_HuiTi_DDZ *pHuiTiStatus = (CMD_C_HuiTi_DDZ *)pDataBuffer;
		WORD wChairID = pIServerUserItem->GetChairID();	
		BYTE HuiTiStatus = pHuiTiStatus->HuiTiStatus;
		if (!(m_gameConfig.playWay & DOU_COF_KEHUITI))
		{
			if (wChairID == m_wBankerUser)return false;
		}
		if (HuiTiStatus == 0)
		{
			return LordOperate();
		}
		else
		{
			CMD_S_KeHuiTi_Broadcast KeHuiTiBroadcast = { 0 };
			if (wChairID == m_wBankerUser)
			{
				for (BYTE i = 0; i < m_cbPlayerNum; i++)
				{
					if (i == m_wBankerUser)KeHuiTiBroadcast.cbKeHuiTiStatu[i] = 0;
					else KeHuiTiBroadcast.cbKeHuiTiStatu[i] = 1;
				}
			}
			else
			{
				KeHuiTiBroadcast.cbKeHuiTiStatu[m_wBankerUser] = 1;
			}
			KeHuiTiBroadcast.nTiHuiCouont = ++m_cbHuiTiCount;
			m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_KE_HUITI_DDZ, &KeHuiTiBroadcast, sizeof(KeHuiTiBroadcast));
		}
		return true;
	}
	case SUB_C_MING_STATE_DDZ:
	{
		CMD_C_Ming_State *pMingData = (CMD_C_Ming_State *)pDataBuffer;
		if (wDataSize != sizeof(CMD_C_Ming_State)) return false;
		WORD wChairID = pIServerUserItem->GetChairID();
		//ASSERT(wChairID > 0 && wChairID < m_RenShu);
		if (wChairID<0 && wChairID >= m_cbPlayerNum)
		{
			return false;
		}
		m_Ming[wChairID] = 1;
		m_MingState[wChairID] = pMingData->MingState;

		CMD_S_Ming_State_DDZ sMinData;
		for (BYTE i = 0; i < m_cbPlayerNum; i++)
		{
			//if (i == 1 && m_gameConfig.tmp1 == 2)continue;
			sMinData.MingState[i] = m_MingState[i];
			if (sMinData.MingState[i] == 1)
			{
				m_struGameMulriple.cbMingMulriple[0] = 5;
			}
		}
		bool bMing = true;

		for (BYTE i = 0; i < m_cbPlayerNum; i++)
		{
			//if (i == 1 && m_gameConfig.tmp1 == 2)continue;
			if (m_Ming[i] == 0)
			{
				bMing = false;
				break;
			}
		}

		if (bMing)
		{
			m_Mings = true;
			RepayRecord(INVALID_CHAIR, SUB_S_MING_STATE_DDZ, &sMinData, sizeof(sMinData));
			OnEventGameStart();
		}
		return true;
	}
	default:
		return false;
	}

	return false;
}
//框架消息处理
bool TableFrameSinkZhiPai::OnFrameMessage(WORD wSubCmdID, VOID * pDataBuffer, WORD wDataSize, IServerUserItem * pIServerUserItem)
{
	return false;
}

//用户起来
bool TableFrameSinkZhiPai::OnActionUserStandUp(WORD wChairID, IServerUserItem * pIServerUserItem, bool bLookonUser)
{
	TRACE("用户起来 %d \n", wChairID);
	//庄家设置
	if (bLookonUser == false && !QueryUseTemporaryScore())
	{
		m_cbTrustee[wChairID] = 0;
		//托管广播
		CMD_S_Trustee_DDZ Trustee = { 0 };
		Trustee.cbTrustee = 0;
		Trustee.wChairID = wChairID;
		//RepayRecord(INVALID_CHAIR, SUB_S_TRUSTEE, &Trustee, sizeof(Trustee));
		//m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_TRUSTEE, &Trustee, sizeof(Trustee));
		//m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_TRUSTEE, &Trustee, sizeof(Trustee));
	}

	return true;
}

//用户坐下
bool TableFrameSinkZhiPai::OnActionUserSitDown(WORD wChairID, IServerUserItem * pIServerUserItem, bool bLookonUser)
{
	TRACE("用户坐下 %d \n", wChairID);
	return true;
}

//用户同意
bool TableFrameSinkZhiPai::OnActionUserOnReady(WORD wChairID, IServerUserItem * pIServerUserItem, void * pData, WORD wDataSize)
{
	//ASSERT(wDataSize == sizeof(BYTE));
	if (wDataSize != sizeof(BYTE))
		return false;

	if (m_struGameMulriple.cbDiPaiMulriple != 0)
		memset(&m_struGameMulriple, 0, sizeof(GameMulriple_T));
	m_IsStatus[wChairID] = 1;
	//消息处理
	BYTE* pMingStatus = (BYTE *)pData;
	if (*pMingStatus == 1)      // 0 开始   1 明牌开始
	{
		m_MingState[wChairID] = 1;
		m_wMingStatus.push_back(wChairID);
		//m_struGameMulriple.cbMingMulriple[wChairID] = 5;
		m_struGameMulriple.cbMingMulriple[0] = 5;
	}

	TRACE("用户：%d 是否明牌开局 %d \n", wChairID, *pMingStatus);
	return true;
}

//用户断线
bool TableFrameSinkZhiPai::OnActionUserOffLine(WORD wChairID, IServerUserItem * pIServerUserItem)
{
	TRACE("用户断线 %d \n", wChairID);
	//DWORD dwUserID = pIServerUserItem->GetUserID();
	m_cbOffline[wChairID] = 1;
	return true;
}

//用户断线重连
bool TableFrameSinkZhiPai::OnActionUserConnect(WORD wChairID, IServerUserItem * pIServerUserItem)
{
	TRACE("断线重连 wChairID = %d \n", wChairID);
	auto dwUserID = pIServerUserItem->GetUserID();
	m_cbOffline[wChairID] = 0;
	m_cbTrustee[wChairID] = 0;
	m_cbTimeOutCount[wChairID] = 0;
	return true;
}

//游戏中途旁观进入
bool TableFrameSinkZhiPai::PerformLookonLogin(IServerUserItem * pIServerUserItem)
{
	CMD_S_PangGuan_DDZ StatusPlay = { 0 };
	CopyMemory(&StatusPlay.gameConfig, &m_gameConfig, sizeof(CMD_S_GameConfig));
	CopyMemory(StatusPlay.lUserTmpScore, m_lGameTatolScore, sizeof(m_lGameTatolScore));
	StatusPlay.gameConfig.IsOwner = m_pITableFrame->GetPrivateTableOwnerID() == pIServerUserItem->GetUserID() ? 1 : 0;
	StatusPlay.GameStatus = m_pITableFrame->IsDrawStarted();
	if (m_gameConfig.wHadPlayCount == 1)
	{
		for (BYTE i = 0; i < m_cbPlayerNum; i++)
		{
			if (m_Ming[i] == 0)//表示游戏还没开始，处于选炮阶段
			{
				//发送场景
				StatusPlay.m_Ming[i] = 255;
				return m_pITableFrame->SendUserItemData(pIServerUserItem, SUB_S_PANGGUAN, &StatusPlay, sizeof(StatusPlay));
			}
			else
			{
				StatusPlay.m_Ming[i] = 0;
			}
		}
	}
	//剩余时间
	GetLocalTime(&m_sysEndTime);
	//int nTime = m_sysEndTime.wSecond - m_sysStartTime.wSecond;
	//while (nTime < 0)
	//	nTime += 60;	
	int nTime = (m_sysEndTime.wSecond - m_sysStartTime.wSecond) + (m_sysEndTime.wMinute - m_sysStartTime.wMinute) * 60 + (m_sysEndTime.wHour - m_sysStartTime.wHour) * 3600;

	if (StatusPlay.GameStatus)
	{
		StatusPlay.cbGameStatus = m_nGameStatus;
		switch (m_nGameStatus)
		{
		case GAME_STATUS_NOTSTART_T:  //未开始
			break;
		case GAME_STATUS_DEALING_T:  //发牌中
		{
			//发送场景
			StatusPlay.wBankerUser = INVALID_CHAIR;
			StatusPlay.wCurrentUser = INVALID_CHAIR;
			StatusPlay.cbLeftOptTime = GAME_TIMESELECT - nTime;
			//if (StatusPlay.cbLeftOptTime > GAME_TIMESELECT) StatusPlay.cbLeftOptTime = 0;
			if (nTime > GAME_TIMESELECT) StatusPlay.cbLeftOptTime = 0;
			break;
		}
		case GAME_STATUS_CALLING_T: //叫地主
		{
			//发送场景
			StatusPlay.wBankerUser = INVALID_CHAIR;
			StatusPlay.wCurrentUser = m_wCurrentUser;
			StatusPlay.cbLeftOptTime = GAME_TIMEOPERATE - nTime;
			//if (StatusPlay.cbLeftOptTime > GAME_TIMEOPERATE) StatusPlay.cbLeftOptTime = 0;
			if (nTime > GAME_TIMEOPERATE) StatusPlay.cbLeftOptTime = 0;
			for (BYTE i = 0; i < m_cbPlayerNum; i++)
				StatusPlay.cbOtherOperate[i] = m_cbJiaoStatus[i];
			break;
		}
		case GAME_STATUS_VLEING_T: //抢地主
		{
			//发送场景
			StatusPlay.wBankerUser = INVALID_CHAIR;
			StatusPlay.wCurrentUser = m_wCurrentUser;
			StatusPlay.cbLeftOptTime = GAME_TIMEOPERATE - nTime;
			//if (StatusPlay.cbLeftOptTime > GAME_TIMEOPERATE) StatusPlay.cbLeftOptTime = 0;
			if (nTime > GAME_TIMEOPERATE) StatusPlay.cbLeftOptTime = 0;
			for (BYTE i = 0; i < m_cbPlayerNum; i++)
			{
				if (m_cbQiangStatus[i] == 0)
					StatusPlay.cbOtherOperate[i] = m_cbJiaoStatus[i] + 3;
				else
					StatusPlay.cbOtherOperate[i] = m_cbQiangStatus[i];
			}
			break;
		}
		case GAME_STATUS_SHOWING_T: //起底牌
		{
			//发送场景
			StatusPlay.wBankerUser = INVALID_CHAIR;
			StatusPlay.wCurrentUser = INVALID_CHAIR;
			StatusPlay.cbLeftOptTime = 1 - nTime;
			//if (StatusPlay.cbLeftOptTime > 1) StatusPlay.cbLeftOptTime = 0;
			if (nTime > 1) StatusPlay.cbLeftOptTime = 0;
			for (BYTE i = 0; i < BOTTOMCARD_NUM; i++)
				StatusPlay.cbBottomCard[i] = m_cbRepertoryCard[i];
			StatusPlay.cbBottomMulriple = m_struGameMulriple.cbDiPaiMulriple;
			StatusPlay.cbBottomCardType = m_struGameMulriple.cbBottomCardType;
			break;
		}
		case GAME_STATUS_PLAYING_T: //游戏中
		{
			//发送场景
			StatusPlay.wBankerUser = m_wBankerUser;
			StatusPlay.wCurrentUser = m_wCurrentUser;
			if (m_wCurrentOperate & OPERATE_MASK_NOOUT)
			{
				StatusPlay.cbLeftOptTime = GAME_TIMEOPERATE - nTime;
				//if (StatusPlay.cbLeftOptTime > GAME_TIMEOPERATE) StatusPlay.cbLeftOptTime = 0;
				if (nTime > GAME_TIMEOPERATE) StatusPlay.cbLeftOptTime = 0;
			}
			else
			{
				StatusPlay.cbLeftOptTime = GAME_TIMEOUT - nTime;
				//if (StatusPlay.cbLeftOptTime > GAME_TIMEOUT) StatusPlay.cbLeftOptTime = 0;
				if (nTime > GAME_TIMEOUT) StatusPlay.cbLeftOptTime = 0;
			}
			for (BYTE i = 0; i < BOTTOMCARD_NUM; i++)
				StatusPlay.cbBottomCard[i] = m_cbRepertoryCard[i];
			StatusPlay.cbBottomMulriple = m_struGameMulriple.cbDiPaiMulriple;
			StatusPlay.cbBottomCardType = m_struGameMulriple.cbBottomCardType;
			BYTE tmpUser = m_wCurrentUser;
			for (BYTE i = 0; i < m_cbPlayerNum; i++)
			{
				tmpUser = (tmpUser + 2) % m_cbPlayerNum;
				if (tmpUser == m_wCurrentUser)
					continue;
				if (m_cbResponse[tmpUser] == 1)
					StatusPlay.cbOtherOperate[tmpUser] = OPERATE_MASK_PASS;
				else if (m_cbResponse[tmpUser] == 2)
				{
					StatusPlay.cbCardType = m_struOutCard.cbOutCardType;
					StatusPlay.cbOtherOperate[tmpUser] = OPERATE_MASK_OUT;
					std::list<OutCard_T>::reverse_iterator rIt;
					for (rIt = m_listOutCard.rbegin(); rIt != m_listOutCard.rend(); rIt++)
					{
						if (rIt->wOutCardUser == tmpUser)
						{
							memcpy(StatusPlay.cbOutCardData[tmpUser], rIt->cbOutCardData, MAX_HANDCARD_NUM*sizeof(BYTE));
							break;
						}
					}
				}
			}
			break;
		}
		default:
			break;
		}

		//扑克数目、玩家手牌、个人倍数
		for (BYTE i = 0; i < m_cbPlayerNum; i++)
		{
			StatusPlay.cbTrusteeStatus[i] = m_cbTrustee[i];
			StatusPlay.cbCardCount[i] = m_cbCardIndex[i].size();
		}
		for (BYTE j = 0; j < m_wMingStatus.size(); j++)
		{
			BYTE tmp = m_wMingStatus[j];
			StatusPlay.cbMingPlayer[tmp] = 1;
			SwitchCardData(m_cbCardIndex[tmp], StatusPlay.cbCardData[tmp]);
		}
		for (BYTE i = 0; i < m_cbPlayerNum; i++)
		{
			if (m_MingState[i] == 1)
			{
				StatusPlay.cbMingPlayer[i] = 1;
				SwitchCardData(m_cbCardIndex[i], StatusPlay.cbCardData[i]);
			}
		}
	}

	return m_pITableFrame->SendUserItemData(pIServerUserItem, SUB_S_PANGGUAN, &StatusPlay, sizeof(StatusPlay));
}

//////////////////////////////////////////////////////////////////////////////////////////

//用户明牌
bool TableFrameSinkZhiPai::OnUserShowCard(WORD wChairID, CMD_C_MING_CALLBACK* pMingCallback)
{
	if (m_nGameStatus == GAME_STATUS_DEALING_T)
	{
		m_wMingStatus.push_back(wChairID);
		m_MingState[wChairID] = 1;
		//m_struGameMulriple.cbMingMulriple[wChairID] = pMingCallback->cbMingMulriple;
		if (m_struGameMulriple.cbMingMulriple[0] < pMingCallback->cbMingMulriple)
			m_struGameMulriple.cbMingMulriple[0] = pMingCallback->cbMingMulriple;
		TRACE("玩家：%d 明牌 倍数：%d \n", wChairID, pMingCallback->cbMingMulriple);

		//明牌广播
		CMD_S_ShowHandCard_Broadcast ShowHandCardBroadcast = { 0 };
		ShowHandCardBroadcast.cbShowUser = wChairID;
		SwitchCardData(m_cbCardIndex[wChairID], ShowHandCardBroadcast.cbHandCard);
		ShowHandCardBroadcast.nMulriple = MutualMulriple();
		ShowHandCardBroadcast.cbCurMulriple = pMingCallback->cbMingMulriple;
		for (BYTE i = 0; i < GAME_PLAY; i++)
			m_pITableFrame->SendTableData(i, SUB_S_SHOWHANDCARD_BROADCAST_DDZ, &ShowHandCardBroadcast, sizeof(ShowHandCardBroadcast));
		m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_SHOWHANDCARD_BROADCAST_DDZ, &ShowHandCardBroadcast, sizeof(ShowHandCardBroadcast));
		RepayRecord(INVALID_CHAIR, SUB_S_SHOWHANDCARD_BROADCAST_DDZ, &ShowHandCardBroadcast, sizeof(ShowHandCardBroadcast));

		return true;
	}
	if (m_nGameStatus == GAME_STATUS_PLAYING_T && wChairID == m_wBankerUser)
	{
		m_wMingStatus.push_back(wChairID);
		m_MingState[wChairID] = 1;
		//m_struGameMulriple.cbMingMulriple[wChairID] = pMingCallback->cbMingMulriple;
		if (m_struGameMulriple.cbMingMulriple[0] < pMingCallback->cbMingMulriple)
			m_struGameMulriple.cbMingMulriple[0] = pMingCallback->cbMingMulriple;
		TRACE("玩家：%d 明牌 倍数：%d \n", wChairID, pMingCallback->cbMingMulriple);

		if (pMingCallback->cbMingMulriple == 2)
		{
			//明牌广播
			CMD_S_ShowHandCard_Broadcast ShowHandCardBroadcast = { 0 };
			ShowHandCardBroadcast.cbShowUser = wChairID;
			SwitchCardData(m_cbCardIndex[wChairID], ShowHandCardBroadcast.cbHandCard);
			ShowHandCardBroadcast.cbCurMulriple = pMingCallback->cbMingMulriple;
			int nMutualMulriple = MutualMulriple();
			for (BYTE i = 0; i < GAME_PLAY; i++)
			{
				ShowHandCardBroadcast.nMulriple = PersonMulriple(i, nMutualMulriple);
				m_pITableFrame->SendTableData(i, SUB_S_SHOWHANDCARD_BROADCAST_DDZ, &ShowHandCardBroadcast, sizeof(ShowHandCardBroadcast));
			}
			m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_SHOWHANDCARD_BROADCAST_DDZ, &ShowHandCardBroadcast, sizeof(ShowHandCardBroadcast));
			RepayRecord(INVALID_CHAIR, SUB_S_SHOWHANDCARD_BROADCAST_DDZ, &ShowHandCardBroadcast, sizeof(ShowHandCardBroadcast));
		}

		m_wCurrentOperate = OPERATE_MASK_OUT;
		m_nGameStatus = GAME_STATUS_PLAYING_T;

		/*
		//给地主发操作通知
		CMD_S_Operate Operate = { 0 };
		Operate.wOperateUser = m_wBankerUser;
		Operate.wOperateType = OPERATE_MASK_OUT & OPERATE_MASK_SHOW;
		Operate.cbOptTime = GAME_TIMEOPERATE;
		m_pITableFrame->SendTableData(m_wBankerUser, SUB_S_OPERATE, &Operate, sizeof(Operate));
		*/
		return true;
	}
	return false;
}

//用户叫地主
bool TableFrameSinkZhiPai::OnUserCallLord(WORD wChairID, CMD_C_CALL_CALLBACK* pCallCallback)
{
	if (m_nGameStatus != GAME_STATUS_CALLING_T || wChairID != m_wCurrentUser)
		return false;

	//m_pITableFrame->KillGameTimer(13);
	m_cbJiaoStatus[wChairID] = pCallCallback->cbCallStatus;
	TRACE("玩家：%d 叫地主状态：%d \n", wChairID, pCallCallback->cbCallStatus);

	//叫地主广播
	CMD_S_CallLandlord_Broadcast CallLandlordBroadcast;
	CallLandlordBroadcast.cbCallUser = wChairID;
	CallLandlordBroadcast.cbCallStatus = m_cbJiaoStatus[wChairID];
	m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_CALLLANDLORD_BROADCAST_DDZ, &CallLandlordBroadcast, sizeof(CallLandlordBroadcast));
	m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_CALLLANDLORD_BROADCAST_DDZ, &CallLandlordBroadcast, sizeof(CallLandlordBroadcast));
	RepayRecord(INVALID_CHAIR, SUB_S_CALLLANDLORD_BROADCAST_DDZ, &CallLandlordBroadcast, sizeof(CallLandlordBroadcast));

	//有人叫地主，进入抢地主阶段
	if (pCallCallback->cbCallStatus == 2)
	{
		m_nGameStatus = GAME_STATUS_VLEING_T;
		m_wBankerUser = wChairID;
		//下家抢地主
		return NextVieLord(wChairID);
	}

	//下家叫地主
	return NextCallLord(wChairID);
}

//用户抢地主
bool TableFrameSinkZhiPai::OnUserVieLord(WORD wChairID, CMD_C_VIE_CALLBACK* pVieCallback)
{
	if (m_nGameStatus != GAME_STATUS_VLEING_T || m_wCurrentUser != wChairID)
		return false;

	//m_pITableFrame->KillGameTimer(14);
	m_cbQiangStatus[wChairID] = pVieCallback->cbVieStatus;
	if (pVieCallback->cbVieStatus == 2) //抢地主
	{
		m_struGameMulriple.cbQiangMulriple++;
		m_wBankerUser = wChairID;
	}
	TRACE("玩家：%d 抢地主状态：%d \n", wChairID, pVieCallback->cbVieStatus);

	//抢地主广播
	CMD_S_VieLandlord_Broadcast VieLandlordBroadcast;
	VieLandlordBroadcast.cbVieUser = wChairID;
	VieLandlordBroadcast.cbVieStatus = m_cbQiangStatus[wChairID];
	VieLandlordBroadcast.nMulriple = MutualMulriple();
	for (BYTE i = 0; i < GAME_PLAY; i++)
		m_pITableFrame->SendTableData(i, SUB_S_VIELANDLORD_BROADCAST_DDZ, &VieLandlordBroadcast, sizeof(VieLandlordBroadcast));
	m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_VIELANDLORD_BROADCAST_DDZ, &VieLandlordBroadcast, sizeof(VieLandlordBroadcast));
	RepayRecord(INVALID_CHAIR, SUB_S_VIELANDLORD_BROADCAST_DDZ, &VieLandlordBroadcast, sizeof(VieLandlordBroadcast));

	//下家抢地主
	return NextVieLord(wChairID);
}

//用户加倍
bool TableFrameSinkZhiPai::OnUserDouble(WORD wChairID, CMD_C_DOUBLE_CALLBACK* pDoubleCallback)
{
	if (m_nGameStatus != GAME_STATUS_DOUBLEING_T)
		return false;

	m_cbDoubleStatus[wChairID] = pDoubleCallback->cbDoubleStatus;
	m_struGameMulriple.cbMulriple[wChairID] = pDoubleCallback->cbDoubleStatus;
	TRACE("玩家：%d 加倍状态：%d \n", wChairID, pDoubleCallback->cbDoubleStatus);

	//加倍广播
	CMD_S_Double_Broadcast DoubleBroadcast;
	DoubleBroadcast.wDoubleUser = wChairID;
	DoubleBroadcast.cbDoubleStatus = pDoubleCallback->cbDoubleStatus;
	int nMutualMulriple = MutualMulriple();
	for (BYTE i = 0; i < GAME_PLAY; i++)
	{
		DoubleBroadcast.nMulriple = PersonMulriple(i, nMutualMulriple);
		m_pITableFrame->SendTableData(i, SUB_S_DOUBLE_BROADCAST_DDZ, &DoubleBroadcast, sizeof(DoubleBroadcast));
	}
	m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_DOUBLE_BROADCAST_DDZ, &DoubleBroadcast, sizeof(DoubleBroadcast));
	RepayRecord(INVALID_CHAIR, SUB_S_DOUBLE_BROADCAST_DDZ, &DoubleBroadcast, sizeof(DoubleBroadcast));

	//所有玩家加倍选择完毕，地主操作
	bool bIsOK = true;
	for (BYTE i = 0; i < m_cbPlayerNum; i++)
	{
		if (m_struGameMulriple.cbMulriple[i] == 0)
		{
			bIsOK = false;
			break;
		}
	}
	if (bIsOK)
	{
		m_pITableFrame->KillGameTimer(15);
		return LordOperate();
	}

	return true;
}

//用户操作
bool TableFrameSinkZhiPai::OnUserOperate(WORD wChairID, CMD_C_OPERATE_CALLBACK_DDZ* pOperateCallback, BYTE cbType)
{
	m_cbTimeOutCount[wChairID] = 0;

	TRACE("用户操作 wChairID = %d 操作类型： %d \n", wChairID, pOperateCallback->wOperateType);
	switch (pOperateCallback->wOperateType)
	{
	case OPERATE_MASK_OUT: //出牌
	{
		BYTE cbCardCount = GetCardCount(pOperateCallback->cbCardData, MAX_HANDCARD_NUM);
		return OnUserOut(wChairID, pOperateCallback->cbCardData, cbCardCount, pOperateCallback->cbCardType, cbType);
	}
	case OPERATE_MASK_NOOUT: //要不起
	case OPERATE_MASK_PASS: //不出
	{
		//m_pITableFrame->KillGameTimer(16);
		m_cbResponse[wChairID] = 1;

		//出牌广播
		CMD_S_Out_Broadcast OutCard_T = { 0 };
		OutCard_T.wOutCardUser = wChairID;
		OutCard_T.cbOperateType = pOperateCallback->wOperateType;
		OutCard_T.cbLeftCount = m_cbCardIndex[wChairID].size();
		int nMutualMulriple = MutualMulriple();
		for (BYTE i = 0; i < GAME_PLAY; i++)
		{
			OutCard_T.nMulriple = PersonMulriple(i, nMutualMulriple);
			m_pITableFrame->SendTableData(i, SUB_S_OUT_BROADCAST_DDZ, &OutCard_T, sizeof(OutCard_T));
		}
		m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_OUT_BROADCAST_DDZ, &OutCard_T, sizeof(OutCard_T));
		RepayRecord(INVALID_CHAIR, SUB_S_OUT_BROADCAST_DDZ, &OutCard_T, sizeof(OutCard_T));

		return NextOperate(wChairID);
	}
	case OPERATE_MASK_HINT: //提示
		return OnUserHint(wChairID);
	default:
		break;
	}
	return false;
}
//出牌
bool TableFrameSinkZhiPai::OnUserOut(WORD wChairID, BYTE cbCardData[], BYTE cbCardCount, BYTE cbCardType, BYTE cbType)
{
	TRACE("用户出牌 wChairID = %d cbCardType = %#X \n", wChairID, cbCardType);
	if (m_nGameStatus != GAME_STATUS_PLAYING_T || m_wCurrentUser != wChairID)
		return false;

	//生成出牌数据(不带花色)
	OutCard_T struOutCard = { 0 };
	struOutCard.wOutCardUser = wChairID;
	memcpy(struOutCard.cbOutCardData, cbCardData, cbCardCount*sizeof(BYTE));
	SortCard(struOutCard.cbOutCardData, cbCardCount);
	struOutCard.cbOutCardCount = cbCardCount;
	struOutCard.cbOutCardType = cbCardType;

	//校检牌型
	if (!CheckCardType(struOutCard))
	{
		TRACE("校检牌型不合法 \n");
		return false;
	}

	//判断是否为自由出牌
	BYTE cbIsFreeOut = BeOutCardFree(wChairID);
	if (!cbIsFreeOut)
	{
		//判定牌值
		if (!CanPickUp(struOutCard))
		{
			TRACE("接不住上家牌 \n");
			return false;
		}
	}

	//删除扑克
	if (!RemoveCard(wChairID, cbCardData, cbCardCount))
	{
		ASSERT(FALSE);
		return false;
	}

	//m_pITableFrame->KillGameTimer(16);

	//出牌记录
	memset(&m_struOutCard, 0, sizeof(OutCard_T));
	memcpy(&m_struOutCard, &struOutCard, sizeof(OutCard_T));
	memcpy(struOutCard.cbOutCardData, cbCardData, cbCardCount*sizeof(BYTE));
	m_listOutCard.push_back(struOutCard);
	m_cbOutCount[wChairID]++;

	m_cbResponse[wChairID] = 2;
	if (struOutCard.cbOutCardType <= CARD_TYPE_BOMB_T)
		m_struGameMulriple.cbBombCount[wChairID]++;

	//出牌广播
	CMD_S_Out_Broadcast OutCard_T = { 0 };
	OutCard_T.wOutCardUser = wChairID;
	OutCard_T.cbOperateType = OPERATE_MASK_OUT;
	OutCard_T.cbCardType = struOutCard.cbOutCardType;
	memcpy(OutCard_T.cbOutCardData, cbCardData, cbCardCount*sizeof(BYTE));
	OutCard_T.cbIsFreeOut = cbIsFreeOut;
	//if (m_cbTrustee[wChairID] || m_cbTimeOutCount[wChairID])
	//	OutCard_T.cbIsTrusteeOut = 1;
	OutCard_T.cbIsTrusteeOut = cbType;
	OutCard_T.cbLeftCount = m_cbCardIndex[wChairID].size();
	int nMutualMulriple = MutualMulriple();
	for (BYTE i = 0; i < GAME_PLAY; i++)
	{
		OutCard_T.nMulriple = PersonMulriple(i, nMutualMulriple);
		m_pITableFrame->SendTableData(i, SUB_S_OUT_BROADCAST_DDZ, &OutCard_T, sizeof(OutCard_T));
	}
	m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_OUT_BROADCAST_DDZ, &OutCard_T, sizeof(OutCard_T));
	RepayRecord(INVALID_CHAIR, SUB_S_OUT_BROADCAST_DDZ, &OutCard_T, sizeof(OutCard_T));

	//如果牌出完了
	if (m_cbCardIndex[wChairID].size() == 0)
	{
		//检测春天
		if (CheckSpring(wChairID))
			m_struGameMulriple.cbSpring = 1;

		if (m_gameConfig.wHadPlayCount == m_gameConfig.wPlayCountRule)
		{
			for (BYTE i = 0; i < GAME_PLAY; i++)
				OnUserMulriple(i);
		}

		m_pITableFrame->SetGameTimer(12, 200, -1, wChairID);
		return true;
	}

	//下家操作
	return NextOperate(wChairID);
}
//提示
bool TableFrameSinkZhiPai::OnUserHint(WORD wChairID)
{
	if (m_nGameStatus != GAME_STATUS_PLAYING_T || m_wCurrentUser != wChairID)
		return false;

	if (m_cbCurrentHintNum + 1 > m_cbHintNum)
		m_cbCurrentHintNum = 0;
	TRACE("用户出牌提示 wChairID = %d m_cbCurrentHintNum = %d m_cbHintNum = %d \n", wChairID, m_cbCurrentHintNum, m_cbHintNum);

	//提示结果
	CMD_S_Hint_Result HintResult = { 0 };
	memcpy(HintResult.cbHintCardData, m_cbHintCard[m_cbCurrentHintNum], MAX_HANDVALUE_NUM*sizeof(BYTE));
	m_pITableFrame->SendTableData(wChairID, SUB_S_HINT_RESULT_DDZ, &HintResult, sizeof(HintResult));

	m_cbCurrentHintNum++;

	return true;
}

//用户获取倍数
bool TableFrameSinkZhiPai::OnUserMulriple(WORD wChairID)
{
	TRACE("用户获取倍数 wChairID = %d \n", wChairID);
	//if (m_nGameStatus == GAME_STATUS_NOTSTART_T)
	//	return false;

	CMD_S_Mulripe Mulripe = { 0 };
	Mulripe.cbInitialMulriple = INITIAL_MULTIPLE;
	Mulripe.cbMingMulriple = 1;
	for (BYTE i = 0; i < GAME_PLAY; ++i)
	{
		if (m_struGameMulriple.cbMingMulriple[i] != 0)
			Mulripe.cbMingMulriple *= m_struGameMulriple.cbMingMulriple[i];
	}
	TRACE("明牌倍数 = %d \n", Mulripe.cbMingMulriple);
	Mulripe.cbQiangMulriple = pow(2, m_struGameMulriple.cbQiangMulriple);
	Mulripe.cbDiPaiMulriple = m_struGameMulriple.cbDiPaiMulriple;
	if (Mulripe.cbDiPaiMulriple == 0) Mulripe.cbDiPaiMulriple = 1;
	Mulripe.cbBombMulriple = 1;
	for (BYTE i = 0; i < GAME_PLAY; ++i)
		Mulripe.cbBombMulriple *= pow(2, m_struGameMulriple.cbBombCount[i]);
	Mulripe.cbSpringMulriple = pow(2, m_struGameMulriple.cbSpring);
	Mulripe.nMutualMulriple = INITIAL_MULTIPLE * Mulripe.cbMingMulriple * Mulripe.cbQiangMulriple * Mulripe.cbDiPaiMulriple * Mulripe.cbBombMulriple * Mulripe.cbSpringMulriple;
	if (m_nGameStatus > GAME_STATUS_VLEING_T || (m_nGameStatus == GAME_STATUS_NOTSTART_T && m_wBankerUser != INVALID_CHAIR))
	{
		if (wChairID == m_wBankerUser)
		{
			if (m_struGameMulriple.cbMulriple[wChairID] == 0)
				Mulripe.cbLordMulriple += 1;
			else
				Mulripe.cbLordMulriple += m_struGameMulriple.cbMulriple[wChairID];

			for (BYTE i = 0; i < GAME_PLAY; ++i)
			{
				if (i == m_wBankerUser) continue;
				if (m_struGameMulriple.cbMulriple[i] == 0)
					Mulripe.cbFarmerMulriple += 1;
				else
					Mulripe.cbFarmerMulriple += m_struGameMulriple.cbMulriple[i];
			}
		}
		else
		{
			if (m_struGameMulriple.cbMulriple[m_wBankerUser] == 0)
				Mulripe.cbLordMulriple += 1;
			else
				Mulripe.cbLordMulriple += m_struGameMulriple.cbMulriple[m_wBankerUser];

			if (m_struGameMulriple.cbMulriple[wChairID] == 0)
				Mulripe.cbFarmerMulriple += 1;
			else
				Mulripe.cbFarmerMulriple += m_struGameMulriple.cbMulriple[wChairID];
		}
	}
	else
	{
		Mulripe.cbLordMulriple = 1;
		Mulripe.cbFarmerMulriple = 1;
	}
	TRACE("公共倍数 = %d 地主倍数 = %d 农民倍数 = %d\n", Mulripe.nMutualMulriple, Mulripe.cbLordMulriple, Mulripe.cbFarmerMulriple);
	Mulripe.nMulriple = Mulripe.nMutualMulriple * Mulripe.cbLordMulriple * Mulripe.cbFarmerMulriple;
	m_pITableFrame->SendTableData(wChairID, SUB_S_MULRIPE_DDZ, &Mulripe, sizeof(Mulripe));
	return true;
}

//////////////////////////////////////////////////////////////////////////////////////////

//下家叫地主
bool TableFrameSinkZhiPai::NextCallLord(WORD wChairID)
{
	TRACE("下家叫地主 wChairID = %d \n", wChairID);
	//没有玩家叫地主，重新发牌 否则下家叫地主
	bool bIsRestart = true;
	for (BYTE i = 0; i < m_cbPlayerNum; i++)
	{
		if (m_cbJiaoStatus[i] != 1)
		{
			bIsRestart = false;
			break;
		}
	}
	if (bIsRestart)
	{
		if (m_wMingStatus.size() > 0)
		{
			TRACE("没有玩家叫地主 首个明牌玩家成为地主 %d\n", wChairID);
			m_nGameStatus = GAME_STATUS_VLEING_T;
			m_wBankerUser = m_wMingStatus[0];
			//下家抢地主
			return NextVieLord(wChairID);
		}

		//如果三个玩家都断线 直接解散房间
		bool bIsDismis = true;
		for (BYTE i = 0; i < m_cbPlayerNum; i++)
		{
			if (m_cbOffline[i] == 0)
			{
				bIsDismis = false;
				break;
			}
		}
		if (bIsDismis)
		{
			OnEventGameConclude(INVALID_CHAIR, NULL, GER_DELETE_PRIVATE);
			return true;
		}


		TRACE("没有玩家叫地主 重新发牌\n", wChairID);
		for (BYTE i = 0; i < GAME_PLAY; ++i)
			m_cbCardIndex[i].clear();
		memset(&m_cbJiaoStatus, 0, sizeof(m_cbJiaoStatus));
		memset(&m_cbQiangStatus, 0, sizeof(m_cbQiangStatus));
		memset(&m_cbTrustee, 0, sizeof(m_cbTrustee));
		if (m_wMingStatus.size() > 0)
		{
			while (m_wMingStatus.back() != 5)
			{
				m_wMingStatus.pop_back();
				if (m_wMingStatus.size() == 0)
					break;
			}
		}
		memset(&m_struGameMulriple, 0, sizeof(GameMulriple_T));
		m_Mings = true;
		OnEventGameStart();
	}
	else
	{
		m_wCurrentUser = (wChairID + 1) % m_cbPlayerNum;

		//叫地主通知
		CMD_S_CallLandlord CallLandlord = { 0 };
		CallLandlord.cbCallUser = (wChairID + 1) % m_cbPlayerNum;
		CallLandlord.cbOptTime = GAME_TIMEOPERATE;
		m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_CALLLANDLORD_DDZ, &CallLandlord, sizeof(CallLandlord));//发送数据

		//检测断线、托管
		//if (m_cbOffline[m_wCurrentUser])
		//{
		//	m_pITableFrame->SetGameTimer(17, 1000, -1, m_wCurrentUser);
		//	return true;
		//}
		if (m_cbTrustee[m_wCurrentUser])
		{
			m_pITableFrame->SetGameTimer(18, 1000, -1, m_wCurrentUser);
			return true;
		}

		//m_pITableFrame->SetGameTimer(13, 10300, -1, m_wCurrentUser);
		GetLocalTime(&m_sysStartTime);
	}
	return true;
}
//下家抢地主
bool TableFrameSinkZhiPai::NextVieLord(WORD wChairID)
{
	TRACE("下家抢地主 wChairID = %d \n", wChairID);
	for (BYTE i = 1; i < m_cbPlayerNum; i++)
	{
		m_wCurrentUser = (wChairID + i) % m_cbPlayerNum;
		if (m_cbJiaoStatus[m_wCurrentUser] != 1 && m_cbQiangStatus[m_wCurrentUser] == 0)  // 有无资格
		{
			if (m_wCurrentUser != m_wBankerUser)  // 有无必要
			{
				//抢地主通知
				CMD_S_VieLandlord VieLandlord = { 0 };
				VieLandlord.cbVieUser = m_wCurrentUser;
				VieLandlord.cbOptTime = GAME_TIMEOPERATE;
				m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_VIELANDLORD_DDZ, &VieLandlord, sizeof(VieLandlord));

				//检测断线、托管
				//if (m_cbOffline[m_wCurrentUser])
				//{
				//	m_pITableFrame->SetGameTimer(17, 1000, -1, m_wCurrentUser);
				//	return true;
				//}
				if (m_cbTrustee[m_wCurrentUser])
				{
					m_pITableFrame->SetGameTimer(18, 1000, -1, m_wCurrentUser);
					return true;
				}

				//m_pITableFrame->SetGameTimer(14, 10300, -1, m_wCurrentUser);
				GetLocalTime(&m_sysStartTime);
				return true;
			}
		}
	}

	//如果没人有资格抢地主、那就起底牌
	m_nGameStatus = GAME_STATUS_SHOWING_T;
	return ShowBottomCard();
}
//起底牌
bool TableFrameSinkZhiPai::ShowBottomCard()
{
	TRACE("起底牌 %#X  %#X  %#X \n", m_cbRepertoryCard[0], m_cbRepertoryCard[1], m_cbRepertoryCard[2]);
	m_wCurrentUser = m_wBankerUser;

	//地主起底牌
	m_cbLeftCardCount -= BOTTOMCARD_NUM;
	for (BYTE i = 0; i < BOTTOMCARD_NUM; ++i)
		m_cbCardIndex[m_wCurrentUser].push_back(m_cbRepertoryCard[m_cbLeftCardCount + i]);

	//底牌分析
	AnalyzeBottomCard(m_cbRepertoryCard);
	TRACE("底牌倍数 %d \n", m_struGameMulriple.cbDiPaiMulriple);

	//底牌广播
	CMD_S_Bottom_Broadcast BottomBroadcast = { 0 };
	BottomBroadcast.wCurrentUser = m_wBankerUser;
	for (BYTE i = 0; i < BOTTOMCARD_NUM; i++)
		BottomBroadcast.cbBottomCard[i] = m_cbRepertoryCard[i];
	BottomBroadcast.cbBottomMulriple = m_struGameMulriple.cbDiPaiMulriple;
	BottomBroadcast.cbBottomCardType = m_struGameMulriple.cbBottomCardType;
	int nMutualMulriple = MutualMulriple();
	for (BYTE i = 0; i < GAME_PLAY; i++)
	{
		BottomBroadcast.nMulriple = PersonMulriple(i, nMutualMulriple);
		m_pITableFrame->SendTableData(i, SUB_S_BOTTOM_BROADCAST_DDZ, &BottomBroadcast, sizeof(BottomBroadcast));
	}
	m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_BOTTOM_BROADCAST_DDZ, &BottomBroadcast, sizeof(BottomBroadcast));
	RepayRecord(INVALID_CHAIR, SUB_S_BOTTOM_BROADCAST_DDZ, &BottomBroadcast, sizeof(BottomBroadcast));

	if (m_gameConfig.wSubGameID == 15)//回踢操作,通知提示回踢农民回踢
	{
		CMD_S_KeHuiTi_Broadcast KeHuiTiBroadcast = { 0 };
		for (BYTE i = 0; i < m_cbPlayerNum; i++)
		{
			if (i == m_wBankerUser)KeHuiTiBroadcast.cbKeHuiTiStatu[i] = 0;
			else KeHuiTiBroadcast.cbKeHuiTiStatu[i] = 1;
			BottomBroadcast.nMulriple = PersonMulriple(i, nMutualMulriple);
		}
		m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_KE_HUITI_DDZ, &KeHuiTiBroadcast, sizeof(KeHuiTiBroadcast));
		return true;
	}
	return LordOperate();
	m_nGameStatus = GAME_STATUS_SHOWING_T;
	m_pITableFrame->SetGameTimer(11, 1000, -1, 0);
	GetLocalTime(&m_sysStartTime);
	return true;
}
void TableFrameSinkZhiPai::AnalyzeBottomCard(BYTE* CardData)
{
	BYTE tmpCard[BOTTOMCARD_NUM] = { 0 };

	//检测双王
	for (BYTE i = 0; i < BOTTOMCARD_NUM; i++)
		tmpCard[i] = CardData[i] & 0xf0;
	int nJockerNum = 0;
	for (BYTE i = 0; i < BOTTOMCARD_NUM; i++)
	{
		if (tmpCard[i] == 0x40)
			nJockerNum++;
	}
	if (nJockerNum == 2)
	{
		m_struGameMulriple.cbDiPaiMulriple = 4;
		m_struGameMulriple.cbBottomCardType = BOTTOM_CARD_TYPE_JOKERS;
		return;
	}
	//检测单王
	if (nJockerNum == 1)
	{
		m_struGameMulriple.cbDiPaiMulriple = 2;
		m_struGameMulriple.cbBottomCardType = BOTTOM_CARD_TYPE_JOKER;
		return;
	}
	//检测同花
	if (tmpCard[0] == tmpCard[1] && tmpCard[1] == tmpCard[2])
	{
		m_struGameMulriple.cbDiPaiMulriple = 3;
		m_struGameMulriple.cbBottomCardType = BOTTOM_CARD_TYPE_FLUSH;
		return;
	}

	//检测豹子
	for (BYTE i = 0; i < BOTTOMCARD_NUM; i++)
		tmpCard[i] = CardData[i] & 0x0f;
	if (tmpCard[0] == tmpCard[1] && tmpCard[1] == tmpCard[2])
	{
		m_struGameMulriple.cbDiPaiMulriple = 4;
		m_struGameMulriple.cbBottomCardType = BOTTOM_CARD_TYPE_LEOPARD;
		return;
	}

	//检测顺子
	for (BYTE i = 0; i < BOTTOMCARD_NUM; i++)
	{
		tmpCard[i] = CardData[i] & 0x0f;
		BYTE tmp = tmpCard[i];
		tmpCard[i] = CardValue(tmp);
	}
	sort(tmpCard, tmpCard + BOTTOMCARD_NUM);
	if (tmpCard[2] - tmpCard[1] == 1 && tmpCard[1] - tmpCard[0] == 1)
	{
		m_struGameMulriple.cbDiPaiMulriple = 3;
		m_struGameMulriple.cbBottomCardType = BOTTOM_CARD_TYPE_STRAIGHT;
		return;
	}

	//无特殊牌型
	m_struGameMulriple.cbDiPaiMulriple = 1;
	m_struGameMulriple.cbBottomCardType = BOTTOM_CARD_TYPE_NORMAL;
	return;
}
//地主操作
bool TableFrameSinkZhiPai::LordOperate()
{
	TRACE("地主操作 wChairID = %d \n", m_wBankerUser);
	m_nGameStatus = GAME_STATUS_PLAYING_T;
	m_wCurrentUser = m_wBankerUser;

	//给地主发操作通知
	CMD_S_Operate_DDZ Operate = { 0 };
	Operate.wOperateUser = m_wBankerUser;
	Operate.wOperateType = OPERATE_MASK_OUT | OPERATE_MASK_SHOW;
	for (BYTE i = 0; i < m_wMingStatus.size(); i++)
	{
		if ((m_wMingStatus[i] == m_wBankerUser))
		{
			Operate.wOperateType = OPERATE_MASK_OUT;
			break;
		}
	}
	for (BYTE i = 0; i < 3; i++)
	{
		if (m_MingState[i] == 1)
		{
			Operate.wOperateType = OPERATE_MASK_OUT;
			break;
		}
	}
	m_wCurrentOperate = Operate.wOperateType;
	Operate.cbIsFreeOut = 1;
	Operate.cbOptTime = GAME_TIMEOUT;
	m_pITableFrame->SendTableData(m_wBankerUser, SUB_S_OPERATE_DDZ, &Operate, sizeof(Operate));
	Operate.wOperateType = OPERATE_MASK_NULL;
	for (BYTE i = 0; i < m_cbPlayerNum; i++)
	{
		if (i == m_wBankerUser) continue;
		m_pITableFrame->SendTableData(i, SUB_S_OPERATE_DDZ, &Operate, sizeof(Operate));
	}
	m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_OPERATE_DDZ, &Operate, sizeof(Operate));

	GetLocalTime(&m_sysStartTime);
	//检测断线、托管
	//if (m_cbOffline[m_wCurrentUser])
	//{
	//	m_pITableFrame->SetGameTimer(17, 1000, -1, m_wCurrentUser);
	//	return true;
	//}
	if (m_cbTrustee[m_wCurrentUser])
	{
		m_pITableFrame->SetGameTimer(18, 1000, -1, m_wCurrentUser);
		return true;
	}

	//m_pITableFrame->SetGameTimer(16, 25300, -1, m_wCurrentUser);
	return true;
}
//下家操作
bool TableFrameSinkZhiPai::NextOperate(WORD wChairID)
{
	TRACE("下家操作 wChairID = %d \n", wChairID);
	//用户切换
	m_wCurrentUser = (wChairID + 1) % m_cbPlayerNum;

	//给下家发操作通知
	CMD_S_Operate_DDZ Operate = { 0 };
	Operate.wOperateUser = m_wCurrentUser;
	//判断是否为自由出牌
	if (!BeOutCardFree(m_wCurrentUser))
	{
		Operate.cbIsFreeOut = 0;
		Operate.wOperateType = JudgeOperateType(m_wCurrentUser);
	}
	else
	{
		Operate.cbIsFreeOut = 1;
		Operate.wOperateType = OPERATE_MASK_OUT;
	}
	m_wCurrentOperate = Operate.wOperateType;
	Operate.cbOptTime = GAME_TIMEOUT;
	if (Operate.wOperateType & OPERATE_MASK_NOOUT)
		Operate.cbOptTime = GAME_TIMEOPERATE; //要不起 只有10s
	m_pITableFrame->SendTableData(m_wCurrentUser, SUB_S_OPERATE_DDZ, &Operate, sizeof(Operate));
	Operate.wOperateType = OPERATE_MASK_NULL;
	Operate.cbOptTime = GAME_TIMEOUT;
	for (BYTE i = 0; i < m_cbPlayerNum; i++)
	{
		if (i == m_wCurrentUser) continue;
		m_pITableFrame->SendTableData(i, SUB_S_OPERATE_DDZ, &Operate, sizeof(Operate));
	}
	m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_OPERATE_DDZ, &Operate, sizeof(Operate));

	GetLocalTime(&m_sysStartTime);
	//检测断线、托管
	//if (m_cbOffline[m_wCurrentUser])
	//{
	//	m_pITableFrame->SetGameTimer(17, 1000, -1, m_wCurrentUser);
	//	return true;
	//}
	if (m_cbTrustee[m_wCurrentUser])
	{
		m_pITableFrame->SetGameTimer(18, 1000, -1, m_wCurrentUser);
		return true;
	}

	//if (m_wCurrentOperate & OPERATE_MASK_NOOUT)
	//	m_pITableFrame->SetGameTimer(16, 10300, -1, m_wCurrentUser);
	//else
	//	m_pITableFrame->SetGameTimer(16, 25300, -1, m_wCurrentUser);
	return true;
}

//托管操作
bool TableFrameSinkZhiPai::TrusteeOperate(WORD wChairID)
{
	TRACE("托管操作 wChairID = %d \n", wChairID);
	switch (m_nGameStatus)
	{
	case GAME_STATUS_NOTSTART_T:  //未开始
		break;
	case GAME_STATUS_DEALING_T:  //发牌中
		break;
	case GAME_STATUS_CALLING_T: //叫地主
	{
		CMD_C_CALL_CALLBACK CallCallback = { 0 };
		CallCallback.cbCallStatus = 1;
		return OnUserCallLord(wChairID, &CallCallback);
	}
	case GAME_STATUS_VLEING_T: //抢地主
	{
		CMD_C_VIE_CALLBACK CallCallback = { 0 };
		CallCallback.cbVieStatus = 1;
		return OnUserVieLord(wChairID, &CallCallback);
	}
	case GAME_STATUS_SHOWING_T: //起底牌
		break;
	case GAME_STATUS_DOUBLEING_T: //加倍阶段
	{
		CMD_C_DOUBLE_CALLBACK CallCallback = { 0 };
		CallCallback.cbDoubleStatus = 1;
		return OnUserDouble(wChairID, &CallCallback);
	}
	case GAME_STATUS_PLAYING_T: //游戏中
	{
		//CMD_C_OPERATE_CALLBACK CallCallback = { 0 };
		//CallCallback.wOperateType = OPERATE_MASK_PASS;
		//return OnUserOperate(wChairID, &CallCallback, 1);
		return TrusteeOut(wChairID);
	}
	default:
		break;
	}
	return true;
}
//托管出牌
bool TableFrameSinkZhiPai::TrusteeOut(WORD wChairID)
{
	TRACE("托管出牌 wChairID = %d \n", wChairID);
	if (BeOutCardFree(wChairID))
	{
		BYTE cbHandCardCount = m_cbCardIndex[wChairID].size();

		//手牌转换
		BYTE cbHandCard[MAX_HANDVALUE_NUM] = { 0 };
		std::list<BYTE>::iterator listItor;
		listItor = m_cbCardIndex[wChairID].begin();
		while (listItor != m_cbCardIndex[wChairID].end()) {
			cbHandCard[*listItor & 0x0f]++;
			listItor++;
		}

		//从小到大找牌,有单出单,有对出对,有三出三
		BYTE cbValueIndex = 0;
		for (BYTE i = 1; i < MAX_HANDVALUE_NUM; ++i)
		{
			cbValueIndex = g_cbValueIndex[i];
			if (cbHandCard[cbValueIndex] != 0 && cbHandCard[cbValueIndex] != 4)
			{
				BYTE cbCardData[4] = { 0 };
				BYTE tmp = 0;
				BYTE tmpCard = 0;
				std::list<BYTE>::iterator listItor;
				listItor = m_cbCardIndex[wChairID].begin();
				while (listItor != m_cbCardIndex[wChairID].end()) {
					tmpCard = *listItor;
					tmpCard &= 0x0f;
					if (tmpCard == cbValueIndex)
						cbCardData[tmp++] = *listItor;
					listItor++;
				}
				BYTE cbCardCount = cbHandCard[cbValueIndex];
				BYTE cbCardType = CARD_TYPE_ERROR_T;
				if (cbCardCount == 1)
					cbCardType = CARD_TYPE_SINGLE_T;
				else if (cbCardCount == 2)
					cbCardType = CARD_TYPE_PAIR_T;
				else if (cbCardCount == 3)
					cbCardType = CARD_TYPE_THREE_T;
				return OnUserOut(wChairID, cbCardData, cbCardCount, cbCardType, 1);
			}
		}
		//最后出炸弹
		cbValueIndex = 0;
		for (BYTE i = 1; i < MAX_HANDVALUE_NUM; ++i)
		{
			cbValueIndex = g_cbValueIndex[i];
			if (cbHandCard[cbValueIndex] == 4)
			{
				BYTE cbCardData[4] = { 0 };
				BYTE tmp = 0;
				BYTE tmpCard = 0;
				std::list<BYTE>::iterator listItor;
				listItor = m_cbCardIndex[wChairID].begin();
				while (listItor != m_cbCardIndex[wChairID].end()) {
					tmpCard = *listItor;
					tmpCard &= 0x0f;
					if (tmpCard == cbValueIndex)
						cbCardData[tmp++] = *listItor;
					listItor++;
				}
				BYTE cbCardCount = cbHandCard[cbValueIndex];
				BYTE cbCardType = CARD_TYPE_BOMB_T;
				return OnUserOut(wChairID, cbCardData, cbCardCount, cbCardType, 1);
			}
		}

		return false;
	}
	else
	{
		if (JudgeOperateType(wChairID) == OPERATE_MASK_NOOUT)
		{
			m_cbResponse[wChairID] = 1;

			//出牌广播
			CMD_S_Out_Broadcast OutCard_T = { 0 };
			OutCard_T.wOutCardUser = wChairID;
			OutCard_T.cbOperateType = OPERATE_MASK_NOOUT;
			OutCard_T.cbIsTrusteeOut = 1;
			OutCard_T.cbLeftCount = m_cbCardIndex[wChairID].size();
			int nMutualMulriple = MutualMulriple();
			for (BYTE i = 0; i < GAME_PLAY; i++)
			{
				OutCard_T.nMulriple = PersonMulriple(i, nMutualMulriple);
				m_pITableFrame->SendTableData(i, SUB_S_OUT_BROADCAST_DDZ, &OutCard_T, sizeof(OutCard_T));
			}
			m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_OUT_BROADCAST_DDZ, &OutCard_T, sizeof(OutCard_T));
			RepayRecord(INVALID_CHAIR, SUB_S_OUT_BROADCAST_DDZ, &OutCard_T, sizeof(OutCard_T));
			return NextOperate(wChairID);
		}
		else
		{
			BYTE cbCardData[MAX_HANDCARD_NUM] = { 0 };
			BYTE cbCardCount = 0;
			BYTE tmpCard = 0;
			BYTE tmpCardCount = 0;
			std::list<BYTE>::iterator listItor;
			for (BYTE i = 1; i < MAX_HANDVALUE_NUM; ++i)
			{
				if (m_cbHintCard[0][i] != 0)
				{
					tmpCardCount = 0;
					listItor = m_cbCardIndex[wChairID].begin();
					while (listItor != m_cbCardIndex[wChairID].end()) {
						tmpCard = *listItor;
						tmpCard &= 0x0f;
						if (tmpCard == i)
						{
							cbCardData[cbCardCount + tmpCardCount] = *listItor;
							tmpCardCount++;
						}
						listItor++;
						if (tmpCardCount == m_cbHintCard[0][i])
						{
							cbCardCount += tmpCardCount;
							break;
						}
					}
				}
			}

			BYTE cbCardType = CARD_TYPE_ERROR_T;
			BYTE tmp0 = cbCardData[0] & 0x0f, tmp1 = cbCardData[1] & 0x0f, tmp2 = cbCardData[2] & 0x0f, tmp3 = cbCardData[3] & 0x0f;
			if (tmp0 > 0x0d && tmp1 > 0x0d)
				cbCardType = CARD_TYPE_JOKERS_T;
			else if (tmp0 == tmp1 && tmp1 == tmp2 && tmp2 == tmp3)
				cbCardType = CARD_TYPE_BOMB_T;
			else
				cbCardType = m_struOutCard.cbOutCardType;
			return OnUserOut(wChairID, cbCardData, cbCardCount, cbCardType, 1);
		}

		return false;
	}
}


//////////////////////////////////////////////////////////////////////////////////////////

//校验牌型
bool TableFrameSinkZhiPai::CheckCardType(OutCard_T& struOutCard)
{
	BYTE* cbCardData = struOutCard.cbOutCardData;
	BYTE cbCardCount = struOutCard.cbOutCardCount;
	for (BYTE i = 0; i < cbCardCount; ++i)
		TRACE("  %#X  \n", cbCardData[i]);

	map<BYTE, BYTE> map;
	int nCardTypeCount = GetCardTypeCount(cbCardData, cbCardCount, map);

	bool bIsOk = false;
	switch (struOutCard.cbOutCardType)
	{
	case CARD_TYPE_SINGLE_T:				//单张
	{
		if (cbCardCount == 1)
			bIsOk = true;
		break;
	}
	case CARD_TYPE_PAIR_T:				//对子
	{
		if (cbCardCount == 2)
		{
			if (nCardTypeCount == 1)
				bIsOk = true;
		}
		break;
	}
	case CARD_TYPE_THREE_T:				//三张同牌
	{
		if (cbCardCount == 3)
		{
			if (nCardTypeCount == 1)
				bIsOk = true;
		}
		break;
	}
	case CARD_TYPE_BOMB_T:				//四张同牌、炸弹
	{
		if (cbCardCount == 4)
		{
			if (nCardTypeCount == 1)
				bIsOk = true;
		}
		break;
	}
	case CARD_TYPE_SINGLE_STRAIGHT_T:		//单顺、五张或更多的连续单牌
	{
		if (cbCardCount >= 5 && cbCardCount <= 12)
		{
			if (VerifySingle(cbCardData, cbCardCount))
				bIsOk = true;
		}
		break;
	}
	case CARD_TYPE_PAIR_STRAIGHT_T:		//双顺、三对或更多的连续对牌
	{
		if (cbCardCount == nCardTypeCount * 2)
		{
			if (VerifyMap(map, 2) == nCardTypeCount && VerifyPair(cbCardData, cbCardCount))
				bIsOk = true;
		}
		break;
	}
	case CARD_TYPE_AIRPLANE_T:			//三顺、二个或更多的连续三张同牌
	{
		if (cbCardCount == nCardTypeCount * 3)
		{
			if (VerifyMap(map, 3) == nCardTypeCount && VerifyThree(cbCardData, cbCardCount))
				bIsOk = true;
		}
		break;
	}
	case CARD_TYPE_THREE_ONE_T:			//三带一
	{
		if (cbCardCount == 4)
		{
			if (VerifyMap(map, 3) == 1 && nCardTypeCount == 2)
				bIsOk = true;
			else if (VerifyMap(map, 4) == 1)
				bIsOk = true;
		}
		break;
	}
	case CARD_TYPE_THREE_PAIR_T:			//三带一对
	{
		if (cbCardCount == 5)
		{
			if (VerifyMap(map, 3) == 1 && nCardTypeCount == 2)
				bIsOk = true;
		}
		break;
	}
	case CARD_TYPE_FOUR_ONE_T:			//四带一
	{
		if (cbCardCount == 5)
		{
			if (VerifyMap(map, 4) == 1 && nCardTypeCount == 2)
				bIsOk = true;
		}
		break;
	}
	case CARD_TYPE_FOUR_TWO_T:			//四带二、带两张单张或一对
	{
		if (cbCardCount == 6)
		{
			if (VerifyMap(map, 4) == 1 && nCardTypeCount == 3)
				bIsOk = true;
			else if (VerifyMap(map, 4) == 1 && nCardTypeCount == 2)
				bIsOk = true;
		}
		break;
	}
	case CARD_TYPE_FOUR_PAIR_T:			//四带二、两队
	{
		if (cbCardCount == 8)
		{
			if (VerifyMap(map, 4) == 1 && VerifyMap(map, 2) == 2)
				bIsOk = true;
			else if (VerifyMap(map, 4) == 2)
				bIsOk = true;
		}
		break;;
	}
	case CARD_TYPE_AIRPLANE_ONE_T:		//飞机、三顺＋同数量的单牌
	{
		if (cbCardCount == 8)
		{
			if (VerifyMap(map, 3, 4) == 2 && VerifyAirplane(map))
				bIsOk = true;
		}
		else if (cbCardCount == 12)
		{
			if (VerifyMap(map, 3, 4) == 3 && VerifyAirplane(map))
				bIsOk = true;
			else if (VerifyMap(map, 3, 4) == 4 && VerifyAirplaneEx(map))
				bIsOk = true;
		}
		else if (cbCardCount == 16)
		{
			if (VerifyMap(map, 3, 4) == 4 && VerifyAirplane(map))
				bIsOk = true;
			else if (VerifyMap(map, 3, 4) == 5 && VerifyAirplaneEx(map))
				bIsOk = true;
		}
		else if (cbCardCount == 20)
		{
			if (VerifyMap(map, 3, 4) == 5 && VerifyAirplane(map))
				bIsOk = true;
			else if (VerifyMap(map, 3, 4) == 6 && VerifyAirplaneEx(map))
				bIsOk = true;
		}
		break;
	}
	case CARD_TYPE_AIRPLANE_PAIR_T:		//飞机、三顺＋同数量的对牌
	{
		if (cbCardCount == 10)
		{
			if (VerifyMap(map, 3) == 2 && VerifyMap(map, 2) == 2)
				bIsOk = true;
			else if (VerifyMap(map, 3) == 2 && VerifyMap(map, 4) == 1)
				bIsOk = true;
		}
		else if (cbCardCount == 15)
		{
			if (VerifyMap(map, 3) == 3 && VerifyMap(map, 2) == 3)
				bIsOk = true;
			else if (VerifyMap(map, 3) == 3 && VerifyMap(map, 2) == 1 && VerifyMap(map, 4) == 1)
				bIsOk = true;
		}
		else if (cbCardCount == 20)
		{
			if (VerifyMap(map, 3) == 4 && VerifyMap(map, 2) == 4)
				bIsOk = true;
			else if (VerifyMap(map, 3) == 4 && VerifyMap(map, 2) == 2 && VerifyMap(map, 4) == 1)
				bIsOk = true;
			else if (VerifyMap(map, 3) == 4 && VerifyMap(map, 4) == 2)
				bIsOk = true;
		}
		break;
	}
	case CARD_TYPE_JOKERS_T:				//大小王对、火箭
	{
		if ((cbCardData[0] > 0x0d) && (cbCardData[1] > 0x0d))
			bIsOk = true;
		break;
	}
	default:
		break;
	}

	if (bIsOk)
		struOutCard.cbOutCardValue = GetCardValue(struOutCard.cbOutCardType, map);
	return bIsOk;
}
//判断是否为自由出牌
bool TableFrameSinkZhiPai::BeOutCardFree(WORD wChairID)
{
	for (BYTE i = 0; i < GAME_PLAY; ++i)
	{
		if (i == wChairID) continue;

		if (m_cbResponse[i] == 2)
			return false;
	}

	ZeroMemory(m_cbResponse, sizeof(m_cbResponse));
	return true;
}
//判断能否接牌
bool TableFrameSinkZhiPai::CanPickUp(OutCard_T& struOutCard)
{
	// 炸弹
	if (struOutCard.cbOutCardType == CARD_TYPE_JOKERS_T)
		return true;
	if (m_struOutCard.cbOutCardType == CARD_TYPE_JOKERS_T)
		return false;

	if (struOutCard.cbOutCardType == CARD_TYPE_BOMB_T && m_struOutCard.cbOutCardType != CARD_TYPE_BOMB_T)
		return true;

	// 同类型比大小
	if (struOutCard.cbOutCardType == m_struOutCard.cbOutCardType)
	{
		if (struOutCard.cbOutCardCount == m_struOutCard.cbOutCardCount)
		{
			if (struOutCard.cbOutCardValue > m_struOutCard.cbOutCardValue)
				return true;
			else
				return false;
		}
	}

	return false;
}

//判断牌种类数
int TableFrameSinkZhiPai::GetCardTypeCount(const BYTE cbCardData[], BYTE cbCardCount, map<BYTE, BYTE>& map)
{
	std::map<BYTE, BYTE>::iterator v;			//< 牌值，数量 > 
	bool bIsFind = false;
	for (BYTE i = 0; i < cbCardCount; ++i)
	{
		v = map.begin();
		while (v != map.end()) {
			if (cbCardData[i] == v->first)
			{
				bIsFind = true;
				break;
			}
			v++;
		}
		if (!bIsFind)
		{
			int tmp = 0;
			for (BYTE j = i; j < cbCardCount; ++j)
			{
				if (cbCardData[i] == cbCardData[j])
					++tmp;
			}
			map.insert(pair<BYTE, BYTE>(cbCardData[i], tmp));
			bIsFind = false;
		}
		bIsFind = false;
	}

	int nCardTypeCount = map.size();
	TRACE("牌种类数 = %d \n", nCardTypeCount);
	return nCardTypeCount;
}

//判断牌眼
BYTE TableFrameSinkZhiPai::GetCardValue(int nCardType, map<BYTE, BYTE>& map)
{
	BYTE cbCardValue = 0;

	switch (nCardType)
	{
	case CARD_TYPE_SINGLE_T:				//单张
	case CARD_TYPE_SINGLE_STRAIGHT_T:		//单顺、五张或更多的连续单牌
		cbCardValue = CalculateCardValue(1, map);
		break;
	case CARD_TYPE_PAIR_T:				//对子
	case CARD_TYPE_PAIR_STRAIGHT_T:		//双顺、三对或更多的连续对牌
		cbCardValue = CalculateCardValue(2, map);
		break;
	case CARD_TYPE_THREE_T:				//三张同牌
	case CARD_TYPE_THREE_ONE_T:			//三带一
	case CARD_TYPE_THREE_PAIR_T:			//三带一对
	case CARD_TYPE_AIRPLANE_T:			//三顺、二个或更多的连续三张同牌
		cbCardValue = CalculateCardValue(3, 4, map);
		break;
	case CARD_TYPE_AIRPLANE_ONE_T:		//飞机、三顺＋同数量的单牌
		cbCardValue = CalculateCardValueEx(3, 4, map);
		break;
	case CARD_TYPE_AIRPLANE_PAIR_T:		//飞机、三顺＋同数量的对牌
		cbCardValue = CalculateCardValue(3, map);
		break;
	case CARD_TYPE_BOMB_T:				//四张同牌、炸弹
	case CARD_TYPE_FOUR_ONE_T:			//四带一
	case CARD_TYPE_FOUR_TWO_T:			//四带二、带两张单张或一对
		cbCardValue = CalculateCardValue(4, map);
		break;
	case CARD_TYPE_FOUR_PAIR_T:			//四带二、两队
		//cbCardValue = CalculateCardValue(4, map);
		break;
	default:
		break;
	}

	//四带二、两队 特殊处理
	if (nCardType == CARD_TYPE_FOUR_PAIR_T)
	{
		std::map<BYTE, BYTE>::iterator v;
		vector<BYTE> vec;
		//搜寻
		v = map.begin();
		while (v != map.end()) {
			if (4 == v->second)
				vec.push_back(v->first);
			v++;
		}
		//排序
		SortCard(vec);
		//取值
		cbCardValue = CardValue(vec[0]);
		if (vec.size() == 2)
			cbCardValue = CardValue(vec[1]);
	}

	TRACE("牌眼 = %d \n", cbCardValue);
	return cbCardValue;
}
BYTE TableFrameSinkZhiPai::CalculateCardValue(int tmp, map<BYTE, BYTE>& map)
{
	vector<BYTE> vec;
	//搜寻
	std::map<BYTE, BYTE>::iterator v;
	v = map.begin();
	while (v != map.end()) {
		if (tmp == v->second)
			vec.push_back(v->first);
		v++;
	}
	//排序
	SortCard(vec);
	//取值
	return CardValue(vec[0]);
}
BYTE TableFrameSinkZhiPai::CalculateCardValue(int tmp, int tmp2, map<BYTE, BYTE>& map)
{
	vector<BYTE> vec;
	//搜寻
	std::map<BYTE, BYTE>::iterator v;
	v = map.begin();
	while (v != map.end()) {
		if (tmp == v->second || tmp2 == v->second)
			vec.push_back(v->first);
		v++;
	}
	//排序
	SortCard(vec);
	//取值
	return CardValue(vec[0]);
}
BYTE TableFrameSinkZhiPai::CalculateCardValueEx(int tmp, int tmp2, map<BYTE, BYTE>& map)
{
	vector<BYTE> vec;
	//搜寻
	std::map<BYTE, BYTE>::iterator v;
	v = map.begin();
	while (v != map.end()) {
		if (tmp == v->second || tmp2 == v->second)
			vec.push_back(v->first);
		v++;
	}

	//排序
	SortCard(vec);

	for (BYTE i = 0; i < vec.size() - 1; ++i)
	{
		if (vec[i + 1] - vec[i] == 1)
			return CardValue(vec[i]);
	}
	//取值
	return CardValue(vec[0]);
}
BYTE TableFrameSinkZhiPai::CardValue(BYTE Card)
{
	/*
	牌面与牌值对应关系如下:
	3:	  3
	4:	  4
	5:	  5
	6:    6
	7:	  7
	8:	  8
	9:	  9
	10:   10
	J:	  11
	Q:    12
	K:    13
	A:    14
	2:    15
	小王：16
	大王：17
	*/
	if (Card < 0x03)
		Card += 13;
	else if (Card > 0x0d)
		Card += 2;
	return Card;
}
BYTE TableFrameSinkZhiPai::CardValueEx(BYTE Card)
{
	if (Card == 0x0e || Card == 0x0f)
		Card -= 13;
	else if (Card > 0x0f)
		Card -= 2;
	return Card;
}

//校验单顺
bool TableFrameSinkZhiPai::VerifySingle(const BYTE cbCardData[], BYTE cbCardCount)
{
	BYTE cbTmpCard = 0;
	BYTE cbTmpCardEx = 0;
	for (BYTE i = 0; i < cbCardCount - 1; ++i)
	{
		cbTmpCard = CardValue(cbCardData[i]);
		cbTmpCardEx = CardValue(cbCardData[i + 1]);
		if (cbTmpCardEx - cbTmpCard != 1)
			return false;
		if (cbCardData[i + 1] == 0x02 || cbCardData[i] == 0x02)
			return false;
	}
	return true;
}
//校验双顺
bool TableFrameSinkZhiPai::VerifyPair(const BYTE cbCardData[], BYTE cbCardCount)
{
	BYTE cbTmpCard = 0;
	BYTE cbTmpCardEx = 0;
	for (BYTE i = 0; i < cbCardCount - 2; i += 2)
	{
		cbTmpCard = CardValue(cbCardData[i]);
		cbTmpCardEx = CardValue(cbCardData[i + 2]);
		if (cbTmpCardEx - cbTmpCard != 1)
			return false;
		if (cbCardData[i + 2] == 0x02 || cbCardData[i] == 0x02)
			return false;
	}
	return true;
}
//校验三顺
bool TableFrameSinkZhiPai::VerifyThree(const BYTE cbCardData[], BYTE cbCardCount)
{
	BYTE cbTmpCard = 0;
	BYTE cbTmpCardEx = 0;
	for (BYTE i = 0; i < cbCardCount - 3; i += 3)
	{
		cbTmpCard = CardValue(cbCardData[i]);
		cbTmpCardEx = CardValue(cbCardData[i + 3]);
		if (cbTmpCardEx - cbTmpCard != 1)
			return false;
		if (cbCardData[i + 3] == 0x02 || cbCardData[i] == 0x02)
			return false;
	}
	return true;
}
//校验飞机
bool TableFrameSinkZhiPai::VerifyAirplane(map<BYTE, BYTE>& map)
{
	vector<BYTE> vec;
	//找出三张
	std::map<BYTE, BYTE>::iterator v;
	v = map.begin();
	while (v != map.end()) {
		if (v->second >= 3)
			vec.push_back(v->first);
		v++;
	}
	//排序
	SortCard(vec);
	//校验
	BYTE cbTmpCard = 0;
	BYTE cbTmpCardEx = 0;
	for (BYTE i = 0; i < vec.size() - 1; ++i)
	{
		cbTmpCard = CardValue(vec[i]);
		cbTmpCardEx = CardValue(vec[i + 1]);
		if (cbTmpCardEx - cbTmpCard != 1)
			return false;
		if (vec[i + 1] == 0x02 || vec[i] == 0x02)
			return false;
	}

	return true;
}
bool TableFrameSinkZhiPai::VerifyAirplaneEx(map<BYTE, BYTE>& map)
{
	vector<BYTE> vec;
	//找出三张
	std::map<BYTE, BYTE>::iterator v;
	v = map.begin();
	while (v != map.end()) {
		if (v->second >= 3)
			vec.push_back(v->first);
		v++;
	}
	//排序
	SortCard(vec);

	bool bIsOk = true;

	//校验
	BYTE cbTmpCard = 0;
	BYTE cbTmpCardEx = 0;
	for (BYTE i = 1; i < vec.size() - 1; ++i)
	{
		cbTmpCard = CardValue(vec[i]);
		cbTmpCardEx = CardValue(vec[i + 1]);
		if (cbTmpCardEx - cbTmpCard != 1)
			bIsOk = false;
		if (vec[i + 1] == 0x02 || vec[i] == 0x02)
			bIsOk = false;
	}
	if (bIsOk)
		return bIsOk;
	else
	{
		bIsOk = true;
		for (BYTE i = 0; i < vec.size() - 2; ++i)
		{
			cbTmpCard = CardValue(vec[i]);
			cbTmpCardEx = CardValue(vec[i + 1]);
			if (cbTmpCardEx - cbTmpCard != 1)
				bIsOk = false;
			if (vec[i + 1] == 0x02 || vec[i] == 0x02)
				bIsOk = false;
		}
	}
	return bIsOk;
}

//校验同牌 必须返回个数
BYTE TableFrameSinkZhiPai::VerifyMap(map<BYTE, BYTE>& map, int tmp)
{
	std::map<BYTE, BYTE>::iterator v;
	BYTE num = 0;
	v = map.begin();
	while (v != map.end()) {
		if (tmp == v->second)
			num++;
		v++;
	}

	return num;
}
BYTE TableFrameSinkZhiPai::VerifyMap(map<BYTE, BYTE>& map, int tmp, int tmp2)
{
	std::map<BYTE, BYTE>::iterator v;
	BYTE num = 0;
	v = map.begin();
	while (v != map.end()) {
		if (tmp == v->second || tmp2 == v->second)
			num++;
		v++;
	}

	return num;
}


//玩家可操作类型判断
WORD TableFrameSinkZhiPai::JudgeOperateType(WORD wChairID)
{
	//BYTE cbHandCardCount = m_cbCardIndex[wChairID].size();
	//if (cbHandCardCount < m_struOutCard.cbOutCardCount)
	//	return OPERATE_MASK_NOOUT;

	//手牌转换
	BYTE cbHandCard[MAX_HANDVALUE_NUM] = { 0 };
	std::list<BYTE>::iterator listItor;
	listItor = m_cbCardIndex[wChairID].begin();
	while (listItor != m_cbCardIndex[wChairID].end()) {
		cbHandCard[*listItor & 0x0f]++;
		listItor++;
	}

	//清空上次提示信息
	m_cbHintNum = 0;
	m_cbCurrentHintNum = 0;
	ZeroMemory(m_cbHintCard, sizeof(m_cbHintCard));

	switch (m_struOutCard.cbOutCardType)
	{
	case CARD_TYPE_SINGLE_T:				//单张
	{
		for (BYTE i = 1; i <= 4; ++i)
			HintSignle(cbHandCard, i);
		break;
	}
	case CARD_TYPE_PAIR_T:				//对子
	{
		for (BYTE i = 2; i <= 4; ++i)
			HintPair(cbHandCard, i);
		break;
	}
	case CARD_TYPE_THREE_T:				//三张同牌
	{
		for (BYTE i = 3; i <= 4; ++i)
			HintThree(cbHandCard, i);
		break;
	}
	case CARD_TYPE_SINGLE_STRAIGHT_T:		//单顺、五张或更多的连续单牌
	{
		for (BYTE i = 1; i <= 4; ++i)
			HintSignleStraight(cbHandCard, i);
		break;
	}
	case CARD_TYPE_PAIR_STRAIGHT_T:		//双顺、三对或更多的连续对牌
	{
		for (BYTE i = 2; i <= 4; ++i)
			HintPairStraight(cbHandCard, i);
		break;
	}
	case CARD_TYPE_AIRPLANE_T:			//三顺、二个或更多的连续三张同牌
	{
		for (BYTE i = 3; i <= 4; ++i)
			HintThreeStraight(cbHandCard, i);
		break;
	}
	case CARD_TYPE_THREE_ONE_T:			//三带一
	{
		for (BYTE i = 3; i <= 4; ++i)
			HintThreeOne(cbHandCard, i);
		break;
	}
	case CARD_TYPE_THREE_PAIR_T:			//三带一对
	{
		for (BYTE i = 3; i <= 4; ++i)
			HintThreePair(cbHandCard, i);
		break;
	}
	case CARD_TYPE_FOUR_ONE_T:			//四带一
	{
		HintFourOne(cbHandCard);
		break;
	}
	case CARD_TYPE_FOUR_TWO_T:			//四带二、带两张单张
	{
		HintFourTwo(cbHandCard);
		break;
	}
	case CARD_TYPE_FOUR_PAIR_T:			//四带二、一对或两队
	{
		HintFourPair(cbHandCard);
		break;
	}
	case CARD_TYPE_AIRPLANE_ONE_T:		//飞机、三顺＋同数量的单牌
	{
		for (BYTE i = 3; i <= 4; ++i)
			HintAirplaneOne(cbHandCard, i);
			//HintAirplaneOne(cbHandCard, i);
		break;
	}
	case CARD_TYPE_AIRPLANE_PAIR_T:		//飞机、三顺＋同数量的对牌
	{
		for (BYTE i = 3; i <= 4; ++i)
			HintAirplanePair(cbHandCard, i);
		break;
	}
	default:
		break;
	}
	TRACE("提示种类数(不带炸弹) m_cbHintNum = %d \n", m_cbHintNum);

	//炸弹
	if (m_struOutCard.cbOutCardType > CARD_TYPE_BOMB_T)
		HintBomb(cbHandCard);
	else if (m_struOutCard.cbOutCardType == CARD_TYPE_BOMB_T)
		HintBomb(cbHandCard, 4);

	WORD wOperateType = 0;
	wOperateType |= OPERATE_MASK_PASS;
	wOperateType |= OPERATE_MASK_HINT;
	wOperateType |= OPERATE_MASK_OUT;
	TRACE("提示种类数 m_cbHintNum = %d \n", m_cbHintNum);
	if (m_cbHintNum > 0)
		return wOperateType;
	else
		return OPERATE_MASK_NOOUT;
}
//出牌提示
void TableFrameSinkZhiPai::HintSignle(BYTE* cbHandCard, int tmp)
{
	BYTE cbValueIndex = 0;
	for (BYTE i = 1; i < MAX_HANDVALUE_NUM; ++i)
	{
		cbValueIndex = g_cbValueIndex[i];
		if (CardValue(cbValueIndex) > m_struOutCard.cbOutCardValue && cbHandCard[cbValueIndex] == tmp)
		{
			m_cbHintCard[m_cbHintNum][cbValueIndex]++;
			++m_cbHintNum;
		}
	}

}
void TableFrameSinkZhiPai::HintPair(BYTE* cbHandCard, int tmp)
{
	BYTE cbValueIndex = 0;
	for (BYTE i = 1; i < MAX_HANDVALUE_NUM; ++i)
	{
		cbValueIndex = g_cbValueIndex[i];
		if (CardValue(cbValueIndex) > m_struOutCard.cbOutCardValue && cbHandCard[cbValueIndex] == tmp)
		{
			m_cbHintCard[m_cbHintNum][cbValueIndex] += 2;
			++m_cbHintNum;
		}
	}
}
void TableFrameSinkZhiPai::HintThree(BYTE* cbHandCard, int tmp)
{
	BYTE cbValueIndex = 0;
	for (BYTE i = 1; i < MAX_HANDVALUE_NUM; ++i)
	{
		cbValueIndex = g_cbValueIndex[i];
		if (CardValue(cbValueIndex) > m_struOutCard.cbOutCardValue && cbHandCard[cbValueIndex] == tmp)
		{
			m_cbHintCard[m_cbHintNum][cbValueIndex] += 3;
			++m_cbHintNum;
		}
	}
}
void TableFrameSinkZhiPai::HintBomb(BYTE* cbHandCard, int tmp)
{
	BYTE cbValueIndex = 0;
	for (BYTE i = 1; i < MAX_HANDVALUE_NUM; ++i)
	{
		cbValueIndex = g_cbValueIndex[i];
		if (CardValue(cbValueIndex) > m_struOutCard.cbOutCardValue && cbHandCard[cbValueIndex] == tmp)
		{
			m_cbHintCard[m_cbHintNum][cbValueIndex] += 4;
			++m_cbHintNum;
		}
	}

	if (cbHandCard[14] == 1 && cbHandCard[15] == 1)
	{
		m_cbHintCard[m_cbHintNum][14]++;
		m_cbHintCard[m_cbHintNum][15]++;
		++m_cbHintNum;
	}
}
void TableFrameSinkZhiPai::HintBomb(BYTE* cbHandCard)
{
	BYTE cbValueIndex = 0;
	for (BYTE i = 1; i < MAX_HANDVALUE_NUM; ++i)
	{
		cbValueIndex = g_cbValueIndex[i];
		if (cbHandCard[cbValueIndex] == 4)
		{
			m_cbHintCard[m_cbHintNum][cbValueIndex] += 4;
			++m_cbHintNum;
		}
	}

	if (cbHandCard[14] == 1 && cbHandCard[15] == 1)
	{
		m_cbHintCard[m_cbHintNum][14]++;
		m_cbHintCard[m_cbHintNum][15]++;
		++m_cbHintNum;
	}
}
void TableFrameSinkZhiPai::HintSignleStraight(BYTE* cbHandCard, int tmp)
{
	bool bIsOk = true;
	BYTE cbValueIndex = 0;
	for (BYTE i = 1; i < MAX_HANDVALUE_NUM; ++i)
	{
		cbValueIndex = g_cbValueIndex[i];
		if (CardValue(cbValueIndex) > m_struOutCard.cbOutCardValue && cbHandCard[cbValueIndex] == tmp)
		{
			bIsOk = true;
			BYTE cbValueIndexEx = 0;
			for (BYTE j = 1; j < m_struOutCard.cbOutCardCount; ++j)
			{
				cbValueIndexEx = g_cbValueIndex[i + j];
				if (CardValue(cbValueIndexEx) > 14 || cbHandCard[cbValueIndexEx] < 1)
				{
					bIsOk = false;
					break;
				}
			}

			if (bIsOk)
			{
				cbValueIndexEx = 0;
				for (BYTE j = 0; j < m_struOutCard.cbOutCardCount; ++j)
				{
					cbValueIndexEx = g_cbValueIndex[i + j];
					m_cbHintCard[m_cbHintNum][cbValueIndexEx]++;
				}
				++m_cbHintNum;
			}
		}
	}
}
void TableFrameSinkZhiPai::HintPairStraight(BYTE* cbHandCard, int tmp)
{
	bool bIsOk = true;
	BYTE cbValueIndex = 0;
	for (BYTE i = 1; i < MAX_HANDVALUE_NUM; ++i)
	{
		cbValueIndex = g_cbValueIndex[i];
		if (CardValue(cbValueIndex) > m_struOutCard.cbOutCardValue && cbHandCard[cbValueIndex] == tmp)
		{
			bIsOk = true;
			BYTE cbValueIndexEx = 0;
			for (BYTE j = 1; j < m_struOutCard.cbOutCardCount / 2; ++j)
			{
				cbValueIndexEx = g_cbValueIndex[i + j];
				if (CardValue(cbValueIndexEx) > 14 || cbHandCard[cbValueIndexEx] < 2)
				{
					bIsOk = false;
					break;
				}
			}

			if (bIsOk)
			{
				cbValueIndexEx = 0;
				for (BYTE j = 0; j < m_struOutCard.cbOutCardCount / 2; ++j)
				{
					cbValueIndexEx = g_cbValueIndex[i + j];
					m_cbHintCard[m_cbHintNum][cbValueIndexEx] += 2;
				}
				++m_cbHintNum;
			}
		}
	}
}
void TableFrameSinkZhiPai::HintThreeStraight(BYTE* cbHandCard, int tmp)
{
	bool bIsOk = true;
	BYTE cbValueIndex = 0;
	for (BYTE i = 1; i < MAX_HANDVALUE_NUM; ++i)
	{
		bIsOk = true;
		cbValueIndex = g_cbValueIndex[i];
		if (CardValue(cbValueIndex) > m_struOutCard.cbOutCardValue && cbHandCard[cbValueIndex] == tmp)
		{
			BYTE cbValueIndexEx = 0;
			for (BYTE j = 1; j < m_struOutCard.cbOutCardCount / 3; ++j)
			{
				cbValueIndexEx = g_cbValueIndex[i + j];
				if (CardValue(cbValueIndexEx) > 14 || cbHandCard[cbValueIndexEx] < 3)
				{
					bIsOk = false;
					break;
				}
			}

			if (bIsOk)
			{
				cbValueIndexEx = 0;
				for (BYTE j = 0; j < m_struOutCard.cbOutCardCount / 3; ++j)
				{
					cbValueIndexEx = g_cbValueIndex[i + j];
					m_cbHintCard[m_cbHintNum][cbValueIndexEx] += 3;
				}
				++m_cbHintNum;
			}
		}
	}
}
void TableFrameSinkZhiPai::HintThreeOne(BYTE* cbHandCard, int tmp)
{
	BYTE tmpCard[] = { 0 };
	BYTE cbValueIndex = 0;
	for (BYTE i = 1; i < MAX_HANDVALUE_NUM; ++i)
	{
		tmpCard[0] = 0;
		cbValueIndex = g_cbValueIndex[i];
		if (CardValue(cbValueIndex) > m_struOutCard.cbOutCardValue && cbHandCard[cbValueIndex] == tmp)
		{
			for (BYTE j = 1; j <= 4; ++j)
			{
				if (FindCard(cbHandCard, tmpCard, j, cbValueIndex))
				{
					m_cbHintCard[m_cbHintNum][cbValueIndex] += 3;
					m_cbHintCard[m_cbHintNum][tmpCard[0]] += 1;
					++m_cbHintNum;
					break;
				}
			}
		}
	}
}
void TableFrameSinkZhiPai::HintThreePair(BYTE* cbHandCard, int tmp)
{
	BYTE tmpCard[] = { 0 };
	BYTE cbValueIndex = 0;
	for (BYTE i = 1; i < MAX_HANDVALUE_NUM; ++i)
	{
		tmpCard[0] = 0;
		cbValueIndex = g_cbValueIndex[i];
		if (CardValue(cbValueIndex) > m_struOutCard.cbOutCardValue && cbHandCard[cbValueIndex] == tmp)
		{
			for (BYTE j = 2; j <= 4; ++j)
			{
				if (FindCard(cbHandCard, tmpCard, j, cbValueIndex))
				{
					m_cbHintCard[m_cbHintNum][cbValueIndex] += 3;
					m_cbHintCard[m_cbHintNum][tmpCard[0]] += 2;
					++m_cbHintNum;
					break;
				}
			}
		}
	}
}
void TableFrameSinkZhiPai::HintFourOne(BYTE* cbHandCard)
{
	BYTE tmpCard[] = { 0 };
	BYTE cbValueIndex = 0;
	for (BYTE i = 1; i < MAX_HANDVALUE_NUM; ++i)
	{
		tmpCard[0] = 0;
		cbValueIndex = g_cbValueIndex[i];
		if (CardValue(cbValueIndex) > m_struOutCard.cbOutCardValue && cbHandCard[cbValueIndex] == 4)
		{
			for (BYTE j = 1; j <= 4; ++j)
			{
				if (FindCard(cbHandCard, tmpCard, j, cbValueIndex))
				{
					m_cbHintCard[m_cbHintNum][cbValueIndex] += 4;
					m_cbHintCard[m_cbHintNum][tmpCard[0]]++;
					++m_cbHintNum;
					break;
				}
			}
		}
	}
}
void TableFrameSinkZhiPai::HintFourTwo(BYTE* cbHandCard)
{
	BYTE tmpCard[] = { 0, 0 };
	BYTE cbValueIndex = 0;
	for (BYTE i = 1; i < MAX_HANDVALUE_NUM; ++i)
	{
		tmpCard[0] = tmpCard[1] = 0;
		cbValueIndex = g_cbValueIndex[i];
		if (CardValue(cbValueIndex) > m_struOutCard.cbOutCardValue && cbHandCard[cbValueIndex] == 4)
		{
			BYTE tmp = FindCard(cbHandCard, 2, tmpCard, 1, cbValueIndex);
			if (tmp == 2)
			{
				m_cbHintCard[m_cbHintNum][cbValueIndex] += 4;
				m_cbHintCard[m_cbHintNum][tmpCard[0]]++;
				m_cbHintCard[m_cbHintNum][tmpCard[1]]++;
				++m_cbHintNum;
			}
			else
			{
				for (BYTE j = 2; j < 4; ++j)
				{
					if (FindCard(cbHandCard, tmpCard, j, cbValueIndex))
					{
						m_cbHintCard[m_cbHintNum][cbValueIndex] += 4;
						m_cbHintCard[m_cbHintNum][tmpCard[0]] += 2;
						++m_cbHintNum;
						break;
					}
				}
			}
		}
	}
}
void TableFrameSinkZhiPai::HintFourPair(BYTE* cbHandCard)
{
	BYTE tmpCard[] = { 0, 0 };
	BYTE cbValueIndex = 0;
	for (BYTE i = 1; i < MAX_HANDVALUE_NUM; ++i)
	{
		tmpCard[0] = tmpCard[1] = 0;
		cbValueIndex = g_cbValueIndex[i];
		if (CardValue(cbValueIndex) > m_struOutCard.cbOutCardValue && cbHandCard[cbValueIndex] == 4)
		{
			if (FindCard(cbHandCard, 2, tmpCard, 2, cbValueIndex))
			{
				m_cbHintCard[m_cbHintNum][cbValueIndex] += 4;
				m_cbHintCard[m_cbHintNum][tmpCard[0]] += 2;
				m_cbHintCard[m_cbHintNum][tmpCard[1]] += 2;
				++m_cbHintNum;
			}
			else if (FindCard(cbHandCard, tmpCard, 4, cbValueIndex))
			{
				m_cbHintCard[m_cbHintNum][cbValueIndex] += 4;
				m_cbHintCard[m_cbHintNum][tmpCard[0]] += 4;
				++m_cbHintNum;
			}
		}
	}
}
void TableFrameSinkZhiPai::HintAirplaneOne(BYTE* cbHandCard, int tmp)
{
	BYTE num = 0;
	switch (m_struOutCard.cbOutCardCount)
	{
	case 8:		num = 2;
		break;
	case 12:	num = 3;
		break;
	case 16:	num = 4;
		break;
	case 20:	num = 5;
		break;
	default:
		break;
	}

	bool bIsOk = true;
	BYTE TmpHandCard[MAX_HANDVALUE_NUM] = { 0 };
	BYTE tmpCard[5] = { 0 };
	BYTE cbValueIndex = 0;
	for (BYTE i = 1; i < MAX_HANDVALUE_NUM; ++i)
	{
		cbValueIndex = g_cbValueIndex[i];
		if (CardValue(cbValueIndex) > m_struOutCard.cbOutCardValue && cbHandCard[cbValueIndex] == tmp)
		{
			bIsOk = true;
			BYTE cbValueIndexEx = 0;
			for (BYTE j = 1; j < num; ++j)
			{
				cbValueIndexEx = g_cbValueIndex[i + j];
				if (CardValue(cbValueIndexEx) > 14 || cbHandCard[cbValueIndexEx] < 3)
				{
					bIsOk = false;
					break;
				}
			}

			if (bIsOk)
			{
				memcpy(TmpHandCard, cbHandCard, MAX_HANDVALUE_NUM*sizeof(BYTE));
				for (BYTE k = 0; k < num; ++k)
				{
					cbValueIndexEx = g_cbValueIndex[i + k];
					TmpHandCard[cbValueIndexEx] -= 3;
				}

				if (FindCardALL(TmpHandCard, num, tmpCard, 1, 0) < num)
					continue;

				BYTE tmp = 0;
				for (BYTE k = 0; k < num; ++k)
				{
					cbValueIndexEx = g_cbValueIndex[i + k];
					m_cbHintCard[m_cbHintNum][cbValueIndexEx] += 3;
					tmp = tmpCard[k];
					m_cbHintCard[m_cbHintNum][tmp]++;
				}
				++m_cbHintNum;
			}
		}
	}
}
void TableFrameSinkZhiPai::HintAirplanePair(BYTE* cbHandCard, int tmp)
{
	BYTE num = 0;
	switch (m_struOutCard.cbOutCardCount)
	{
	case 10:	num = 2;
		break;
	case 15:	num = 3;
		break;
	case 20:	num = 4;
		break;
	default:
		break;
	}

	bool bIsOk = true;
	BYTE TmpHandCard[MAX_HANDVALUE_NUM] = { 0 };
	BYTE tmpCard[4] = { 0 };
	BYTE cbValueIndex = 0;
	for (BYTE i = 1; i < MAX_HANDVALUE_NUM; ++i)
	{
		cbValueIndex = g_cbValueIndex[i];
		if (CardValue(cbValueIndex) > m_struOutCard.cbOutCardValue && cbHandCard[cbValueIndex] == tmp)
		{
			bIsOk = true;
			BYTE cbValueIndexEx = 0;
			for (BYTE j = 1; j < num; ++j)
			{
				cbValueIndexEx = g_cbValueIndex[i + j];
				if (CardValue(cbValueIndexEx) > 14 || cbHandCard[cbValueIndexEx] < 3)
				{
					bIsOk = false;
					break;
				}
			}

			if (bIsOk)
			{
				memcpy(TmpHandCard, cbHandCard, MAX_HANDVALUE_NUM*sizeof(BYTE));
				for (BYTE k = 0; k < num; ++k)
				{
					cbValueIndexEx = g_cbValueIndex[i + k];
					TmpHandCard[cbValueIndexEx] -= 3;
				}

				if (FindCardALLPair(TmpHandCard, num, tmpCard, 2, 0) < num)
					continue;

				BYTE tmp = 0;
				for (BYTE k = 0; k < num; ++k)
				{
					cbValueIndexEx = g_cbValueIndex[i + k];
					m_cbHintCard[m_cbHintNum][cbValueIndexEx] += 3;
					tmp = tmpCard[k];
					m_cbHintCard[m_cbHintNum][tmp] += 2;
				}
				++m_cbHintNum;
			}
		}
	}
}

bool TableFrameSinkZhiPai::FindCard(BYTE* cbHandCard, BYTE* result, int tmp, BYTE excpet)
{
	BYTE cbValueIndex = 0;
	for (BYTE i = 1; i < MAX_HANDVALUE_NUM; ++i)
	{
		cbValueIndex = g_cbValueIndex[i];
		if (excpet == cbValueIndex) continue;
		if (cbHandCard[cbValueIndex] == tmp)
		{
			result[0] = cbValueIndex;
			return true;
		}
	}
	return false;
}
bool TableFrameSinkZhiPai::FindCard(BYTE* cbHandCard, BYTE num, BYTE* result, int tmp, BYTE excpet)
{
	int index = 0;
	BYTE cbValueIndex = 0;
	for (BYTE i = 1; i < MAX_HANDVALUE_NUM; ++i)
	{
		cbValueIndex = g_cbValueIndex[i];
		if (excpet == cbValueIndex) continue;
		if (cbHandCard[cbValueIndex] >= tmp)
		{
			result[index] = cbValueIndex;
			++index;
		}

		if (index == num)
			return true;
	}
	return false;
}
BYTE TableFrameSinkZhiPai::FindCardALL(BYTE* cbHandCard, BYTE num, BYTE* result, int tmp, BYTE excpet)
{
	BYTE index = 0;
	BYTE cbValueIndex = 0;
	for (BYTE i = tmp; i < 4; ++i)
	{
		BYTE cbValueIndexEx = 0;
		for (BYTE j = 1; j < MAX_HANDVALUE_NUM; ++j)
		{
			cbValueIndexEx = g_cbValueIndex[j];
			if (excpet == cbValueIndexEx) continue;
			if (cbHandCard[cbValueIndexEx] == i)
			{
				for (BYTE k = 0; k < i; ++k)
				{
					result[index] = cbValueIndexEx;
					++index;

					if (index == num)
						return index;
				}
			}
		}
	}
	return index;
}
BYTE TableFrameSinkZhiPai::FindCardALLPair(BYTE* cbHandCard, BYTE num, BYTE* result, int tmp, BYTE excpet)
{
	BYTE index = 0;
	BYTE cbValueIndex = 0;
	for (BYTE i = tmp; i <= 4; ++i)
	{
		BYTE cbValueIndexEx = 0;
		for (BYTE j = 1; j < MAX_HANDVALUE_NUM; ++j)
		{
			cbValueIndexEx = g_cbValueIndex[j];
			if (excpet == cbValueIndexEx) continue;
			if (cbHandCard[cbValueIndexEx] == i)
			{
				if (i == 4)
				{
					for (BYTE k = 0; k < 2; ++k)
					{
						result[index] = cbValueIndexEx;
						++index;

						if (index == num)
							return index;
					}
				}
				else
				{
					result[index] = cbValueIndexEx;
					++index;

					if (index == num)
						return index;
				}
			}
		}
	}
	return index;
}

//删除扑克
bool TableFrameSinkZhiPai::RemoveCard(WORD wChairId, const BYTE cbCardData[], BYTE cbCardCount)
{
	list<BYTE> list(m_cbCardIndex[wChairId]);
	std::list<BYTE>::iterator v;
	bool bIsFind = false;
	for (BYTE i = 0; i < cbCardCount; ++i)
	{
		bIsFind = false;
		v = list.begin();
		while (v != list.end()) {
			if (*v == cbCardData[i])
			{
				bIsFind = true;
				list.erase(v);
				break;
			}
			v++;
		}
		if (!bIsFind)
			return false;
	}

	swap(m_cbCardIndex[wChairId], list);
	return true;
}
//牌值转换
void TableFrameSinkZhiPai::SwitchCardData(list<BYTE> list, BYTE* ByteArray)
{
	std::list<BYTE>::iterator listItor;
	int index = 0;
	listItor = list.begin();
	while (listItor != list.end()) {
		ByteArray[index] = *listItor;
		++index;
		listItor++;
	}
}
//计算牌数
BYTE TableFrameSinkZhiPai::GetCardCount(BYTE* cbHandCard, BYTE maxNum)
{
	for (BYTE i = 1; i <= maxNum; ++i)
	{
		if (cbHandCard[i] == 0)
			return i;
	}
	return maxNum;
}
//去花色排序
void TableFrameSinkZhiPai::SortCard(BYTE cbCardData[], BYTE cbCardCount)
{
	BYTE tmp = 0;
	for (BYTE i = 0; i < cbCardCount; ++i)
	{
		cbCardData[i] &= 0x0f;
		tmp = cbCardData[i];
		cbCardData[i] = CardValue(tmp);
	}

	sort(cbCardData, cbCardData + cbCardCount);

	for (BYTE i = 0; i < cbCardCount; ++i)
	{
		tmp = cbCardData[i];
		cbCardData[i] = CardValueEx(tmp);
	}
}
void TableFrameSinkZhiPai::SortCard(vector<BYTE>& vec)
{
	std::vector<BYTE>::iterator v;
	v = vec.begin();
	while (v != vec.end()) {
		*v = CardValue(*v);
		v++;
	}
	sort(vec.begin(), vec.end());
	v = vec.begin();
	while (v != vec.end()) {
		*v = CardValueEx(*v);
		v++;
	}
}


//玩家相对分数计算
void TableFrameSinkZhiPai::CalculateScore(WORD wChairId)
{
	WORD wOtherUserA = (m_wBankerUser + 1) % m_cbPlayerNum;
	WORD wOtherUserB = (m_wBankerUser + 2) % m_cbPlayerNum;
	m_lGameScore[wOtherUserA] = GetPersonalScore(wOtherUserA, m_gameConfig.wDiScore);
	if (m_gameConfig.winChoice != 0)
	{
		if (m_lGameScore[wOtherUserA] > m_wFengding)
			m_lGameScore[wOtherUserA] = m_wFengding;
	}
	m_lGameScore[wOtherUserB] = GetPersonalScore(wOtherUserB, m_gameConfig.wDiScore);
	if (m_gameConfig.winChoice != 0)
	{
		if (m_lGameScore[wOtherUserB] > m_wFengding)
			m_lGameScore[wOtherUserB] = m_wFengding;
	}
	m_lGameScore[m_wBankerUser] = m_lGameScore[wOtherUserA] + m_lGameScore[wOtherUserB];
	if (wChairId == m_wBankerUser)
	{
		m_lGameScore[wOtherUserA] = 0 - m_lGameScore[wOtherUserA];
		m_lGameScore[wOtherUserB] = 0 - m_lGameScore[wOtherUserB];
		m_cbVictories[m_wBankerUser]++;
	}
	else
	{
		m_lGameScore[m_wBankerUser] = 0 - m_lGameScore[m_wBankerUser];
		m_cbVictories[wOtherUserA]++;
		m_cbVictories[wOtherUserB]++;
	}
	/*
	WORD wOtherUserA = (m_wBankerUser + 1) % m_cbPlayerNum;
	WORD wOtherUserB = (m_wBankerUser + 2) % m_cbPlayerNum;
	double tmpRatio = 0.0;
	if (wChairId == m_wBankerUser)
	{
	m_lGameScore[m_wBankerUser] = GetPersonalScore(m_wBankerUser, m_gameConfig.wDiScore);
	m_lGameScore[wOtherUserA] = GetPersonalScore(wOtherUserA, m_gameConfig.wDiScore);
	m_lGameScore[wOtherUserB] = GetPersonalScore(wOtherUserB, m_gameConfig.wDiScore);
	tmpRatio = (double)m_lGameScore[wOtherUserA] / (double)(m_lGameScore[wOtherUserA] + m_lGameScore[wOtherUserB]);
	if (m_lGameScore[m_wBankerUser] < m_lGameTatolScore[m_wBankerUser])
	{
	if (m_lGameScore[wOtherUserA] > m_lGameTatolScore[wOtherUserA])
	m_lGameScore[wOtherUserA] = m_lGameTatolScore[wOtherUserA];
	if (m_lGameScore[wOtherUserB] > m_lGameTatolScore[wOtherUserB])
	m_lGameScore[wOtherUserB] = m_lGameTatolScore[wOtherUserB];
	m_lGameScore[m_wBankerUser] = m_lGameScore[wOtherUserA] + m_lGameScore[wOtherUserB];
	}
	else
	{
	m_lGameScore[wOtherUserA] = (double)m_lGameTatolScore[m_wBankerUser] * tmpRatio;
	m_lGameScore[wOtherUserB] = (double)m_lGameTatolScore[m_wBankerUser] * (1.0 - tmpRatio);
	if (m_lGameScore[wOtherUserA] > m_lGameTatolScore[wOtherUserA])
	m_lGameScore[wOtherUserA] = m_lGameTatolScore[wOtherUserA];
	if (m_lGameScore[wOtherUserB] > m_lGameTatolScore[wOtherUserB])
	m_lGameScore[wOtherUserB] = m_lGameTatolScore[wOtherUserB];
	m_lGameScore[m_wBankerUser] = m_lGameScore[wOtherUserA] + m_lGameScore[wOtherUserB];
	}
	m_lGameScore[wOtherUserA] = 0 - m_lGameScore[wOtherUserA];
	m_lGameScore[wOtherUserB] = 0 - m_lGameScore[wOtherUserB];
	}
	else
	{
	m_lGameScore[m_wBankerUser] = GetPersonalScore(m_wBankerUser, m_gameConfig.wDiScore);
	m_lGameScore[wOtherUserA] = GetPersonalScore(wOtherUserA, m_gameConfig.wDiScore);
	m_lGameScore[wOtherUserB] = GetPersonalScore(wOtherUserB, m_gameConfig.wDiScore);
	tmpRatio = (double)m_lGameScore[wOtherUserA] / (double)(m_lGameScore[wOtherUserA] + m_lGameScore[wOtherUserB]);
	if (m_lGameScore[m_wBankerUser] < m_lGameTatolScore[m_wBankerUser])
	{
	if (m_lGameScore[wOtherUserA] > m_lGameTatolScore[wOtherUserA])
	m_lGameScore[wOtherUserA] = m_lGameTatolScore[wOtherUserA];
	if (m_lGameScore[wOtherUserB] > m_lGameTatolScore[wOtherUserB])
	m_lGameScore[wOtherUserB] = m_lGameTatolScore[wOtherUserB];
	m_lGameScore[m_wBankerUser] = m_lGameScore[wOtherUserA] + m_lGameScore[wOtherUserB];
	}
	else
	{
	m_lGameScore[wOtherUserA] = (double)m_lGameTatolScore[m_wBankerUser] * tmpRatio;
	m_lGameScore[wOtherUserB] = (double)m_lGameTatolScore[m_wBankerUser] * (1.0 - tmpRatio);
	if (m_lGameScore[wOtherUserA] > m_lGameTatolScore[wOtherUserA])
	m_lGameScore[wOtherUserA] = m_lGameTatolScore[wOtherUserA];
	if (m_lGameScore[wOtherUserB] > m_lGameTatolScore[wOtherUserB])
	m_lGameScore[wOtherUserB] = m_lGameTatolScore[wOtherUserB];
	m_lGameScore[m_wBankerUser] = m_lGameScore[wOtherUserA] + m_lGameScore[wOtherUserB];
	}
	m_lGameScore[m_wBankerUser] = 0 - m_lGameScore[m_wBankerUser];
	}
	*/
}
int TableFrameSinkZhiPai::GetPersonalScore(WORD wChairId, int BeiShu)
{
	int nMutualMulriple = MutualMulriple();
	int nPersonMulriple = PersonMulriple(wChairId, nMutualMulriple);
	int Score = nPersonMulriple * BeiShu;

	return Score;
}
//计算公共倍数
int TableFrameSinkZhiPai::MutualMulriple()
{
	int nMutualMulriple = INITIAL_MULTIPLE;
	//TRACE("初始倍数 = %d \n", nMutualMulriple);
	for (BYTE i = 0; i < GAME_PLAY; ++i)
	{
		if ((m_struGameMulriple.cbMingMulriple[i] != 0))
		{
			nMutualMulriple *= m_struGameMulriple.cbMingMulriple[i];
		}
	}
	//TRACE("初始倍数*明牌倍数 = %d \n", nMutualMulriple);
	nMutualMulriple *= pow(2, m_struGameMulriple.cbQiangMulriple);
	//TRACE("初始倍数*明牌倍数*抢地主倍数 = %d \n", nMutualMulriple);
	if (m_struGameMulriple.cbDiPaiMulriple != 0)
		nMutualMulriple *= m_struGameMulriple.cbDiPaiMulriple;
	//TRACE("初始倍数*明牌倍数*抢地主倍数*底牌倍数 = %d \n", nMutualMulriple);
	for (BYTE i = 0; i < GAME_PLAY; ++i)
		nMutualMulriple *= pow(2, m_struGameMulriple.cbBombCount[i]);
	//TRACE("初始倍数*明牌倍数*抢地主倍数*底牌倍数*炸弹倍数 = %d \n", nMutualMulriple);
	nMutualMulriple *= pow(2, m_struGameMulriple.cbSpring);
	//TRACE("初始倍数*明牌倍数*抢地主倍数*底牌倍数*炸弹倍数*春天倍数 = %d \n", nMutualMulriple);
	return nMutualMulriple;
}
//计算个人倍数
int TableFrameSinkZhiPai::PersonMulriple(WORD wChairID, int nMutualMulriple)
{
	if (m_wBankerUser<0 || m_wBankerUser >= 4){
		return 0;
	}
	//公共倍数
	int nPersonMulriple = nMutualMulriple;
	TRACE("公共倍数 = %d \n", nPersonMulriple);
	//地主倍数
	if (m_struGameMulriple.cbMulriple[m_wBankerUser] == 0)
		nPersonMulriple *= 1;
	else
		nPersonMulriple *= m_struGameMulriple.cbMulriple[m_wBankerUser];
	//if (m_struGameMulriple.cbMulriple[wChairID] == 0)
	//	m_struGameMulriple.cbMulriple[wChairID] = 1;
	//nPersonMulriple *= m_struGameMulriple.cbMulriple[wChairID];
	TRACE("公共倍数*地主倍数 = %d \n", nPersonMulriple);
	int nMulriple = 0;
	//农民倍数
	if (wChairID == m_wBankerUser)
	{
		for (BYTE i = 0; i < GAME_PLAY; ++i)
		{
			if (i == m_wBankerUser) continue;
			if (m_struGameMulriple.cbMulriple[i] == 0)
				nMulriple += 1;
			else
				nMulriple += m_struGameMulriple.cbMulriple[i];
			//if (m_struGameMulriple.cbMulriple[i] == 0)
			//	m_struGameMulriple.cbMulriple[i] = 1;
			//nMulriple += m_struGameMulriple.cbMulriple[i];
		}
	}
	else
	{
		if (m_struGameMulriple.cbMulriple[wChairID] == 0)
			nMulriple += 1;
		else
			nMulriple += m_struGameMulriple.cbMulriple[wChairID];
		//if (m_struGameMulriple.cbMulriple[wChairID] == 0)
		//	m_struGameMulriple.cbMulriple[wChairID] = 1;
		//nMulriple += m_struGameMulriple.cbMulriple[wChairID];
	}

	nPersonMulriple *= nMulriple;
	TRACE("公共倍数*地主倍数*农民倍数 = %d \n", nPersonMulriple);
	return nPersonMulriple;
}
//加倍类型
WORD TableFrameSinkZhiPai::GetDoubleType(WORD wChairID)
{
	// if wChairID的豆数 > 8K ; 可加倍1 负责不可加倍0
	if (m_lGameTatolScore[wChairID] >= 8000)
		return 1;
	return 0;
}
//检测春天
bool TableFrameSinkZhiPai::CheckSpring(WORD wChairId)
{
	if (wChairId == m_wBankerUser)
	{
		for (BYTE i = 0; i < GAME_PLAY; ++i)
		{
			if (i == m_wBankerUser) continue;
			if (m_cbOutCount[i] != 0)
				return false;
		}
	}
	else
	{
		if (m_cbOutCount[m_wBankerUser] != 1)
			return false;
	}
	return true;
}

//翻蹲
void TableFrameSinkZhiPai::Transformation(std::vector<std::vector<CardAndColor_T>>& Temp)
{
	bool daiDao = m_gameConfig.winChoice;
	BYTE Card[HANDCARD_NUM_FD] = { 0 };
	for (size_t i = 0; i < m_cbPlayerNum; i++)
	{
		if (m_bIsTwoPlayer && i == 1)continue;
		ZeroMemory(Card,sizeof(Card));
		for (size_t j = 0; j < HANDCARD_NUM_FD; j++)
		{
			std::copy(m_cbCardIndexFD[i], m_cbCardIndexFD[i] + HANDCARD_NUM_FD,Card);
			BYTE tempCard = Card[j] & 0x0f;
			BYTE tempColos = Card[j] & 0xf0;
			Temp[i][tempCard].Value = tempCard;
			Temp[i][tempCard].Num++;

			if (tempColos == 0x00 || tempColos == 0x20)
			{
				Temp[i][tempCard].Black++;
			}
			if (tempColos == 0x10 || tempColos == 0x30)
			{
				Temp[i][tempCard].Red++;
			}
		}

		CalculateScore(daiDao,i, Temp[i]);
	}
	FinalResult();
}

int TableFrameSinkZhiPai::NBombSoure(std::vector<CardAndColor_T> Temp, BYTE Player, bool DaiDao, std::vector<BYTE>& TempCard, std::vector<BYTE>& TempCombination)
{
	std::unordered_map<BYTE, BYTE> DaoMap{{ 4, 1 }, { 5, 2 }, { 6, 3 } };
	std::unordered_map<BYTE, BYTE> NumSoureMap{{ 5, 1 }, { 6, 3 }, { 7, 6 }, { 8, 10 }, { 9, 14 }, { 10, 19 }, { 11, 23 }, { 12, 27 } };
	std::unordered_map<BYTE, BYTE> KingSoureMap{{ 2, 2 }, { 3, 6 }, { 4, 10 } };

	BYTE MinKingNum = 0;
	BYTE MaxKingNum = 0;
	std::vector<BYTE> Tag(0);

	int Dao=0;
	for (size_t j = 0; j < Max_TYPE_FD+1; j++)
	{
		if (Temp[j].Num > 4 && Temp[j].Value != 0x0e && Temp[j].Value != 0x0f)	//5 10 k 三幅起算，但是纯炸弹算法有5张以上的都当炸弹了，所以这样算完之后只可能遗漏三幅和四幅的分数
		{
			Dao += NumSoureMap.find(Temp[j].Num)->second;
			if (DaiDao)
			{
				if (Temp[j].Red > 3)
				{
					Dao += DaoMap.find(Temp[j].Red)->second;
				}
				if (Temp[j].Black > 3)
				{
					Dao += DaoMap.find(Temp[j].Black)->second;
				}
			}
			Tag.push_back(Temp[j].Value);
			TempCombination.push_back(Temp[j].Num);
		}
		if (Temp[j].Value == 0x0e)
		{
			MinKingNum += Temp[j].Num;
		}
		if (Temp[j].Value == 0x0f)
		{
			MaxKingNum += Temp[j].Num;
		}
	}

	//算王
	BYTE KingNum = MinKingNum + MaxKingNum;
	if (KingNum>1)
	{
		Tag.push_back(0x0e);
		Tag.push_back(0x0f);
		TempCombination.push_back(KingNum);
	}

	if (KingNum == 2)
	{
		Dao += KingSoureMap[2];
	}
	if (KingNum == 3)
	{
		Dao += KingSoureMap[3];
		if (DaiDao)Dao += 1;
	}
	if (KingNum == 4)
	{
		Dao += KingSoureMap[4];
		if (DaiDao)Dao += 2;
	}
	
	BYTE m_cbCardIndexFD_Copy[HANDCARD_NUM_FD] = { 0 };
	std::copy(m_cbCardIndexFD[Player], m_cbCardIndexFD[Player] + HANDCARD_NUM_FD, m_cbCardIndexFD_Copy);
	std::sort(m_cbCardIndexFD_Copy, m_cbCardIndexFD_Copy + HANDCARD_NUM_FD, [](BYTE a, BYTE b)
	{
		int valueA = a & 0x0F;
		int valueB = b & 0x0F;
		if (valueA != valueB) return valueA < valueB;
		int suitA = (a & 0xF0) >> 4;
		int suitB = (b & 0xF0) >> 4;
		return suitA < suitB;
	});
	for (size_t i = 0; i < HANDCARD_NUM_FD; i++)
	{
		BYTE cardValue = m_cbCardIndexFD_Copy[i] & 0x0F;
		for (const BYTE& tag : Tag)
		{
			if (cardValue == tag)
			{
				TempCard.push_back(m_cbCardIndexFD_Copy[i]);
			}
		}
	}

	//遗漏的5 10 K 单独处理
	if (Temp[5].Num>2 && Temp[5].Num<5&&
		Temp[0x0a].Num>2 && Temp[0x0a].Num<5 &&
		Temp[0x0d].Num>2 && Temp[0x0d].Num<5)
	{
		int num = min(min(Temp[5].Num, Temp[0x0a].Num), Temp[0x0d].Num);
		if (num == 3)
		{
			Dao += 3;
			K105Grouping(3,Player, TempCard, TempCombination);
		}
		else if (num == 4)
		{
			Dao += 7;
			K105Grouping(4, Player, TempCard, TempCombination);
		}
	}

	return Dao;
}

int TableFrameSinkZhiPai::K105Soure(std::vector<CardAndColor_T> Temp, BYTE Player, bool DaiDao, std::vector<BYTE>& TempCard, std::vector<BYTE>& TempCombination)
{
	std::unordered_map<BYTE, BYTE> K510Soure{ {0,0}, { 3, 3 }, { 4, 7 }, { 5, 11 }, { 6, 15 }, { 7, 19 }, { 8, 23 }, { 9, 27 }, { 10, 31 }, { 11, 35 }, { 12, 39 } };
	BYTE Num5 = 0;
	BYTE Num10 = 0;
	BYTE NumK = 0;
	BYTE MinNum = 0;
	for (size_t j = 0; j < Max_TYPE_FD+1; j++)
	{
		if (Temp[j].Num)
		{
			if (Temp[j].Value == 0x05)Num5 += Temp[j].Num;
			if (Temp[j].Value == 0x0a)Num10 += Temp[j].Num;
			if (Temp[j].Value == 0x0d)NumK += Temp[j].Num;
		}
	}

	if (Num5>2 && Num10 > 2 && NumK > 2)
	{
		MinNum = min(min(Num5, Num10), NumK);
	}

	std::vector<BYTE> TempCard_Copy;
	std::vector<BYTE> TempCombination_Copy;
	K105Grouping(MinNum, Player, TempCard_Copy, TempCombination_Copy);

	for (size_t j = 0; j < Max_TYPE_FD + 1; j++)
	{
		if (Temp[j].Value == 0x05 || Temp[j].Value == 0x0a || Temp[j].Value == 0x0d)
		{
			Temp[j].Num -= MinNum;
			BYTE MinColos = min(Temp[j].Black, Temp[j].Red);//先减颜色少的
			if (MinNum>MinColos)
			{
				min(Temp[j].Black, Temp[j].Red) -= MinColos;
				max(Temp[j].Black, Temp[j].Red) -= (MinNum - MinColos);
			}
			else
			{
				min(Temp[j].Black, Temp[j].Red) -= MinNum;
			}
		}
	}

	int K105S = 0;

	K105S += K510Soure.find(MinNum)->second;

	int Bomb = NBombSoure(Temp, Player, DaiDao,TempCard,TempCombination);

	TempCard.insert(TempCard.end(), TempCard_Copy.begin(), TempCard_Copy.end());
	TempCombination.insert(TempCombination.end(), TempCombination_Copy.begin(), TempCombination_Copy.end());
	
	return K105S + Bomb;
}

void TableFrameSinkZhiPai::K105Grouping(BYTE NumG, BYTE Player, std::vector<BYTE>& TempCard, std::vector<BYTE>& TempCombination)
{
	bool isCardUsed[HANDCARD_NUM_FD] = { 0 };
	BYTE targetValues[3] = { 0x05, 0x0a, 0x0d };

	for (int round = 0; round < NumG; round++)
	{
		bool isRoundComplete = true;

		for (int valIdx = 0; valIdx < 3; valIdx++)
		{
			BYTE targetVal = targetValues[valIdx];
			bool isFound = false;

			for (size_t cardIdx = 0; cardIdx < HANDCARD_NUM_FD; cardIdx++)
			{
				if (isCardUsed[cardIdx]) continue;

				BYTE cardVal = m_cbCardIndexFD[Player][cardIdx] & 0x0F;
				if (cardVal == targetVal)
				{
					TempCard.push_back(m_cbCardIndexFD[Player][cardIdx]);
					isCardUsed[cardIdx] = true;
					isFound = true;
					break;
				}
			}

			if (!isFound)
			{
				isRoundComplete = false;
				break;
			}
		}
		if (isRoundComplete)
		{
			TempCombination.push_back(3);
		}
		else
		{
			break;
		}
	}
}

void TableFrameSinkZhiPai::CalculateScore(bool IsDaiDao,BYTE Player, std::vector<CardAndColor_T> Temp)
{
	std::vector<BYTE> TempNBombCard;
	std::vector<BYTE> TempK105Card;

	std::vector<BYTE> TemoNBombCob;
	std::vector<BYTE> TemoK105Cob;

	int TempNBomb = NBombSoure(Temp, Player, IsDaiDao, TempNBombCard, TemoNBombCob);
	int TempK105 = K105Soure(Temp, Player, IsDaiDao, TempK105Card, TemoK105Cob);

	m_cbDao[Player] = max(TempNBomb, TempK105);

	std::vector<BYTE> srcCard = (TempNBomb > TempK105) ? TempNBombCard : TempK105Card;
	std::vector<BYTE> srcGroup = (TempNBomb > TempK105) ? TemoNBombCob : TemoK105Cob;
	
	std::copy(srcCard.begin(), srcCard.end(), m_cbZhongJiangCardData[Player]);
	std::copy(srcGroup.begin(), srcGroup.end(), m_cbZhongJiangGroup[Player]);

}

void TableFrameSinkZhiPai::FinalResult()
{
	int AllDao = 0;
	for (size_t i = 0; i < m_cbPlayerNum; i++)
	{
		if (m_bIsTwoPlayer && i == 1)continue;
		AllDao += m_cbDao[i];
	}

	for (size_t i = 0; i < m_cbPlayerNum; i++)
	{
		if (m_bIsTwoPlayer && i == 1)continue;
		if (m_bIsTwoPlayer)
		{
			m_cbCurrScore[i] = m_cbDao[i] - (AllDao - m_cbDao[i]);
		}
		else
		{
			m_cbCurrScore[i] = m_cbDao[i] * (m_cbPlayerNum - 1) - (AllDao - m_cbDao[i]);
		}

		m_cbCurrScore[i] *= m_gameConfig.wDiScore;

		m_cbWanJiaTotalScore[i] += m_cbCurrScore[i];
		m_IGameScoureDetail[(m_gameConfig.wHadPlayCount - 1) * 4 + i] = m_cbCurrScore[i];
	}

	int MaxS = max(m_cbCurrScore[3], max(m_cbCurrScore[2], max(m_cbCurrScore[1], m_cbCurrScore[0])));
	BYTE NextB = 0;
	for (size_t i = 0; i < m_cbPlayerNum; i++)
	{
		if (m_bIsTwoPlayer && i == 1)continue;
		if (m_cbCurrScore[i] == MaxS)
		{
			NextB = i;
			m_cbWinCount[i]++;

			/*TCHAR szBuffer[128] = TEXT("");
			_sntprintf(szBuffer, CountArray(szBuffer), TEXT("这是第%d局，玩家%d 赢了 他的赢局为： %d"), m_playGameNum, i, m_cbWinCount[i]);
			CTraceService::TraceString(szBuffer, TraceLevel_Warning);*/

			m_WinPlayNum++;
		}
	}

	if (m_WinPlayNum>1)
	{
		if (m_bIsTwoPlayer)
		{
			m_wNextBankerUser = (m_wBankerUser + 2) % 4;
		}
		else
		{
			m_wNextBankerUser = (m_wBankerUser + 1) % 4;
		}
	}
	else
	{
		m_wNextBankerUser = NextB;
	}
}

