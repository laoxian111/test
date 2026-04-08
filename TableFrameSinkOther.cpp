#include "StdAfx.h"
#include "TableFrameSinkOther.h"
#include <algorithm>
#include <set>

CTableFrameSinkOther::CTableFrameSinkOther()
{
	m_pITableFrame = nullptr;
	m_pGameServiceOption = nullptr;

	ZeroMemory(&m_gameConfig,sizeof(m_gameConfig));	
	for (int i = 0; i < GAME_PLAYER; ++i)
		m_lUserTmpScore[i] = TEMP_MAX_SCORE;	//用户临时积分

	bIsNiao = false;

	//最大牌数
	m_cbCardNum = MAX_REPERTORY_DD;

	// 开局状态
	ZeroMemory(m_IsStatus, sizeof(m_IsStatus));
	ZeroMemory(m_niaowang, sizeof(m_niaowang));
	ZeroMemory(m_JiangPai, sizeof(m_JiangPai));
	ZeroMemory(m_cbUserYouShu, sizeof(m_cbUserYouShu));
	ZeroMemory(m_cbWinCount, sizeof(m_cbWinCount));
	ZeroMemory(m_LiangZha, sizeof(m_LiangZha));
	ZeroMemory(m_isJieFeng, sizeof(m_isJieFeng));
	ZeroMemory(m_IsJiaoDu, sizeof(m_IsJiaoDu));
	
	m_cbYouShu = 0;
	m_IsJiaoDuNum = 0;
	m_IsStart = true;
	//游戏回放
	m_bReplayRecordStart = false;

	//单局游戏标识
	m_wCurrentUser = INVALID_CHAIR;
	m_wCurrentOperate = 0;
	m_nGameStatus = GAME_STATUS_NOTSTART;

	//清空手牌数组
	ZeroMemory(m_cbCardData, sizeof(m_cbCardData));
	ZeroMemory(m_cbCardIndex, sizeof(m_cbCardIndex));
	//ZeroMemory(m_cbResponse, sizeof(m_cbResponse));
	for (size_t i = 0; i < 4; i++)
	{
		m_cbResponse[i] = 3;
	}

	ZeroMemory(m_cbOutCardUserFlag, sizeof(m_cbOutCardUserFlag));
	ZeroMemory(&m_struOutCard, sizeof(m_struOutCard));
	m_listOutCard.clear();
	ZeroMemory(&m_cbOutCount, sizeof(m_cbOutCount));

	for (size_t i = 0; i < 4; i++)
	{
		m_CardDataNum[i] = 27;
	}
	m_Card510k.insert({ { 0x05, 0 }, { 0x0A, 0 }, { 0x0d, 0 } });

	//出牌提示
	m_cbHintNum = 0;
	m_cbCurrentHintNum = 0;
	ZeroMemory(m_cbHintCard, sizeof(m_cbHintCard));

	m_cbHintNum_Show = 0;
	m_cbCurrentHintNum_Show = 0;
	ZeroMemory(m_cbHintCard_Show, sizeof(m_cbHintCard_Show));

	//发牌信息
	m_cbLeftCardCount = 0;
	ZeroMemory(m_cbRepertoryCard, sizeof(m_cbRepertoryCard));
	CardTool::OnParseConfig(L"cfg.ini");

	//memset(m_Fenzu, 255, sizeof(m_Fenzu));
	//分数计算
	ZeroMemory(m_TanPai, sizeof(m_TanPai));
	ZeroMemory(m_Niao, sizeof(m_Niao));
	ZeroMemory(m_Jiang, sizeof(m_Jiang));
	ZeroMemory(m_Bomb, sizeof(m_Bomb));
	ZeroMemory(m_PaiMing, sizeof(m_PaiMing));
	ZeroMemory(m_Tong, sizeof(m_Tong));
	ZeroMemory(m_GameTong, sizeof(m_GameTong));
	ZeroMemory(m_IGameScoureDetail, sizeof(m_IGameScoureDetail));
	ZeroMemory(playerbomb, sizeof(playerbomb));
	m_jiesansuanjiang = 0;
	m_wuzhabuda = 0;
	m_dingjubuda =0;
	m_mingduiyou =0;
	m_andu = 0;
	m_Quankai = 0;
	m_fengding = 0;
	m_Bajiang = 0;
	m_jiefeng = 0;
	m_ma =0;
	m_yuanzha = 0;
	WuzhaOver = false;
	ZeroMemory(m_boom, sizeof(m_boom));
	ZeroMemory(TempWin, sizeof(TempWin));
	ZeroMemory(DingPlay, sizeof(DingPlay));
	ZeroMemory(&m_OperateResult, sizeof(CMD_S_GT_OperateNotify_DD));
	DingJuCount = 0;
	ZeroMemory(DXoverOptions, sizeof(DXoverOptions));
	ZeroMemory(maCard, sizeof(maCard));
	ZeroMemory(maSoure, sizeof(maSoure));
	ZeroMemory(m_IsWin, sizeof(m_IsWin));
	ZeroMemory(temp_yuan, sizeof(temp_yuan));
	ZeroMemory(WuZhaPlay, sizeof(WuZhaPlay));
	for (int i = 0; i < 4; ++i)
	{
		m_is510kboom[i] = false;
		m_isbajiang = false;
		m_bajiang[i] = false;
		TempWinnum[i] = true;
	}

	m_IsJiaoDuPlay = false;
	m_CurrentJiaoDu = m_wBankerUser;
	m_NextJiaoDu = m_wBankerUser;
	m_friendCard = 0;
	IsDingJu = false;
}

CTableFrameSinkOther::~CTableFrameSinkOther(void)
{
	m_listOutCard.clear();
}

//接口查询
void * CTableFrameSinkOther::QueryInterface(const IID & Guid, DWORD dwQueryVer)
{
	if ((Guid == IID_ITableFrameSink) && (InterfaceVersionCompare(dwQueryVer, VER_ITableFrameSinkZhiPai)))
		return static_cast<ITableFrameSink *>(this);
	QUERYINTERFACE(ITableUserAction, Guid, dwQueryVer);
	if ((Guid == IID_IUnknownEx) && (InterfaceVersionCompare(dwQueryVer, VER_IUnknownEx)))
		return static_cast<IUnknownEx *>(static_cast<ITableFrameSink *>(this));
	return NULL;
}

//初始化
bool CTableFrameSinkOther::Initialization(IUnknownEx * pIUnknownEx)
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
VOID CTableFrameSinkOther::RepositionSink()
{
	// 开局状态
	ZeroMemory(m_IsStatus, sizeof(m_IsStatus));
	ZeroMemory(m_niaowang, sizeof(m_niaowang));
	ZeroMemory(m_JiangPai, sizeof(m_JiangPai));
	ZeroMemory(m_cbUserYouShu, sizeof(m_cbUserYouShu));
	ZeroMemory(m_LiangZha, sizeof(m_LiangZha));
	ZeroMemory(m_IsJiaoDu, sizeof(m_IsJiaoDu));
	m_IsJiaoDuNum = 0;
	m_cbYouShu = 0;
	m_cbplaynum = m_userCount;
	if (m_twoplay)
	{
		m_cbplaynum = 2;
	}
	m_IsStart = true;
	//游戏回放
	m_bReplayRecordStart = false;

	//单局游戏标识
	m_wCurrentUser = INVALID_CHAIR;
	m_wCurrentOperate = 0;
	m_nGameStatus = GAME_STATUS_NOTSTART;

	//清空手牌数组
	ZeroMemory(m_cbCardData, sizeof(m_cbCardData));
	ZeroMemory(m_cbCardIndex, sizeof(m_cbCardIndex));
	//ZeroMemory(m_cbResponse, sizeof(m_cbResponse));
	for (size_t i = 0; i < 4; i++)
	{
		m_cbResponse[i] = 3;
	}
	ZeroMemory(m_cbOutCardUserFlag, sizeof(m_cbOutCardUserFlag));
	ZeroMemory(&m_struOutCard, sizeof(m_struOutCard));
	m_listOutCard.clear();
	ZeroMemory(&m_cbOutCount, sizeof(m_cbOutCount));

	for (size_t i = 0; i < 4; i++)
	{
		m_CardDataNum[i] = 27; 
	}
	//m_Card510k.insert({ { 0x05, 0 }, { 0x0A, 0 }, { 0x0d, 0 } });
	m_Card510k[0x05] = 0;
	m_Card510k[0x0A] = 0;
	m_Card510k[0x0d] = 0;


	m_WuJiangBoom = std::vector < std::vector<std::vector<BYTE>> > {4, std::vector<std::vector<BYTE>>()};
	m_JiangBoom = std::vector < std::vector<std::vector<BYTE>> > {4, std::vector<std::vector<BYTE>>()};
	BaJiangBoom = std::vector<std::vector<JiangBoomS>>{4};
	TempMap = std::vector < std::vector<CardAndColor> > {4, std::vector<CardAndColor>(16)};

	//出牌提示
	m_cbHintNum = 0;
	m_cbCurrentHintNum = 0;
	ZeroMemory(m_cbHintCard, sizeof(m_cbHintCard));

	m_cbHintNum_Show = 0;
	m_cbCurrentHintNum_Show = 0;
	ZeroMemory(m_cbHintCard_Show, sizeof(m_cbHintCard_Show));

	//发牌信息
	m_cbLeftCardCount = 0;
	ZeroMemory(m_cbRepertoryCard, sizeof(m_cbRepertoryCard));
	CardTool::OnParseConfig(L"cfg.ini");
	
	//memset(m_Fenzu, 255, sizeof(m_Fenzu));

	//分数计算
	ZeroMemory(m_TanPai, sizeof(m_TanPai));
	ZeroMemory(m_Niao, sizeof(m_Niao));
	ZeroMemory(m_Jiang, sizeof(m_Jiang));
	ZeroMemory(m_Bomb, sizeof(m_Bomb));
	ZeroMemory(m_PaiMing, sizeof(m_PaiMing));
	ZeroMemory(m_Tong, sizeof(m_Tong));
	//ZeroMemory(m_GameTong, sizeof(m_GameTong));
	ZeroMemory(m_boom, sizeof(m_boom));
	ZeroMemory(TempWin, sizeof(TempWin));
	ZeroMemory(DingPlay, sizeof(DingPlay));
	ZeroMemory(&m_OperateResult, sizeof(CMD_S_GT_OperateNotify_DD));
	DingJuCount = 0;
	ZeroMemory(DXoverOptions, sizeof(DXoverOptions));
	ZeroMemory(maCard, sizeof(maCard));
	ZeroMemory(maSoure, sizeof(maSoure));
	ZeroMemory(m_cbWinCount, sizeof(m_cbWinCount));
	ZeroMemory(temp_yuan, sizeof(temp_yuan));
	ZeroMemory(playerbomb, sizeof(playerbomb));
	for (int i = 0; i < 4; ++i)
	{
		m_is510kboom[i] = false;
		m_isbajiang = false;
		m_bajiang[i] = false;
		TempWinnum[i] = true;
	}

	m_IsJiaoDuPlay = false;
	m_CurrentJiaoDu = m_wBankerUser;
	m_NextJiaoDu = m_wBankerUser;
	m_friendCard = 0;
	IsDingJu = false;
	WuzhaOver = false;
	ZeroMemory(WuZhaPlay, sizeof(WuZhaPlay));
}

//删除桌子
void CTableFrameSinkOther::DeletePrivateTable(bool bSendState)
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
		//ScoreInfoArray[i].lScore = m_cbCurrScore[i];
		ScoreInfoArray[i].lScore = m_Tong[i];
	}
	m_pITableFrame->WriteTableScore(ScoreInfoArray, CountArray(ScoreInfoArray));

	ConcludeGame(GAME_STATUS_DELETE, bSendState);
	m_pITableFrame->DeletePrivateTableNow();
}

//回放记录相关
bool CTableFrameSinkOther::RepayRecordStart()
{
	m_bReplayRecordStart = true;
	for (GameRecordPacket& grp : m_UserReplayRecord)
	{
		delete[] grp.pData;
		grp.pData = nullptr;
	}
	m_UserReplayRecord.clear();
	m_UserReplayRecord.shrink_to_fit();
	return true;
}

bool CTableFrameSinkOther::RepayRecordEnd()
{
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

	for (int j = 0; j < m_userCount; ++j)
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


	for (GameRecordPacket& grp : m_UserReplayRecord)
	{
		CopyMemory(replyRecordData + nOffset, &grp, GameRecordPacketSize);
		nOffset += GameRecordPacketSize;
		CopyMemory(replyRecordData + nOffset, grp.pData, grp.wSize);
		nOffset += grp.wSize;
		SafeDeleteArray(grp.pData);
	}
	m_UserReplayRecord.clear();				//不会释放内存
	m_UserReplayRecord.shrink_to_fit();		//释放内存

	m_pITableFrame->SaveReplayRecord(replyRecordData, totalSize);

	return true;
}

bool CTableFrameSinkOther::RepayRecord(WORD wChairID, WORD wSubCmdId, void* pData, WORD wSize)
{
	//获取用户
	GameRecordPacket record;
	record.wSize = wSize;
	record.wChairID = wChairID;
	record.wSubCmdID = wSubCmdId;
	record.wMainCmdID = MDM_GF_GAME;
	record.pData = new char[wSize];
	CopyMemory(record.pData, pData, wSize);

	m_UserReplayRecord.push_back(record);
	return true;
}

//游戏开始
bool CTableFrameSinkOther::OnEventGameStart()
{
	if (m_IsStart)
	{
		//开始记录回放数据
		RepayRecordStart();
		//重置发牌状态
		m_isCanOutCard = false;
		//重置掉线玩家列表
		m_offlineUsers.clear();
		//设置状态
		m_pITableFrame->SetGameStatus(GS_MJ_PLAY);
		m_gameConfig.wHadPlayCount++;

		//确定庄家
		if (1 == m_gameConfig.wHadPlayCount || m_wNextBankerUser == INVALID_CHAIR)
		{
			//int random_num = rand() % 4;
			m_wBankerUser = 0;
		}
		else
		{
			m_wBankerUser = m_wNextBankerUser;
		}
		m_wNextBankerUser = INVALID_CHAIR;

		//设置变量
		m_cbProvideCard = 0;
		m_wProvideUser = m_wBankerUser;
		m_wCurrentUser = m_wBankerUser;
		m_CurrentJiaoDu = m_wBankerUser;
		m_NextJiaoDu = m_wBankerUser;

		//洗牌
		WORD wRoomId = m_gameConfig.RoomId;
		if (m_cbCardNum == MAX_REPERTORY_DD)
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
			};
			//混乱扑克
			m_cbLeftCardCount = RandCardData(m_cbRepertoryCard, MAX_REPERTORY_DD, wRoomId);
			//配牌处理
			CardTool::OnWritePaiCardData(m_gameConfig.sPrivateTableID, m_gameConfig.wHadPlayCount, m_cbRepertoryCard, (int)MAX_REPERTORY_DD);
			CardTool::OnReadGameData(L"Table69.dat", (void*)m_cbRepertoryCard, (int)MAX_REPERTORY_DD);
		}

		//发牌
		for (WORD i = 0; i < m_userCount; i++)
		{
			if (m_twoplay && i == 1)continue;
			m_cbLeftCardCount -= HANDCARD_NUM_DD;//每一个玩家都发出去27张牌，还剩多少
			for (BYTE j = 0; j < HANDCARD_NUM_DD; j++)
			{
				m_cbCardData[i][j] = m_cbRepertoryCard[m_cbLeftCardCount + j];
				m_cbCardIndex[i][m_cbCardData[i][j] & 0x0f]++;
			}
		}

		Transformation(TempMap);

		//关闭无炸不打 
		//m_wuzhabuda = false;

		//配牌触发无炸不打
		/*for (size_t i = 0; i < 4; i++)
		{
			for (size_t j = 1; j < 14; j++)
			{
				m_cbCardIndex[i][j] =1;
			}
			for (size_t j = 14; j < 16; j++)
			{
				m_cbCardIndex[i][j] = 0;
			}
		}*/

		if (m_wuzhabuda)
		{
			if (!Wuzhabuda())
			{
				WuzhaOver = true;
			}

			//for (;;)
			//{
			//	if (!Wuzhabuda())
			//	{
			//		CString cstr = L"";
			//		cstr.Format(L"触发无炸不打");
			//		CTraceService::TraceString(cstr, TraceLevel_Warning);
			//		ZeroMemory(m_cbCardData, sizeof(m_cbCardData));
			//		ZeroMemory(m_cbCardIndex, sizeof(m_cbCardIndex));
			//		//洗牌
			//		WORD wRoomId = m_gameConfig.RoomId;
			//		if (m_cbCardNum == MAX_REPERTORY_DD)
			//		{
			//			BYTE CardData[] = {
			//				0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x01, 0x02, 		//黑桃
			//				0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x11, 0x12,		//红桃
			//				0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x21, 0x22,		//梅花
			//				0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3a, 0x3b, 0x3c, 0x3d, 0x31, 0x32,		//方块
			//				0x4e, 0x4f,																			//小大王
			//				0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x01, 0x02, 		//黑桃
			//				0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x11, 0x12,		//红桃
			//				0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x21, 0x22,		//梅花
			//				0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3a, 0x3b, 0x3c, 0x3d, 0x31, 0x32,		//方块
			//				0x4e, 0x4f,																			//小大王
			//			};
			//			//混乱扑克
			//			ZeroMemory(m_cbRepertoryCard, sizeof(m_cbRepertoryCard));
			//			m_cbLeftCardCount = RandCardData(CardData, wRoomId);
			//			//配牌处理
			//			CardTool::OnWritePaiCardData(m_gameConfig.sPrivateTableID, m_gameConfig.wHadPlayCount, m_cbRepertoryCard, (int)MAX_REPERTORY_DD);
			//			CardTool::OnReadGameData(L"Table69.dat", (void*)m_cbRepertoryCard, (int)MAX_REPERTORY_DD);
			//		}
			//		//发牌
			//		for (WORD i = 0; i < m_userCount; i++)
			//		{
			//			if (m_twoplay && i == 1)continue;
			//			m_cbLeftCardCount -= HANDCARD_NUM_DD;//每一个玩家都发出去27张牌，还剩多少
			//			for (BYTE j = 0; j < HANDCARD_NUM_DD; j++)
			//			{
			//				m_cbCardData[i][j] = m_cbRepertoryCard[m_cbLeftCardCount + j];
			//				m_cbCardIndex[i][m_cbCardData[i][j] & 0x0f]++;
			//			}
			//		}
			//		Transformation(TempMap);
			//	}
			//	else
			//	{
			//		break;
			//	}
			//}
		}

		
		//霸奖判断
		/*if (m_Bajiang)
		{
			 Bajiang();
		}*/
		
		CMD_S_GT_GameStart_DD GameStart;
		ZeroMemory(&GameStart, sizeof(GameStart));
		GameStart.Zhuangjia = m_wBankerUser;
		for (size_t i = 0; i < m_userCount; i++)
		{
			if (m_twoplay && i == 1)continue;
			for (size_t j = 0; j < 27; j++)
			{
				GameStart.cbCardData[i][j] = m_cbCardData[i][j];
			}	
		}
		GameStart.cbCurrPlay = m_gameConfig.wHadPlayCount;

		for (size_t i = 0; i < 4; i++)
		{
			m_pITableFrame->SendTableData(i, SUB_S_GAME_START_DD, &GameStart, sizeof(GameStart));
		}

		RepayRecord(INVALID_CHAIR, SUB_S_GAME_START_DD, &GameStart, sizeof(GameStart));//开始纪录回放数据
		m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_GAME_START_DD, &GameStart, sizeof(GameStart));//清手牌 旁观只能发一次

		if (!m_twoplay)
		{
			CMD_S_DD_JiaoDuNotify_DD JiaoDuNotify;
			JiaoDuNotify.wOptUser = m_CurrentJiaoDu;
			if (m_userCount == 4)
			{
				JiaoDuNotify.cbActionMask = WIK_JiaoDu | WIK_BaoBian;
			}
			else
			{
				JiaoDuNotify.cbActionMask = WIK_JiaoDu | WIK_BuJiaoDu;
			}
			m_cbActionMask = JiaoDuNotify.cbActionMask;
			JiaoDuNotify.cbOptTime = 0;
			m_pITableFrame->SendTableData(m_CurrentJiaoDu, SUB_S_JIAO_DU_NOTIFY, &JiaoDuNotify, sizeof(JiaoDuNotify));
			RepayRecord(INVALID_CHAIR, SUB_S_JIAO_DU_NOTIFY, &JiaoDuNotify, sizeof(JiaoDuNotify));//开始纪录回放数据
		}
	}
	m_IsStart = false;


	//配牌
	/*std::vector<BYTE> vec{ 0x03, 0x03, 0x03, 0x03, 0x04, 0x04, 0x04, 0x04, 
						   0x05, 0x05, 0x05, 0x05, 0x06, 0x06, 0x06, 0x06, 
						   0x07, 0x07, 0x07, 0x07, 0x08, 0x08, 0x08, 0x08, 
						   0x09, 0x09, 0x09, 0x09, 0x0a, 0x0a, 0x0a, 0x0a,
						   0x0b, 0x0b, 0x0b, 0x0b, 0x0c, 0x0c, 0x0c, 0x4f, 
						   0x4e};

	std::copy(vec.begin(), vec.end(), m_cbCardData[0]);
	for (size_t i = 3; i < 12; i++)
	{
		m_cbCardIndex[0][i] = 4;
	}
	m_cbCardIndex[0][1] = 0;
	m_cbCardIndex[0][2] = 0;
	m_cbCardIndex[0][12] = 3;
	m_cbCardIndex[0][13] = 0;
	m_cbCardIndex[0][14] = 1;
	m_cbCardIndex[0][15] = 1;
	m_cbCardIndex[0][16] = 0;


	std::vector<BYTE> vec1{ 0x03, 0x03, 0x03, 0x03, 0x04, 0x04, 0x04, 0x04,
		0x05, 0x05, 0x05, 0x05, 0x06, 0x06, 0x06, 0x06,
		0x07, 0x07, 0x07, 0x07, 0x08, 0x08, 0x08, 0x08,
		0x09, 0x09, 0x09, 0x09, 0x0a, 0x0a, 0x0a, 0x0a,
		0x0b, 0x0b, 0x0b, 0x0b, 0x0c, 0x0c, 0x4f, 0x4f,
		0x4e };
	std::copy(vec1.begin(), vec1.end(), m_cbCardData[2]);
	for (size_t i = 3; i < 12; i++)
	{
		m_cbCardIndex[2][i] = 4;
	}
	m_cbCardIndex[2][1] = 0;
	m_cbCardIndex[2][2] = 0;
	m_cbCardIndex[2][12] = 1;
	m_cbCardIndex[2][13] = 0;
	m_cbCardIndex[2][14] = 1;
	m_cbCardIndex[2][15] = 2;
	m_cbCardIndex[2][16] = 0;*/
	//配牌
	if (m_CurrentJiaoDu != m_NextJiaoDu && (m_IsJiaoDuNum != m_userCount) &&!m_IsJiaoDuPlay&&!m_twoplay)
	{
		m_CurrentJiaoDu = m_NextJiaoDu;
		CMD_S_DD_JiaoDuNotify_DD JiaoDuNotify;
		JiaoDuNotify.wOptUser = m_CurrentJiaoDu;
		JiaoDuNotify.cbActionMask = WIK_JiaoDu | WIK_BuJiaoDu;
		m_cbActionMask = JiaoDuNotify.cbActionMask;
		JiaoDuNotify.cbOptTime = 0;
		m_pITableFrame->SendTableData(m_CurrentJiaoDu, SUB_S_JIAO_DU_NOTIFY, &JiaoDuNotify, sizeof(JiaoDuNotify));
		RepayRecord(INVALID_CHAIR, SUB_S_JIAO_DU_NOTIFY, &JiaoDuNotify, sizeof(JiaoDuNotify));//开始纪录回放数据
	}

	if (m_IsJiaoDuNum == m_userCount || m_IsJiaoDuPlay || m_twoplay)
	{
		m_nGameStatus = GAME_STATUS_PLAYING;

		//std::vector<std::vector<CardAndColor>> TempMap(4, std::vector<CardAndColor>(16));

		if (m_IsJiaoDuPlay)
		{
			CMD_S_DD_ShowYouOrDu_DD ShowYouOrDu;
			CopyMemory(ShowYouOrDu.cbIsJiaoCard, m_IsJiaoDu, sizeof(ShowYouOrDu.cbIsJiaoCard));

			for (size_t i = 0; i < m_userCount; i++)
			{
				if (ShowYouOrDu.cbIsJiaoCard[i]==1)
				{
					ShowYouOrDu.cbIsJiaoCard[i] = 2;
				}
				else
				{
					ShowYouOrDu.cbIsJiaoCard[i] = 0;
				}
			}

			for (size_t i = 0; i < m_userCount; i++)
			{
				m_pITableFrame->SendTableData(i, SUB_S_SHOW_YOU_OR_DU, &ShowYouOrDu, sizeof(ShowYouOrDu));
			}
			RepayRecord(INVALID_CHAIR, SUB_S_SHOW_YOU_OR_DU, &ShowYouOrDu, sizeof(ShowYouOrDu));//开始纪录回放数据

			if (!m_andu)
			{
				CMD_S_DD_MingPai_DD MingPai;
				MingPai.isMingPai = true;
				for (size_t i = 0; i < m_userCount; i++)
				{
					m_pITableFrame->SendTableData(i, SUB_S_MING_PAI, &MingPai, sizeof(MingPai));
				}
				RepayRecord(INVALID_CHAIR, SUB_S_MING_PAI, &MingPai, sizeof(MingPai));//开始纪录回放数据
			}
		}
		else
		{
			if (m_userCount == 4 )		//明队友
			{
				for (size_t i = 0; i < 27; i++)
				{
					if (IsOne(m_cbCardData[m_wBankerUser][i]))
					{
						m_friendCard = m_cbCardData[m_wBankerUser][i];
						break;
					}
				}

				CMD_S_DD_ZhaoPengYouCard_DD ZhaoPengYouCard;
				ZhaoPengYouCard.cbZhaoPengYouCard = m_friendCard;
				for (size_t i = 0; i < m_userCount; i++)
				{
					m_pITableFrame->SendTableData(i, SUB_S_ZHAO_PENG_YOU_CARD, &ZhaoPengYouCard, sizeof(ZhaoPengYouCard));
				}
				RepayRecord(INVALID_CHAIR, SUB_S_ZHAO_PENG_YOU_CARD, &ZhaoPengYouCard, sizeof(ZhaoPengYouCard));//开始纪录回放数据

				
				BYTE Friend = 255;
				for (size_t i = 0; i < m_userCount; i++)
				{
					if (i == m_wBankerUser){ continue; }
					for (size_t j = 0; j < 27; j++)
					{
						if (m_cbCardData[i][j] == m_friendCard)
						{
							Friend = i;
							m_Fenzu[m_wBankerUser] = i;
							m_Fenzu[i] = m_wBankerUser;
						}
					}
				}

				BYTE Other0 = 255;
				BYTE Other1 = 255;
				for (size_t i = 0; i < m_userCount; i++)
				{
					if (i == m_wBankerUser || i == Friend){ continue; }
					if (Other0 == 255)
					{
						Other0 = i;
					}
					else
					{
						Other1 = i;
					}
				}
				if (Other0>3 || Other1>3)
				{
					CString cstr = L"";
					cstr.Format(L"Other0未能初始化，Other0:%d", Other0);
					CTraceService::TraceString(cstr, TraceLevel_Warning);
					Other0 = 0;

					CString cstr1 = L"";
					cstr1.Format(L"Other1未能初始化，Other1:%d", Other1);
					CTraceService::TraceString(cstr1, TraceLevel_Warning);
					Other1 = 0;
				}
				m_Fenzu[Other0] = Other1;
				m_Fenzu[Other1] = Other0;
				
				for (size_t i = 0; i < 4; i++)
				{
					if (m_Fenzu[i]>3)
					{
						CString cstr = L"";
						cstr.Format(L"分组出问题了i:%d,m_Fenzu[%d]:%d",i,i,m_Fenzu[i]);
						CTraceService::TraceString(cstr, TraceLevel_Warning);
						m_Fenzu[i] = 0;
					}
				}


				if (m_mingduiyou)
				{
					CMD_S_DD_ShowYouOrDu_DD ShowYouOrDu;
					ZeroMemory(&ShowYouOrDu, sizeof(CMD_S_DD_ShowYouOrDu_DD));

					if (Friend>3)
					{
						CString cstr = L"";
						cstr.Format(L"Friend未能初始化，Friend:%d", Friend);
						CTraceService::TraceString(cstr, TraceLevel_Warning);
						Friend = 0;
					}
					ShowYouOrDu.cbIsJiaoCard[Friend] = 1;

					ShowYouOrDu.cbIsJiaoCard[m_wBankerUser] = 1;
					for (size_t i = 0; i < m_userCount; i++)
					{
						m_pITableFrame->SendTableData(i, SUB_S_SHOW_YOU_OR_DU, &ShowYouOrDu, sizeof(ShowYouOrDu));
					}
					RepayRecord(INVALID_CHAIR, SUB_S_SHOW_YOU_OR_DU, &ShowYouOrDu, sizeof(ShowYouOrDu));//开始纪录回放数据
				}
			}
		}

		//CMD_S_GT_GameStart_DD GameStart;
		//GameStart.cbCurrPlay = m_gameConfig.wHadPlayCount;
		//GameStart.Zhuangjia = m_wBankerUser;
		//for (size_t i = 0; i < m_userCount; i++)
		//{
		//	if (m_twoplay && i == 1)continue;
		//	for (size_t j = 0; j < 27; j++)
		//	{
		//		GameStart.cbCardData[i][j] = m_cbCardData[i][j];
		//	}
		//}
		//for (size_t i = 0; i < 4; i++)
		//{
		//	m_pITableFrame->SendTableData(i, SUB_S_GAME_START_DD, &GameStart, sizeof(GameStart));
		//}

		//RepayRecord(INVALID_CHAIR, SUB_S_GAME_START_DD, &GameStart, sizeof(GameStart));//开始纪录回放数据


		//ZeroMemory(GameStart.cbCardData, sizeof(GameStart.cbCardData));//用户回放
		//m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_GAME_START_DD, &GameStart, sizeof(GameStart));//清手牌 旁观只能发一次

		CMD_S_GT_OperateNotify_DD OperateNotify;
		OperateNotify.cbActionMask = WIK_CHUPAI | WIK_TISHI;
		OperateNotify.cbIsFirst = true;
		OperateNotify.cbOptTime = 10;
		if (m_IsJiaoDuPlay)
		{
			for (size_t i = 0; i < m_userCount; i++)
			{
				if (m_IsJiaoDu[i] == WIK_JiaoDu){ m_wCurrentUser = i; }
			}
		}
		OperateNotify.wOptUser = m_wCurrentUser;
		m_wCurrentOperate = WIK_CHUPAI | WIK_TISHI;
		FreePromptAlgorithm(OperateNotify.wOptUser);
		FreePromptAlgorithm_PLM(OperateNotify.wOptUser);
		m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_OPERATE_NOTIFY_DD, &OperateNotify, sizeof(OperateNotify));//发送数据 
		m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_OPERATE_NOTIFY_DD, &OperateNotify, sizeof(OperateNotify));
		RepayRecord(INVALID_CHAIR, SUB_S_OPERATE_NOTIFY_DD, &OperateNotify, sizeof(OperateNotify));
		
		if (WuzhaOver)
		{
			if (m_IsJiaoDuPlay)
			{
				ZeroMemory(WuZhaPlay, sizeof(WuZhaPlay));
				WuzhaOver = false;
			}
			else
			{
				m_pITableFrame->SetGameTimer(10, 500, 1, 0);
			}
		}
		return true;
	}
	return true;
}

//游戏结束
bool CTableFrameSinkOther::OnEventGameConclude(WORD wChairID, IServerUserItem * pIServerUserItem, BYTE cbReason, bool bSendState)
{
	bool bFinish = (m_gameConfig.wHadPlayCount >= m_gameConfig.wPlayCountRule) ? true : false;
	bool bDelete = false;

	int m_BombJS[4] = { 0, 0, 0, 0 };
	int DJJiang[4] = { 0, 0, 0, 0 };
	if (IsDingJu)
	{
		JieSanSuanJiang(m_BombJS, DJJiang);
		for (size_t i = 0; i < 4; i++)
		{
			m_Bomb[i] += m_BombJS[i];
			m_GameTong[i] += m_BombJS[i];
		}
	}
	
	//判断是否霸奖
	if (m_Bajiang && (cbReason != GER_DISMISS))
	{
		BajiangEnd(DJJiang);
	}

	//判断是否原炸
	if (m_yuanzha && !IsDingJu && (cbReason!=GER_DISMISS))//(定局不打已经算过了)
	{
		YuanzhaEnd();
	}

	if (m_isbajiang && !IsDingJu && (cbReason != GER_DISMISS))	//把炸弹分翻倍，原炸和小原炸已经翻过就不用翻了
	{
		for (size_t i = 0; i < m_userCount; i++)
		{
			if (m_twoplay && i == 1){ continue; }
			if (m_bajiang[i]==1)
			{
				playerbomb[i] *= 2;
				for (auto& it : BaJiangBoom[i])
				{
					for (size_t j = 0; j < m_userCount; j++)
					{
						//if (it.play[j]==1)	//向特定人收分
						if (m_twoplay && j == 1){ continue; }
						if (j!=i)		//向除自己外的所有人收分
						{
							m_Bomb[i] += it.score;
							m_Bomb[j] -= it.score;

							m_GameTong[i] += it.score;
							m_GameTong[j] -= it.score;
						}

					}

				}
			}
		}
	}

	if (m_isbajiang && IsDingJu)
	{
		for (size_t i = 0; i < m_userCount; i++)
		{
			if (m_twoplay && i == 1){ continue; }
			if (m_bajiang[i] == 1)
			{
				int num = m_Bomb[i];
				playerbomb[i]*=2;//奖马的时候用
				if (m_twoplay)
				{
					m_Bomb[i] += num;
					m_GameTong[i] += num;

					m_Bomb[(i + 2) % 4] -= num;
					m_GameTong[(i + 2) % 4] -= num;
				}
				else
				{
					m_Bomb[i] +=num;
					m_GameTong[i] += num;

					for (size_t j = 0; j < m_userCount; j++)
					{
						if (i == j) continue;
						m_Bomb[j] -= (num / (m_userCount-1));
						m_GameTong[j] -= (num / (m_userCount - 1));
					}
				}
				
			}

		}
	}
	
	//奖牌分组
	BYTE Jiang[4][70];
	ZeroMemory(Jiang, sizeof(Jiang));
	for (size_t i = 0; i < 4; i++)
	{
		BYTE pos = 0; 
		for (const auto& vec : m_JiangBoom[i])  
		{
			if (pos + vec.size() + 1 >= 70)
				break;

			for (BYTE value : vec)
			{
				Jiang[i][pos++] = value;
			}
			Jiang[i][pos++] = 0;
		}
		Jiang[i][pos] = 0;
	}

	//合并原炸与霸奖
	BYTE YB[4] = { 0, 0, 0, 0 };
	for (size_t i = 0; i < 4; i++)
	{
		if (m_bajiang[i] == 1){ YB[i] |= 4; }
		if (temp_yuan[i] == 1){ YB[i] |= 1; }
		if (temp_yuan[i] == 2){ YB[i] |= 2; }
	}

	switch (cbReason)
	{
	case GER_DELETE_PRIVATE:
	{
		bFinish = 1;
		bDelete = true;
		ConcludeGame(GS_MJ_FREE);
		DeletePrivateTable(true);
		return true;
	}
	case GER_NORMAL:
	{
		if (bSendState && cbReason == GER_NORMAL)
		{
			bSendState = true;
		}
		
		for (size_t i = 0; i < 4; i++)
		{
			m_PaiMing[i] *= m_gameConfig.wDiScore;
		}

		CMD_S_GT_GameEnd_DD GameEnd = { 0 };
		
		if (!WuzhaOver)
		{
			calculate510k();
		}
		GameEnd.endType = 1;
		
		
		//无炸不打结束
		int WZJiang[4] = { 0, 0, 0, 0 };
		if (WuzhaOver)
		{
			int m_BombWZ[4] = { 0, 0, 0, 0 };
			JieSanSuanJiang(m_BombWZ, WZJiang);
			for (size_t i = 0; i < 4; i++)
			{
				m_TanPai[i] = 0;
				m_PaiMing[i] = 0;
				m_Bomb[i] += m_BombWZ[i];
				m_GameTong[i] += m_BombWZ[i];
			}
			if (m_twoplay)
			{
				m_wNextBankerUser = (m_wBankerUser + 2) % 4;
			}
			else
			{
				m_wNextBankerUser = (m_wBankerUser + 1) % m_userCount;
			}
			
		}
		
		if (WuzhaOver &&m_Bajiang)
		{
			int num = 0;
			int flag = 255;
			for (size_t i = 0; i < m_userCount; i++)
			{
				if (WZJiang[i] != 0)
				{
					num++;
					flag = i;
				}
			}
			if (num == 1 && flag!=255)
			{
				if (flag>3)
				{
					CString cstr = L"";
					cstr.Format(L"flag未能初始化，flag:%d", flag);
					CTraceService::TraceString(cstr, TraceLevel_Warning);
					flag = 0;
				}

				m_bajiang[flag] = 1;
				if (!temp_yuan[flag])
				{
					temp_yuan[flag] = 4;
				}
				else
				{
					temp_yuan[flag] |= 4;
				}
				

				int num = m_Bomb[flag];
				playerbomb[flag] *= 2;//奖马的时候用
				if (m_twoplay)
				{
					m_Bomb[flag] += num;
					m_GameTong[flag] += num;

					m_Bomb[(flag + 2) % 4] -= num;
					m_GameTong[(flag + 2) % 4] -= num;
				}
				else
				{
					m_Bomb[flag] += num;
					m_GameTong[flag] += num;

					for (size_t j = 0; j < m_userCount; j++)
					{
						if (flag == j) continue;
						m_Bomb[j] -= (num / (m_userCount - 1));
						m_GameTong[j] -= (num / (m_userCount - 1));
					}
				}
			}
		}

		//中马
		if (m_ma)
		{
			Zhongma();

			for (size_t i = 0; i < m_userCount; i++)
			{
				if (i == 1 && m_twoplay){ continue; }
				for (size_t j = 0; j < 4; j++)
				{
					m_Bomb[i] += maSoure[i][j];
					m_GameTong[i] += maSoure[i][j];
				}
			}
		}
	
		for (size_t i = 0; i < 4; i++)
		{
			m_Tong[i] += (m_Bomb[i] + m_PaiMing[i]);
			m_GameTong[i] += (m_Tong[i] - m_Bomb[i]);
		}

		int offset = 4 * (m_gameConfig.wHadPlayCount - 1);
		if (offset + 4 <= 4 * 16)
		{
			std::copy(m_GameTong, m_GameTong + 4, m_IGameScoureDetail + (4 * (m_gameConfig.wHadPlayCount - 1)));
		}

		CopyMemory(GameEnd.cbMaCard, maCard, sizeof(maCard));//只传4个元素
		CopyMemory(GameEnd.cbMasoure, maSoure, sizeof(maSoure));//只传4个元素
		CopyMemory(GameEnd.cbJiangPaiData, Jiang, sizeof(Jiang));
		CopyMemory(GameEnd.cbCardData, m_cbCardData, sizeof(m_cbCardData));
		CopyMemory(GameEnd.cbUserYouShu, m_cbUserYouShu, sizeof(m_cbUserYouShu));
		CopyMemory(GameEnd.cbIsWin, m_cbWinCount,sizeof(m_cbWinCount));

		if (WuzhaOver)
		{
			CopyMemory(GameEnd.cbTeShuJiangLiType, temp_yuan, sizeof(temp_yuan));
		}
		else
		{
			CopyMemory(GameEnd.cbTeShuJiangLiType, YB, sizeof(YB));
		}
		
		CopyMemory(GameEnd.cbShengFuScore, m_PaiMing, sizeof(m_PaiMing));
		CopyMemory(GameEnd.cbJiangScore, m_Bomb, sizeof(m_Bomb));
		CopyMemory(GameEnd.cbTanPaiScore, m_TanPai, sizeof(m_TanPai));
		CopyMemory(GameEnd.cbCurrScore, m_Tong, sizeof(m_Tong));
		CopyMemory(GameEnd.cbWanJiaTotalScore, m_GameTong, sizeof(m_GameTong));
		CopyMemory(GameEnd.cbWinCount, m_IsWin, sizeof(m_IsWin));
		GameEnd.bFinish = bFinish;
		GameEnd.playGameNum = m_gameConfig.wHadPlayCount;

		if (!(m_gameConfig.wHadPlayCount > 16))
		{
			std::copy(m_IGameScoureDetail, m_IGameScoureDetail + (4 * m_gameConfig.wHadPlayCount), GameEnd.lGameScoreDetail);
		}
		else
		{
			CString cstr = L"";
			cstr.Format(L"m_gameConfig.wHadPlayCount =:%d", m_gameConfig.wHadPlayCount);
			CTraceService::TraceString(cstr, TraceLevel_Warning);
		}

		//ZeroMemory(m_IGameScoureDetail, sizeof(m_IGameScoureDetail));
		CopyMemory(GameEnd.WuZhaPlayer, WuZhaPlay, sizeof(WuZhaPlay));
		RepayRecord(INVALID_CHAIR, SUB_S_GAME_END_GT, &GameEnd, sizeof(GameEnd));

		//发送结束信息
		m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_GAME_END_GT, &GameEnd, sizeof(GameEnd));
		m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_GAME_END_GT, &GameEnd, sizeof(GameEnd));
		
		m_nGameStatus = GAME_STATUS_NOTSTART;

		tagScoreInfo ScoreInfoArray[GAME_PLAYER];
		ZeroMemory(&ScoreInfoArray, sizeof(ScoreInfoArray));
		for (WORD i = 0; i < 4; i++)
		{
			IServerUserItem *pUserItem = m_pITableFrame->GetTableUserItem(i);
			if (NULL == pUserItem) continue;

			BYTE ScoreKind;
			if (m_Tong[i] > 0L) ScoreKind = SCORE_TYPE_WIN;
			else if (m_Tong[i] < 0L) ScoreKind = SCORE_TYPE_LOSE;
			else ScoreKind = SCORE_TYPE_DRAW;

			ScoreInfoArray[i].lScore = m_Tong[i];
			ScoreInfoArray[i].cbType = ScoreKind;

		}

		m_pITableFrame->WriteTableScore(ScoreInfoArray, CountArray(ScoreInfoArray));

		ConcludeGame(GS_MJ_FREE);

		if (bFinish)
		{
			DeletePrivateTable(true);
		}
		return true;
	}
	case GER_DISMISS:		//游戏解散
	{
		//解散不算霸奖
		/*for (size_t i = 0; i < 4; i++)
		{
			if (m_bajiang[i] == 1)
			{
				m_Bomb[i] /= 2;
			}
		}*/

		if (m_jiesansuanjiang)
		{
			int m_BombJS[4] = { 0, 0, 0, 0 };
			int DJJiang[4] = { 0, 0, 0, 0 };
			JieSanSuanJiang(m_BombJS, DJJiang);
			for (size_t i = 0; i < 4; i++)
			{
				m_Bomb[i] += m_BombJS[i];
				m_Tong[i] = m_Bomb[i];
				m_GameTong[i] += m_BombJS[i];
				
			}

			if (m_Bajiang)
			{
				BajiangEnd(DJJiang);

				if (m_isbajiang)
				{
					int B = 255;
					for (size_t i = 0; i < m_userCount; i++)
					{
						if (m_bajiang[i] == 1)B = i;
					}
					for (size_t i = 0; i < 4; i++)
					{
						if (i == B) continue;
						if (DJJiang[i] != 0)
						{
							if (B>3)
							{
								CString cstr = L"";
								cstr.Format(L"B未能初始化，B:%d", B);
								CTraceService::TraceString(cstr, TraceLevel_Warning);
								B = 0;
							}
							m_bajiang[B] = 0;
							m_isbajiang = false;
						}
					}
				}

			}

			if (m_isbajiang)
			{
				for (size_t i = 0; i < m_userCount; i++)
				{
					if (m_twoplay && i == 1){ continue; }
					if (m_bajiang[i] == 1)
					{
						int num = m_Bomb[i];
						playerbomb[i] *= 2;//奖马的时候用
						if (m_twoplay)
						{
							m_Bomb[i] += num;
							m_GameTong[i] += num;

							m_Bomb[(i + 2) % 4] -= num;
							m_GameTong[(i + 2) % 4] -= num;
						}
						else
						{
							m_Bomb[i] += num;
							m_GameTong[i] += num;

							for (size_t j = 0; j < m_userCount; j++)
							{
								if (i == j) continue;
								m_Bomb[j] -= (num / (m_userCount - 1));
								m_GameTong[j] -= (num / (m_userCount - 1));
							}
						}

					}

				}
			}
			
		}


		//中马
		if (m_ma)
		{
			Zhongma();

			for (size_t i = 0; i < m_userCount; i++)
			{
				if (i == 1 && m_twoplay){ continue; }
				for (size_t j = 0; j < 4; j++)
				{
					m_Bomb[i] += maSoure[i][j];
					m_GameTong[i] += maSoure[i][j];
				}
			}
		}

		BYTE YB[4] = { 0, 0, 0, 0 };
		for (size_t i = 0; i < 4; i++)
		{
			if (m_bajiang[i] == 1){ YB[i] |= 4; }
			if (temp_yuan[i] == 1){ YB[i] |= 1; }
			if (temp_yuan[i] == 2){ YB[i] |= 2; }
		}

		int offset = 4 * (m_gameConfig.wHadPlayCount - 1);
		if (offset + 4 <= 4 * 16) 
		{
			std::copy(m_GameTong, m_GameTong + 4, m_IGameScoureDetail + (4 * (m_gameConfig.wHadPlayCount - 1)));
		}
		
		
		CMD_S_GT_GameEnd_DD GameEnd = { 0 };
		GameEnd.endType = 2;
		CopyMemory(GameEnd.cbCardData, m_cbCardData, sizeof(m_cbCardData));
		if (m_jiesansuanjiang)
		{
			CopyMemory(GameEnd.cbJiangScore, m_Bomb, sizeof(m_Bomb));
			//CopyMemory(GameEnd.cbCurrScore, m_Tong, sizeof(m_Tong));
			CopyMemory(GameEnd.cbCurrScore, m_Bomb, sizeof(m_Bomb));
			CopyMemory(GameEnd.cbJiangPaiData, Jiang, sizeof(Jiang));
		}
		CopyMemory(GameEnd.cbTeShuJiangLiType, YB, sizeof(YB));
		CopyMemory(GameEnd.WuZhaPlayer, WuZhaPlay, sizeof(WuZhaPlay));
		CopyMemory(GameEnd.cbMaCard, maCard, sizeof(maCard));//只传4个元素
		CopyMemory(GameEnd.cbMasoure, maSoure, sizeof(maSoure));//只传4个元素
		CopyMemory(GameEnd.cbWanJiaTotalScore, m_GameTong, sizeof(m_GameTong));
		GameEnd.bFinish = true;
		GameEnd.playGameNum = m_gameConfig.wHadPlayCount;
		//CopyMemory(GameEnd.cbTeShuJiangLiType, temp_yuan, sizeof(temp_yuan));

		if (!(m_gameConfig.wHadPlayCount > 16))
		{
			std::copy(m_IGameScoureDetail, m_IGameScoureDetail + (4 * m_gameConfig.wHadPlayCount), GameEnd.lGameScoreDetail);
		}
		else
		{
			CString cstr = L"";
			cstr.Format(L"m_gameConfig.wHadPlayCount =:%d", m_gameConfig.wHadPlayCount);
			CTraceService::TraceString(cstr, TraceLevel_Warning);
		}
		//ZeroMemory(m_IGameScoureDetail, sizeof(m_IGameScoureDetail));

		//写入积分
		if (m_pITableFrame->GetGameStatus() == GS_MJ_FREE)
		{
			DeletePrivateTable(true);
			return true;
		}

		tagScoreInfo ScoreInfoArray[GAME_PLAYER];
		ZeroMemory(&ScoreInfoArray, sizeof(ScoreInfoArray));
		for (WORD i = 0; i < 4; i++)
		{
			IServerUserItem *pUserItem = m_pITableFrame->GetTableUserItem(i);
			if (NULL == pUserItem) continue;

			BYTE ScoreKind;
			if (m_Tong[i] > 0L) ScoreKind = SCORE_TYPE_WIN;
			else if (m_Tong[i] < 0L) ScoreKind = SCORE_TYPE_LOSE;
			else ScoreKind = SCORE_TYPE_DRAW;

			ScoreInfoArray[i].lScore = m_Tong[i];
			ScoreInfoArray[i].cbType = ScoreKind;
		}
		m_pITableFrame->WriteTableScore(ScoreInfoArray, CountArray(ScoreInfoArray));

		RepayRecord(INVALID_CHAIR, SUB_S_GAME_END_GT, &GameEnd, sizeof(GameEnd));

		//发送结束信息
		m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_GAME_END_GT, &GameEnd, sizeof(GameEnd));
		m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_GAME_END_GT, &GameEnd, sizeof(GameEnd));

		ConcludeGame(GS_MJ_FREE);
		DeletePrivateTable(true);
		return true;
	}
	case GER_NETWORK_ERROR:		//网络错误
	case GER_USER_LEAVE:		//用户强退
	{
		DWORD dwUserID = pIServerUserItem->GetUserID();
		m_offlineUsers.push_back(dwUserID);
		CString csTest;
		csTest.Format(_T("异常游戏结束：UserID：%d "), dwUserID);
		//提示消息
		CTraceService::TraceString(csTest, TraceLevel_Warning);
		return true;
	}
	}

	//错误断言
	ASSERT(FALSE);
	return false;
}

//发送场景
bool CTableFrameSinkOther::OnEventSendGameScene(WORD wChiarID, IServerUserItem * pIServerUserItem, BYTE cbGameStatus, bool bSendSecret)
{
	// 添加边界检查
	if (wChiarID >= MAX_CHAIR)
	{
		CString cstr = L"";
		cstr.Format(L"断线重连用户座位号>=MAX_CHAIR");
		CTraceService::TraceString(cstr, TraceLevel_Warning);
		return false;
	}
		
	// 添加空指针检查
	if (pIServerUserItem == NULL)
	{
		CString cstr = L"";
		cstr.Format(L"断线重连用户为空");
		CTraceService::TraceString(cstr, TraceLevel_Warning);
		return false;
	}
		
	tagUserInfo* pUserInfo = pIServerUserItem->GetUserInfo();
	if (pUserInfo == NULL)
	{
		CString cstr = L"";
		cstr.Format(L"断线重连用户信息为空");
		CTraceService::TraceString(cstr, TraceLevel_Warning);
		return false;
	}

	if (cbGameStatus == GS_MJ_FREE) //空闲状态
	{
		CMD_S_CARD_STATUS_WAIT_DD statuswait = { 0 };
		CopyMemory(&statuswait.gameconfig, &m_gameConfig, sizeof(CMD_S_GameConfig));
		statuswait.gameconfig.IsOwner = m_pITableFrame->GetPrivateTableOwnerID() == pIServerUserItem->GetUserID() ? 1 : 0;
		CopyMemory(statuswait.lUserTmpScore, m_GameTong, sizeof(m_GameTong));
		statuswait.cbUserStatus = pIServerUserItem->GetUserInfo()->cbUserStatus;
		return m_pITableFrame->SendGameScene(pIServerUserItem, &statuswait, sizeof(statuswait));
	}
	else if (cbGameStatus == GS_MJ_PLAY) //游戏状态
	{
		CMD_S_GT_RECONN_PLAYING_DD StatusPlay = { 0 };
		CopyMemory(&StatusPlay.gameconfig, &m_gameConfig, sizeof(CMD_S_GameConfig));
		StatusPlay.gameconfig.IsOwner = m_pITableFrame->GetPrivateTableOwnerID() == pIServerUserItem->GetUserID() ? 1 : 0;
		CopyMemory(StatusPlay.lUserTmpScore, m_GameTong, sizeof(m_GameTong));

		if (wChiarID == m_wCurrentUser) {StatusPlay.cbOperateType = m_wCurrentOperate;}
		for (size_t i = 0; i < 4; i++)
		{
			for (size_t j = 1; j < 16; j++)
			{
				StatusPlay.cbCardCount[i] += m_cbCardIndex[i][j];
			}
		}

		for (size_t i = 0; i < 4; i++)
		{
			if (wChiarID == i){ continue; }
			if (m_cbResponse[i]==2){ StatusPlay.cbOtherOperateType[i] = WIK_CHUPAI; }
			else if (m_cbResponse[i] == 3)
			{
				StatusPlay.cbOtherOperateType[i] = 0;
			}
			else{ StatusPlay.cbOtherOperateType[i] = WIK_PASS; }
		}
		
		//CopyMemory(StatusPlay.cbDiscardCard, m_struOutCard.cbOutCardData, sizeof(m_struOutCard.cbOutCardData));
		BYTE tmpUser = wChiarID;
		for (size_t i = 0; i < 4; i++)
		{
			tmpUser = (i + 2) % GAME_PLAYER;
			if (tmpUser == wChiarID && wChiarID == m_wCurrentUser)
				continue;
			if (m_cbResponse[tmpUser] == 2)
			{
				std::list<OutCard>::reverse_iterator rIt;
				for (rIt = m_listOutCard.rbegin(); rIt != m_listOutCard.rend(); rIt++)
				{
					if (rIt->wOutCardUser == tmpUser)
					{
						std::copy(rIt->cbOutCardData, rIt->cbOutCardData + 27, StatusPlay.cbDiscardCard + tmpUser * 27);
						break;
					}
				}
			}
		}

		StatusPlay.cbDiscardType = m_struOutCard.cbOutCardType;
		CopyMemory(StatusPlay.cbHandCard, m_cbCardData, sizeof(m_cbCardData));
		/*for (size_t i = 0; i < 4; i++)
		{
			std::copy(m_cbCardData[i], m_cbCardData[i] + 41, StatusPlay.cbHandCard + i * 41);
		}*/

		CopyMemory(StatusPlay.cbUserYouShu, m_cbUserYouShu, sizeof(m_cbUserYouShu));
		CopyMemory(StatusPlay.cbTanPaiScore, m_TanPai, sizeof(m_TanPai));
		CopyMemory(StatusPlay.zhaNowScore, m_Bomb, sizeof(m_Bomb));
		StatusPlay.cbDesktopScore = m_Card510k[5] * 5 + (m_Card510k[10]+ m_Card510k[13]) * 10;

		for (size_t i = 0; i < 4; i++)
		{
			int num = m_boom[i][0] + m_boom[i][1] + m_boom[i][2];
			if (num>8)
			{
				num = 8;//只复制前八个炸弹
			}
			for (size_t j = 0; j < num; j++)
			{
				StatusPlay.cbZhaDanNumShow[i][j] = 1;
			}
		}

		for (size_t i = 0; i < 4; i++)
		{
			if (m_IsJiaoDu[i] == 1)
			{ 
				StatusPlay.cbFenZu[i] = 2;
			}
			if (m_userCount == 4 && !m_IsJiaoDuPlay)
			{ 
				if (i == m_wBankerUser)
				{
					StatusPlay.cbFenZu[i] = 1;
				}
				else
				{
					StatusPlay.cbFenZu[m_Fenzu[m_wBankerUser]] = 1;
				}
			}
		}

		for (size_t i = 0; i < 4; i++)
		{
			if (m_nGameStatus == GAME_STATUS_PLAYING)
			{
				StatusPlay.cbIsJiaoCard[i] = 0;
				StatusPlay.wCurrUser = m_wCurrentUser;
			}
			else
			{
				StatusPlay.wCurrUser = m_CurrentJiaoDu;
				StatusPlay.cbIsJiaoCard[i] = m_IsJiaoDu[i];
				if (wChiarID == m_CurrentJiaoDu)
				{
					StatusPlay.cbIsJiaoCard[i] = m_cbActionMask;
				}
			}
		}
		
		StatusPlay.wBankerUser = m_wBankerUser;
		if (m_IsJiaoDuPlay && !m_andu)
		{
			StatusPlay.cbIsMingPai = true;
		}
		else
		{
			StatusPlay.cbIsMingPai = false;
		}
		
		StatusPlay.cbZhaoPengYouCard = m_friendCard;

		StatusPlay.PangGuan = 255;
		if (m_userCount == 4 && !m_IsJiaoDuPlay &&m_CardDataNum[wChiarID] == 0 && m_CardDataNum[m_Fenzu[wChiarID]]!=0)
		{
			StatusPlay.PangGuan = m_Fenzu[wChiarID];

			if (m_CardDataNum[wChiarID] != 0)
			{
				CString cstr = L"";
				cstr.Format(L"房间号%s:玩家%d断线重连上来了，他是%d号位置,但是他的牌没打完，正在查看队友的手牌", m_gameConfig.sPrivateTableID, pIServerUserItem->GetUserID(), wChiarID, m_Fenzu[wChiarID]);
				CTraceService::TraceString(cstr, TraceLevel_Warning);
			}
			else
			{
				CString cstr = L"";
				cstr.Format(L"房间号%s:玩家%d断线重连上来了，他是%d号位置,他的牌打完了，正在查看队友的手牌", m_gameConfig.sPrivateTableID, pIServerUserItem->GetUserID(), wChiarID, m_Fenzu[wChiarID]);
				CTraceService::TraceString(cstr, TraceLevel_Normal);
			}
		}

		for (size_t i = 0; i < 4; i++)
		{
			StatusPlay.TanChuang[i] = DXoverOptions[i];
		}
		return m_pITableFrame->SendGameScene(pIServerUserItem, &StatusPlay, sizeof(StatusPlay));
	}
	return false;
}

//定时器事件
bool CTableFrameSinkOther::OnTimerMessage(DWORD wTimerID, WPARAM wBindParam)
{
	switch (wTimerID)
	{
	case 10:
	{
		m_pITableFrame->KillGameTimer(10);		//什么也不干
		OnEventGameConclude(0, NULL, GER_NORMAL);
		GetLocalTime(&m_sysStartTime);
		return true;
	}
	}
	return false;
}

//创建房间基本信息设置
void CTableFrameSinkOther::SetGameConfig(VOID * pDataBuffer, WORD wDataSize, std::wstring sPrivateRoomId)
{
	memset(&m_gameConfig, 0, sizeof(CMD_S_GameConfig));
	tagGameConfig* ppConfig = (tagGameConfig*)pDataBuffer;
	m_gameConfig.wHadPlayCount = 0;
	m_gameConfig.wSubGameID = ppConfig->wSubGameID;
	m_gameConfig.wDiScore = ppConfig->wPlayRule;
	m_gameConfig.wFanFei = ppConfig->wMaxFanRule;
	m_gameConfig.wIpLimit = ppConfig->wMaxScore;
	m_gameConfig.wPlayCountRule = ppConfig->wPlayCountRule;
	m_gameConfig.RoomId = ppConfig->wHadPlayCount;
	lstrcpy(m_gameConfig.sPrivateTableID, sPrivateRoomId.c_str());
	m_gameConfig.playWay = ppConfig->wFengDing;
	m_gameConfig.playNum = ppConfig->tmp1;
	m_gameConfig.fengding = ppConfig->tmp2;
	//游戏模式
	m_CardPlay = (m_gameConfig.playWay >> 0) & 1;
	m_Wuwang = (m_gameConfig.playWay >> 1) & 1;
	m_Jiangfen = (m_gameConfig.playWay >> 2) & 1;
	m_Fafen = (m_gameConfig.playWay >> 3) & 1;

	//打盾游戏模式
	m_jiesansuanjiang = (m_gameConfig.playWay >> 0) & 1;
	m_wuzhabuda = (m_gameConfig.playWay >> 1) & 1;
	m_dingjubuda = (m_gameConfig.playWay >> 2) & 1;
	m_mingduiyou = (m_gameConfig.playWay >> 3) & 1;
	m_andu = (m_gameConfig.playWay >> 4) & 1;
	m_Quankai = (m_gameConfig.playWay >> 5) & 1;
	m_fengding = (m_gameConfig.playWay >> 6) & 1;
	m_Bajiang = (m_gameConfig.playWay >> 7) & 1;
	m_jiefeng = (m_gameConfig.playWay >> 8) & 1;
	m_yuanzha = (m_gameConfig.playWay >> 9) & 1;
	m_ma = m_gameConfig.fengding;
	m_twoplay = false;

	if (m_gameConfig.playNum == 2)
	{
		m_userCount = GAME_PLAYER_3;
		m_pITableFrame->SetStartMode(START_MODE_ALL_READY);
		m_pITableFrame->SetChairCount(GAME_PLAYER_3);
		m_twoplay = true;
	}
	else
	{
		m_userCount = m_gameConfig.playNum;
		m_pITableFrame->SetChairCount(m_userCount);
	}
}

//游戏消息处理
bool CTableFrameSinkOther::OnGameMessage(WORD wSubCmdID, VOID* pDataBuffer, WORD wDataSize, IServerUserItem * pIServerUserItem)
{
	switch (wSubCmdID)
	{
	case SUB_C_OPERATE_CHU_DD:		//出牌消息
	{
		//效验消息
		ASSERT(wDataSize == sizeof(CMD_C_GT_OPERATE_CHU));
		if (wDataSize != sizeof(CMD_C_GT_OPERATE_CHU)) return false;

		//用户效验
		if (pIServerUserItem->GetUserStatus() != US_PLAYING) return true;

		//消息处理
		CMD_C_GT_OPERATE_CHU * pOutCard = (CMD_C_GT_OPERATE_CHU *)pDataBuffer;
		return OnUserOutCard(pIServerUserItem->GetChairID(),pOutCard->cbOperateCards,pOutCard->cbPokerType);
	}
	case SUB_C_OPERATE_DD:	//操作消息
	{
		//效验消息
		ASSERT(wDataSize == sizeof(CMD_C_GT_OPERATE));
		if (wDataSize != sizeof(CMD_C_GT_OPERATE)) return false;

		//用户效验
		if (pIServerUserItem->GetUserStatus() != US_PLAYING) return true;

		//消息处理						
		CMD_C_GT_OPERATE * pOperateCard = (CMD_C_GT_OPERATE *)pDataBuffer;
		return OnUserOperateCard(pIServerUserItem->GetChairID(), pOperateCard->wOperateType,0);
	}
	case SUB_C_JIAO_DU:
	{
		CMD_C_DD_JIAO_DU_DD* pOperateCard = (CMD_C_DD_JIAO_DU_DD *)pDataBuffer;

		//SUB_S_JIAO_DU_RESULT
		CMD_S_DD_JiaoDuResult_DD JiaoDuResult;
		JiaoDuResult.wOptUser = pIServerUserItem->GetChairID();
		JiaoDuResult.cbOperCode = pOperateCard->wOperateType;

		m_IsJiaoDu[pIServerUserItem->GetChairID()] = pOperateCard->wOperateType;

		for (size_t i = 0; i < 4; i++)
		{
			m_pITableFrame->SendTableData(i, SUB_S_JIAO_DU_RESULT, &JiaoDuResult, sizeof(JiaoDuResult));
		}

		RepayRecord(INVALID_CHAIR, SUB_S_JIAO_DU_RESULT, &JiaoDuResult, sizeof(JiaoDuResult));//开始纪录回放数据

		if (pOperateCard->wOperateType == WIK_JiaoDu)
		{
			m_IsJiaoDuPlay = true;
		}

		m_IsJiaoDuNum++;
		m_NextJiaoDu = (m_CurrentJiaoDu + 1) % m_userCount;
		return OnEventGameStart();
		
		return true;
	}
	case SUB_C_AGREEOVER:
	{
		CMD_C_DD_AGREE_OVER* IsOver = (CMD_C_DD_AGREE_OVER*)pDataBuffer;
		if (IsOver->isAgreeOver)
		{
			DingJuCount--;
			if (DingJuCount<=0)
			{
				//定局不打之后捡分
				m_TanPai[m_struOutCard.wOutCardUser] += m_Card510k[0x05] * 5 + (m_Card510k[0x0A] + m_Card510k[0x0d]) * 10;
				for (auto& pair : m_Card510k) { pair.second = 0; }
				return OnEventGameConclude(0, NULL, GER_NORMAL);
			}
		}
		else
		{
			CMD_S_DD_AGREE_OVER_RESUL OverResul;
			OverResul.wOperateType = 0;
			OverResul.wOptUser = pIServerUserItem->GetChairID();
			for (size_t i = 0; i < 4; i++)
			{
				m_pITableFrame->SendTableData(i, SUB_S_AGREE_OVER_RESULT, &OverResul, sizeof(OverResul));
			}
			RepayRecord(INVALID_CHAIR, SUB_S_AGREE_OVER_RESULT, &OverResul, sizeof(OverResul));

			m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_OPERATE_NOTIFY_DD, &m_OperateResult, sizeof(CMD_S_GT_OperateNotify_DD));//发送数据 
			m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_OPERATE_NOTIFY_DD, &m_OperateResult, sizeof(CMD_S_GT_OperateNotify_DD));
			RepayRecord(INVALID_CHAIR, SUB_S_OPERATE_NOTIFY_DD, &m_OperateResult, sizeof(CMD_S_GT_OperateNotify_DD));
		}
		DXoverOptions[pIServerUserItem->GetChairID()] = 0;
		DingJuCount = 0;
		return true;
	}
	default:
		return false;
	}

	return false;
}

//框架消息处理
bool CTableFrameSinkOther::OnFrameMessage(WORD wSubCmdID, VOID * pDataBuffer, WORD wDataSize, IServerUserItem * pIServerUserItem)
{
	return false;
}

//用户断线重连
bool CTableFrameSinkOther::OnActionUserConnect(WORD wChairID, IServerUserItem * pIServerUserItem)
{
	//这个座位号不可信，要做校验
	if (wChairID >= MAX_CHAIR)
		return false;

	auto dwUserID = pIServerUserItem->GetUserID();

	auto iter = std::find(m_offlineUsers.begin(), m_offlineUsers.end(), dwUserID);
	if (iter != end(m_offlineUsers))
	{
		m_offlineUsers.erase(iter);	//玩家重新上线
		return true;
	}
	return true;
}

//用户坐下
bool CTableFrameSinkOther::OnActionUserSitDown(WORD wChairID, IServerUserItem * pIServerUserItem, bool bLookonUser)
{
	return true;
}

//游戏中途旁观进入
bool CTableFrameSinkOther::PerformLookonLogin(IServerUserItem * pIServerUserItem)
{
	CMD_S_GT_PangGuan_DD StatusPlay;
	memset(&StatusPlay, 0, sizeof(StatusPlay));
	CopyMemory(&StatusPlay.gameconfig, &m_gameConfig, sizeof(CMD_S_GameConfig));
	CopyMemory(StatusPlay.lUserTmpScore, m_GameTong, sizeof(m_GameTong));
	StatusPlay.GameStatus = m_pITableFrame->IsDrawStarted();
	////
	if (StatusPlay.GameStatus)
	{
		StatusPlay.wCurrentUser = m_wCurrentUser;
		StatusPlay.leftOptTime = 0;

		for (size_t i = 0; i < 4; i++)
		{
			if (i == m_wCurrentUser)
			{
				continue;
			}
			if (m_cbResponse[i] == 2){ StatusPlay.cbOtherOperate[i] = WIK_CHUPAI; }
			else if (m_cbResponse[i] == 3)
			{
				StatusPlay.cbOtherOperate[i] = 0;
			}
			else { StatusPlay.cbOtherOperate[i] = WIK_PASS; }
		}

		BYTE tmpUser = m_wCurrentUser;
		for (size_t i = 0; i < 4; i++)
		{
			tmpUser = (i + 2) % GAME_PLAYER;
			if (tmpUser == m_wCurrentUser)
				continue;
			if (m_cbResponse[tmpUser] == 2)
			{
				std::list<OutCard>::reverse_iterator rIt;
				for (rIt = m_listOutCard.rbegin(); rIt != m_listOutCard.rend(); rIt++)
				{
					if (rIt->wOutCardUser == tmpUser)
					{
						std::copy(rIt->cbOutCardData, rIt->cbOutCardData + 27, StatusPlay.cbOutCardData + tmpUser * 27);
						break;
					}
				}
			}
		}

		StatusPlay.cbCardType = m_struOutCard.cbOutCardType;

		std::copy(m_CardDataNum, m_CardDataNum + 4, StatusPlay.cbCardCount);
		CopyMemory(StatusPlay.cbCardData, m_cbCardData, sizeof(m_cbCardData));
		CopyMemory(StatusPlay.cbUserYouShu, m_cbUserYouShu, sizeof(m_cbUserYouShu));
		CopyMemory(StatusPlay.cbTanPaiScore, m_TanPai, sizeof(m_TanPai));

		CopyMemory(StatusPlay.zhaNowScore, m_Bomb, sizeof(m_Bomb));
		StatusPlay.cbDesktopScore = m_Card510k[5] * 5 + (m_Card510k[10] + m_Card510k[13]) * 10;

		for (size_t i = 0; i < 4; i++)
		{
			int num = m_boom[i][0] + m_boom[i][1] + m_boom[i][2];
			if (num>8)
			{
				num = 8;//最多取前八个炸弹
			}
			for (size_t j = 0; j < num; j++)
			{
				StatusPlay.cbZhaDanNumShow[i][j] = 1;
			}
		}

		for (size_t i = 0; i < 4; i++)
		{
			if (m_IsJiaoDu[i] == 1){ StatusPlay.cbFenZu[i] == 2; }
			if (m_userCount == 4 && !m_IsJiaoDuPlay)
			{ 
				if (i == m_wBankerUser)
				{
					StatusPlay.cbFenZu[i] = 1;
				}
				else
				{
					StatusPlay.cbFenZu[m_Fenzu[m_wBankerUser]] = 1;
				}
				
			}
		}

		for (size_t i = 0; i < 4; i++)
		{
			if (m_nGameStatus == GAME_STATUS_PLAYING)
			{
				StatusPlay.cbIsJiaoCard[i] = 0;
			}
			else
			{
				StatusPlay.cbIsJiaoCard[i] = m_IsJiaoDu[i];
				if (i == m_CurrentJiaoDu)
				{
					StatusPlay.cbIsJiaoCard[i] = m_cbActionMask;
				}
			}
		}

		StatusPlay.wBankerUser = m_wBankerUser;

		if (m_IsJiaoDuPlay && !m_andu)
		{
			StatusPlay.cbIsMingPai = true;
		}
		else
		{
			StatusPlay.cbIsMingPai = false;
		}

		StatusPlay.cbZhaoPengYouCard = m_friendCard;
	}
	

	return m_pITableFrame->SendUserItemData(pIServerUserItem, SUB_S_PANGGUAN, &StatusPlay, sizeof(StatusPlay));
}

//用户起来
bool CTableFrameSinkOther::OnActionUserStandUp(WORD wChairID, IServerUserItem * pIServerUserItem, bool bLookonUser)
{
	return false;
}

//用户出牌
bool CTableFrameSinkOther::OnUserOutCard(WORD wChairID, BYTE cbCardData[], BYTE cbCardType)
{
	//效验状态
	ASSERT(m_pITableFrame->GetGameStatus() == GS_MJ_PLAY);
	if (m_pITableFrame->GetGameStatus() != GS_MJ_PLAY) return true;

	//错误断言
	ASSERT(wChairID == m_wCurrentUser);

	//抢先出牌了
	if (1 == m_cbOutCardUserFlag[wChairID]){ return false; }

	m_cbOutCardUserFlag[wChairID] = 1;

	//计算牌数
	int cbCardCount = GetCardCount(cbCardData);

	//判断手牌是否存在
	if (!IsCunzaiCardData(wChairID, cbCardData, cbCardCount))
	{
		m_cbOutCardUserFlag[wChairID] = 0;
		CString cstr = L"打出的牌手里没有";
		CTraceService::TraceString(cstr, TraceLevel_Warning);
		return false;
	}
	
	CMD_S_GT_OperateResult_CHU_DD struOutCard = { 0 };
	struOutCard.wOptUser = wChairID;
	struOutCard.cbCardType = cbCardType;
	CopyMemory(struOutCard.cbCardData, cbCardData, sizeof(struOutCard.cbCardData));

	//三带二单独排个序
	if (struOutCard.cbCardType == CARD_TYPE_THREE && cbCardCount>3)
	{
		MoveTripleToFront(struOutCard.cbCardData, cbCardCount);
	}

	//飞机单独排个序
	if (struOutCard.cbCardType == CARD_TYPE_AIRPLANE&& cbCardCount>6)
	{
		MoveTripleToFrontS(struOutCard.cbCardData, cbCardCount);
	}
	
	BYTE SpecialCard = 0;//最大的那张牌
	SpecialCard = GetSpecialCard(cbCardData, cbCardCount,cbCardType);

	//校检牌型
	if (!CheckCardType(struOutCard, cbCardData, cbCardCount, SpecialCard))
	{
		m_cbOutCardUserFlag[wChairID] = 0;
		CString cstr = L"校检牌型不合法";
		CTraceService::TraceString(cstr, TraceLevel_Warning);
		return false;
	}

	//算炸弹分
	if (struOutCard.cbCardType == CARD_TYPE_BOMB || struOutCard.cbCardType == CARD_TYPE_510K || struOutCard.cbCardType == CARD_TYPE_BOMBKING)
	{ 
		BombScore(wChairID, cbCardCount, struOutCard.cbCardType, struOutCard.cbCardData); 
	}

	//判断出的牌中是否有那张队友牌
	if (m_userCount == 4 && wChairID != m_wBankerUser && !m_IsJiaoDuPlay &&!m_mingduiyou)
	{
		if (FriendCard(struOutCard.cbCardData, cbCardCount))
		{
			CMD_S_DD_ShowYouOrDu_DD ShowYouOrDu;
			ZeroMemory(&ShowYouOrDu, sizeof(CMD_S_DD_ShowYouOrDu_DD));
			ShowYouOrDu.cbIsJiaoCard[wChairID] = 1;
			ShowYouOrDu.cbIsJiaoCard[m_wBankerUser] = 1;
			for (size_t i = 0; i < m_userCount; i++)
			{
				m_pITableFrame->SendTableData(i, SUB_S_SHOW_YOU_OR_DU, &ShowYouOrDu, sizeof(ShowYouOrDu));
			}
			RepayRecord(INVALID_CHAIR, SUB_S_SHOW_YOU_OR_DU, &ShowYouOrDu, sizeof(ShowYouOrDu));//开始纪录回放数据
		}
	}

	//判断是否为自由出牌
	BYTE cbIsFreeOut = BeOutCardFree(wChairID);
	struOutCard.cbIsFirst = cbIsFreeOut;
	if (!cbIsFreeOut)		//不是自由出牌
	{
		m_cbOutCardUserFlag[wChairID] = 0;
		if (!CanPickUp(struOutCard, cbCardCount, SpecialCard))
		{
			CString cstr = L"出的牌小于上家";
			CTraceService::TraceString(cstr, TraceLevel_Warning);
			return false;
		}
	}
	
	//将本次出牌手牌加入510k牌库
	AddCard(cbCardData, cbCardCount);

	//删除手牌
	if (!RemoveCard(wChairID, cbCardData, cbCardCount))
	{
		CString cstr = L"删除手牌出差";
		CTraceService::TraceString(cstr, TraceLevel_Warning);
		return false;
	}

	//出牌记录
	ZeroMemory(&m_struOutCard, sizeof(m_struOutCard));
	m_struOutCard.cbOutCardCount = cbCardCount;
	CopyMemory(m_struOutCard.cbOutCardData, cbCardData, sizeof(struOutCard.cbCardData));
	m_struOutCard.cbOutCardType = cbCardType;
	m_struOutCard.cbOutCardValue = SpecialCard;
	m_struOutCard.wOutCardUser = wChairID;

	m_listOutCard.push_back(m_struOutCard);
	//要牌记录
	m_cbResponse[wChairID] = 2;

	m_CardDataNum[wChairID] -= cbCardCount;
	struOutCard.cbLeftCard = m_CardDataNum[wChairID];
	struOutCard.Fenshu = m_Card510k[5] * 5 + (m_Card510k[10] + m_Card510k[13]) * 10;
	if (struOutCard.cbLeftCard == 0)
	{
		m_cbYouShu++;
		struOutCard.cbYouShu = m_cbYouShu;
		m_cbUserYouShu[wChairID] = m_cbYouShu;
		m_cbplaynum--;

		if (m_userCount == 4 && !m_IsJiaoDuPlay&& m_dingjubuda)
		{
			if (m_cbUserYouShu[wChairID] == 1 && m_TanPai[wChairID] + m_TanPai[m_Fenzu[wChairID]] == 200)// 当某玩家当头游+队友分满200分
			{
				IsDingJu = true;
				DingPlay[wChairID] = 1;
			}

			if (m_cbUserYouShu[wChairID] == 2 && m_cbUserYouShu[m_Fenzu[wChairID]] != 1 && m_TanPai[wChairID] > 4)//头游玩家+队友玩家抓分满100分，且二游玩家有5分或以上
			{
				int num = 0;
				int temp = 0;
				for (size_t i = 0; i < 4; i++)
				{
					if (i == wChairID || i == m_Fenzu[wChairID]) continue;
					num += m_TanPai[i];
					temp = i;//头游或者头游队友
				}

				if (num >= 100)
				{
					IsDingJu = true;
					DingPlay[temp] = 2;
				}
			}

			if (m_cbUserYouShu[wChairID] == 2 && m_cbUserYouShu[m_Fenzu[wChairID]] != 1 && m_TanPai[wChairID] > 105)//头游玩家+队友玩家抓分没满100分，且二游玩家有105分或以上
			{
				int temp = 0;
				for (size_t i = 0; i < 4; i++)
				{
					if (i == wChairID || i == m_Fenzu[wChairID]) continue;
					
					temp = i;//头游或者头游队友
				}
				IsDingJu = true;
				DingPlay[temp] = 3;
			}

			if (m_cbUserYouShu[wChairID] == 2 && m_cbUserYouShu[m_Fenzu[wChairID]] != 1 && m_TanPai[wChairID] == 200)//头游玩家 + 队友玩家抓分0分，且二游玩家抓200分
			{
				int temp = 0;
				for (size_t i = 0; i < 4; i++)
				{
					if (i == wChairID || i == m_Fenzu[wChairID]) continue;

					temp = i;//头游或者头游队友
				}
				IsDingJu = true;
				DingPlay[temp] = 3;
			}

		}
		
	}


	if (!m_twoplay)
	{
		for (size_t i = 0; i < m_userCount; i++)
		{
			if (i == wChairID)continue;
			if (m_CardDataNum[i] == 0)
			{
				TempWinnum[i] = false;
			}
		}
	}
	

	m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_OPERATE_CHU_RESULT_DD, &struOutCard, sizeof(struOutCard));
	m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_OPERATE_CHU_RESULT_DD, &struOutCard, sizeof(struOutCard));
	RepayRecord(INVALID_CHAIR, SUB_S_OPERATE_CHU_RESULT_DD, &struOutCard, sizeof(struOutCard));

	/*if (struOutCard.cbLeftCard == 0)
	{
		CMD_S_OUT_TEAMPOKERHAND cbTeammateCardData;
		for (size_t i = 0; i < 41; i++)
		{
			cbTeammateCardData.idUser = wChairID;
			cbTeammateCardData.cbTeamHandCardData[i] = m_cbCardData[(wChairID + 2) % 4][i];
		}
		m_pITableFrame->SendTableData(wChairID, SUB_S_OUT_TEAMPOKERHAND, &cbTeammateCardData, sizeof(cbTeammateCardData));
		RepayRecord(INVALID_CHAIR, SUB_S_OUT_TEAMPOKERHAND, &cbTeammateCardData, sizeof(cbTeammateCardData));
	}*/

	if (struOutCard.cbLeftCard == 0)
	{
		if (m_twoplay)
		{
			OnEventGameConclude(0, NULL, GER_NORMAL);
			return true;
		}
		if (m_userCount==3 && !m_twoplay)
		{
			if (m_IsJiaoDuPlay)
			{
				OnEventGameConclude(0, NULL, GER_NORMAL);
				return true;
			}
			else
			{
				if (struOutCard.cbYouShu==2)
				{
					OnEventGameConclude(0, NULL, GER_NORMAL);
					return true;
				}
				
			}
		}
		if (m_userCount == 4)
		{
			if (m_IsJiaoDuPlay)
			{
				OnEventGameConclude(0, NULL, GER_NORMAL);
				return true;
			}
			else
			{
				if (m_CardDataNum[m_Fenzu[wChairID]] == 0)
				{
					m_TanPai[wChairID] += m_Card510k[0x05] * 5 + (m_Card510k[0x0A] + m_Card510k[0x0d]) * 10;
					CMD_S_JianScore JianScore = { 0 };
					JianScore.updateScore[wChairID] = m_Card510k[0x05] * 5 + (m_Card510k[0x0A] + m_Card510k[0x0d]) * 10;
					CopyMemory(JianScore.nowScore, m_TanPai, sizeof(m_TanPai));
					m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_JIAN_SCORE_GT, &JianScore, sizeof(JianScore));
					m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_JIAN_SCORE_GT, &JianScore, sizeof(JianScore));
					for (auto& pair : m_Card510k) { pair.second = 0; }

					OnEventGameConclude(0, NULL, GER_NORMAL);
					return true;
				}
				else
				{
					CMD_S_OUT_TEAMPOKERHAND_DD FriendPock;
					FriendPock.User = m_Fenzu[wChairID];
					FriendPock.My = wChairID;
					m_pITableFrame->SendTableData(wChairID, SUB_S_OUT_TEAMPOKERHAND, &FriendPock, sizeof(FriendPock));
					RepayRecord(INVALID_CHAIR, SUB_S_OUT_TEAMPOKERHAND, &FriendPock, sizeof(FriendPock));

					if (m_CardDataNum[wChairID] != 0)
					{
						CString cstr = L"";
						cstr.Format(L"房间号%s,%d 正在查看别人的手牌，可能是%d玩家，但是他的手牌不为0！",m_gameConfig.sPrivateTableID,wChairID, m_Fenzu[wChairID]);
						CTraceService::TraceString(cstr, TraceLevel_Warning);
					}
					
				}
			}
		}
	}

	/*CString cstr = L"";
	cstr.Format(L"出牌函数结束 上家牌眼为：%d",m_struOutCard.cbOutCardValue);
	CTraceService::TraceString(cstr, TraceLevel_Warning);*/
	//下家操作
	return NextOperate(wChairID);
}

//用户操作
bool CTableFrameSinkOther::OnUserOperateCard(WORD wChairID, int cbOperateCode, BYTE cbOperateCard)
{
	switch (cbOperateCode)
	{
	case WIK_YAOBUQI:
	case WIK_PASS:
	{
		m_cbResponse[wChairID] = 1;

		int t_num = 0;
		for (size_t i = 0; i < 4; i++)
		{
			if (m_cbResponse[i] == 1)
			{
				t_num++;
			}
		}

		if (1 == m_cbOutCardUserFlag[wChairID])
		{
			CTraceService::TraceString(_T("已经操作了"), TraceLevel_Warning);
			return false;
		}
		m_cbOutCardUserFlag[wChairID] = 1;
		m_cbResponse[wChairID] = 1;

		CMD_S_GT_OperateResult_DD OperateResult;
		OperateResult.cbOperCode = cbOperateCode;
		OperateResult.wOptUser = wChairID;
		m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_OPERATE_RESULT_DD, &OperateResult, sizeof(OperateResult));
		m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_OPERATE_RESULT_DD, &OperateResult, sizeof(OperateResult));
		RepayRecord(INVALID_CHAIR, SUB_S_OPERATE_RESULT_DD, &OperateResult, sizeof(OperateResult));

		if (m_userCount == 4 && !m_IsJiaoDuPlay && (t_num == m_cbplaynum && m_CardDataNum[(wChairID + 1) % 4] == 0) && !(m_isJieFeng[(wChairID + 1) % 4]) && m_jiefeng)		//接风
		{
			if (m_CardDataNum[(wChairID + 1) % 4] == 0 && m_cbResponse[(wChairID + 1) % 4] == 2 && !(m_isJieFeng[(wChairID + 1) % 4]))
			{
				m_cbResponse[(wChairID + 1) % 4] = 0;//赢家不需要操作状态存储了
				//return NextOperate(wChairID, (wChairID + 3) % 4);
				return NextOperate(wChairID, m_Fenzu[(wChairID + 1)%4]);
			}
			else if (m_CardDataNum[(wChairID + 2) % 4] == 0 && m_cbResponse[(wChairID + 2) % 4] == 2 && !(m_isJieFeng[(wChairID + 2) % 4]))
			{
				m_cbResponse[(wChairID + 2) % 4] = 0;//赢家不需要操作状态存储了
				//return NextOperate(wChairID, ((wChairID + 2) + 2) % 4);
				return NextOperate(wChairID, m_Fenzu[(wChairID + 2) % 4]);
			}
			
		}

		//下家操作
		return NextOperate(wChairID);
	}
	case WIK_TISHI:
	{
		return OnUserHint(wChairID);
	}
	case WIK_END://定局不打结束
	{
		CMD_S_GT_OperateResult_DD OperateResult{0};
		OperateResult.cbOperCode = cbOperateCode;
		OperateResult.wOptUser = wChairID;
		for (size_t i = 0; i < m_userCount; i++)
		{
			if (m_CardDataNum[i] != 0 && i != wChairID)
			{
				DingJuCount++;
				OperateResult.overOptions[i] = 1;
				DXoverOptions[i] = 1;
			}
		}
		m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_OPERATE_RESULT_DD, &OperateResult, sizeof(OperateResult));
		m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_OPERATE_RESULT_DD, &OperateResult, sizeof(OperateResult));
		RepayRecord(INVALID_CHAIR, SUB_S_OPERATE_RESULT_DD, &OperateResult, sizeof(OperateResult));
		return true;
	}
	}
	return false;
}

//提示
bool CTableFrameSinkOther::OnUserHint(WORD wChairID)
{
	/*if (0 == m_cbHintNum)
	{
		CMD_S_GT_OperTipInfo HintResult = { 0 };
		m_pITableFrame->SendTableData(wChairID, SUB_S_OPERATE_TIP_GT, &HintResult, sizeof(HintResult));
		return true;
	}

	if (m_cbCurrentHintNum + 1 > m_cbHintNum)
		m_cbCurrentHintNum = 0;

	CMD_S_GT_OperTipInfo HintResult = { 0 };

	CopyMemory(HintResult.cbCardData, m_cbHintCard[m_cbCurrentHintNum], sizeof(m_cbHintCard[m_cbCurrentHintNum]));

	m_pITableFrame->SendTableData(wChairID, SUB_S_OPERATE_TIP_GT, &HintResult, sizeof(HintResult));
	m_cbCurrentHintNum++;*/

	if (m_cbHintNum_Show>(MAX_HINT_NUM_Poker-1))
	{
		CString cstr = L"";
		cstr.Format(L"提示超出最大值");
		CTraceService::TraceString(cstr, TraceLevel_Normal);

		m_cbHintNum_Show = 0;
		m_cbCurrentHintNum_Show = 0;
		CMD_S_GT_OperTipInfo_DD HintResult = { 0 };
		m_pITableFrame->SendTableData(wChairID, SUB_S_OPERATE_TIP_DD, &HintResult, sizeof(HintResult));
		return true;
	}

	if (0 == m_cbHintNum_Show)
	{
		CMD_S_GT_OperTipInfo_DD HintResult = { 0 };
		m_pITableFrame->SendTableData(wChairID, SUB_S_OPERATE_TIP_DD, &HintResult, sizeof(HintResult));
		return true;
	}

	if (m_cbCurrentHintNum_Show + 1 > m_cbHintNum_Show)
		m_cbCurrentHintNum_Show = 0;

	CMD_S_GT_OperTipInfo_DD HintResult = { 0 };

	CopyMemory(HintResult.cbCardData, m_cbHintCard_Show[m_cbCurrentHintNum_Show], sizeof(m_cbHintCard_Show[m_cbCurrentHintNum_Show]));

	m_pITableFrame->SendTableData(wChairID, SUB_S_OPERATE_TIP_DD, &HintResult, sizeof(HintResult));
	m_cbCurrentHintNum_Show++;
	return true;
}


//===============辅助函数=======================//

//混乱扑克
//BYTE CTableFrameSinkOther::RandCardData(BYTE* CardData, WORD wRoomId)
//{
//	BYTE* cbCardData = m_cbRepertoryCard;
//	BYTE* cbCardDataTemp = CardData;
//	BYTE cbMaxCount = m_cbCardNum;
//
//	//混乱扑克
//	srand(time(0) * wRoomId); //随机种子由当前时间和房间ID生成
//	BYTE cbRandCount = 0, cbPosition = 0;
//	do
//	{
//		cbPosition = rand() % (cbMaxCount - cbRandCount);
//		cbCardData[cbRandCount++] = cbCardDataTemp[cbPosition];
//		cbCardDataTemp[cbPosition] = cbCardDataTemp[cbMaxCount - cbRandCount];
//	} while (cbRandCount < cbMaxCount);
//	cbRandCount = 0, cbPosition = 0;
//	ZeroMemory(cbCardDataTemp, sizeof(cbCardDataTemp));
//	CopyMemory(cbCardDataTemp, cbCardData, m_cbCardNum*sizeof(BYTE));
//	ZeroMemory(cbCardData, sizeof(cbCardData));
//	do//洗牌了两次
//	{
//		cbPosition = rand() % (cbMaxCount - cbRandCount);
//		cbCardData[cbRandCount++] = cbCardDataTemp[cbPosition];
//		cbCardDataTemp[cbPosition] = cbCardDataTemp[cbMaxCount - cbRandCount];
//	} while (cbRandCount < cbMaxCount);
//	return cbMaxCount;
//}


BYTE CTableFrameSinkOther::RandCardData(BYTE cbCardData[], BYTE cbMaxCardCount, int tableID)
{
	BYTE cbCardDataTemp[MAX_REPERTORY_DD];
	BYTE cbMaxCount = cbMaxCardCount < MAX_REPERTORY_DD ? cbMaxCardCount : MAX_REPERTORY_DD;

	const BYTE	m_cbCardDataArray[MAX_REPERTORY_DD] = {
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
	};

	//混乱准备
	CopyMemory(cbCardDataTemp, m_cbCardDataArray, cbMaxCardCount);

	//混乱扑克
	BYTE cbRandCount = 0, cbPosition = 0;
	srand(time(0) * tableID);
	do
	{
		cbPosition = rand() % (cbMaxCount - cbRandCount);
		cbCardData[cbRandCount++] = cbCardDataTemp[cbPosition];
		cbCardDataTemp[cbPosition] = cbCardDataTemp[cbMaxCount - cbRandCount];
	} while (cbRandCount < cbMaxCount);
	cbRandCount = 0, cbPosition = 0;
	ZeroMemory(cbCardDataTemp, sizeof(cbCardDataTemp));
	CopyMemory(cbCardDataTemp, cbCardData, sizeof(cbCardDataTemp));

	BYTE cbSafeCount = min(cbMaxCardCount, MAX_REPERTORY_DD);
	//ZeroMemory(cbCardData, sizeof(cbCardData));
	ZeroMemory(cbCardData, cbSafeCount);
	do
	{
		cbPosition = rand() % (cbMaxCount - cbRandCount);
		cbCardData[cbRandCount++] = cbCardDataTemp[cbPosition];
		cbCardDataTemp[cbPosition] = cbCardDataTemp[cbMaxCount - cbRandCount];
	} while (cbRandCount < cbMaxCount);
	return cbMaxCount;
}


//BYTE CTableFrameSinkOther::RandCardData(BYTE* CardData, WORD wRoomId)
//{
//	if (CardData == nullptr) return 0;
//	BYTE cbMaxCount = m_cbCardNum;
//	if (cbMaxCount == 0) return 0;
//
//	// 安全拷贝输入数组到临时容器
//	std::vector<BYTE> temp(CardData, CardData + cbMaxCount);
//
//	// 使用可变种子（房间 id 参与）初始化随机数发生器
//	unsigned int seed = static_cast<unsigned int>(time(nullptr)) ^ static_cast<unsigned int>(wRoomId);
//	srand(seed);
//
//	// Fisher–Yates 洗牌
//	for (int i = cbMaxCount - 1; i > 0; --i)
//	{
//		int j = rand() % (i + 1);
//		std::swap(temp[i], temp[j]);
//	}
//
//	// 将随机结果复制到 m_cbRepertoryCard（确保拷贝长度正确）
//	memcpy(m_cbRepertoryCard, temp.data(), cbMaxCount * sizeof(BYTE));
//
//	// 返回牌数
//	return cbMaxCount;
//}




void CTableFrameSinkOther::Transformation(std::vector<std::vector<CardAndColor>>& Temp)
{
	BYTE Card[HANDCARD_NUM_DD] = { 0 };
	for (size_t i = 0; i < 4; i++)
	{
		ZeroMemory(Card, sizeof(Card));
		std::copy(m_cbCardData[i], m_cbCardData[i] + HANDCARD_NUM_DD, Card);
		for (size_t j = 0; j < HANDCARD_NUM_DD; j++)
		{
			BYTE tempCard = Card[j] & 0x0f;
			BYTE tempColos = Card[j] & 0xf0;
			Temp[i][tempCard].Value = tempCard;
			Temp[i][tempCard].Num++;

			if (tempColos == 0x00)
			{
				Temp[i][tempCard].Black++;
				Temp[i][tempCard].HT++;
			}
			if (tempColos == 0x20)
			{
				Temp[i][tempCard].Black++;
				Temp[i][tempCard].MH++;
			}
			if (tempColos == 0x10 )
			{
				Temp[i][tempCard].Red++;
				Temp[i][tempCard].TX++;
			}
			if (tempColos == 0x30)
			{
				Temp[i][tempCard].Red++;
				Temp[i][tempCard].FK++;
			}
		}
	}
}

void CTableFrameSinkOther::NiaoWangNum()
{
	int TempNum = 0;
	for (size_t i = 0; i < 4; i++)
	{
		if (m_niaowang[i] == 1)
		{
			TempNum++;
		}
	}

	if (TempNum==3)		//三人鸟王
	{
		int temp = 0;
		int k = 0;
		for (size_t i = 0; i < 4; i++)
		{
			if (m_niaowang[i] == 1)
			{
				m_Niao[i]-= (m_cbCardIndex[i][14] + m_cbCardIndex[i][15]) * 6;
				temp += (m_cbCardIndex[i][14] + m_cbCardIndex[i][15]) * 6;
			}
			else
			{
				k = i;
			}
		}
		m_Niao[k] += temp;
	}

	if (TempNum == 2)
	{
		for (size_t i = 0; i < 4; i++)
		{
			int j = i+1;
			if (i > 3){ j = 0; }
			if (m_niaowang[i] == 1 && m_niaowang[j] == 1)	//不同队鸟王   
			{
				
				m_Niao[i] -= (m_cbCardIndex[i][14] + m_cbCardIndex[i][15]) * 3;
				m_Niao[j] -= (m_cbCardIndex[j][14] + m_cbCardIndex[j][15]) * 3;
				m_Niao[(i + 2) % 4] += (m_cbCardIndex[i][14] + m_cbCardIndex[i][15]) * 3;
				m_Niao[(j + 2) % 4] += (m_cbCardIndex[j][14] + m_cbCardIndex[j][15]) * 3;
				break;
			}
			else                                           //同一队鸟王
			{
				if (m_niaowang[i] == 1)
				{
					m_Niao[i] -= (m_cbCardIndex[i][14] + m_cbCardIndex[i][15]) * 3;
					m_Niao[(i + 2) % 4] -= (m_cbCardIndex[(i + 2) % 4][14] + m_cbCardIndex[(i + 2) % 4][15]) * 3;

					int temp = (m_cbCardIndex[i][14] + m_cbCardIndex[i][15]) * 3 + (m_cbCardIndex[(i + 2) % 4][14] + m_cbCardIndex[(i + 2) % 4][15]) * 3;
					if (temp % 2 == 0)
					{
						m_Niao[j] += temp / 2;
						m_Niao[(j + 2) % 4] += temp / 2;
					}
					else
					{
						int index = (i + 1) % 4;//对手
						int temp0 = ComparingBombs(index);//比较谁的炸弹更大
						m_Niao[temp0] += temp / 2 + 1;
						m_Niao[(temp0 + 2) % 4] += temp / 2;
					}
					break;
				}
			}
		}
	}

	if (TempNum == 1)
	{
		for (size_t i = 0; i < 4; i++)
		{
			if (m_niaowang[i] == 1)
			{

				m_Niao[i] -= (m_cbCardIndex[i][14] + m_cbCardIndex[i][15]) * 3;
				if (!m_Fafen)
				{
					m_Niao[(i + 2) % 4] += (m_cbCardIndex[i][14] + m_cbCardIndex[i][15]) * 3;
				}
				else
				{
					for (size_t j = 0; j < 4; j++)
					{
						if (i == j)continue;
						m_Niao[j] += (m_cbCardIndex[i][14] + m_cbCardIndex[i][15]);
					}
				}

			}
		}
	}
}

int CTableFrameSinkOther::ComparingBombs(int index)//打盾不会运行这个函数，忽略std::copy的问题
{
	int teammate = (index + 2)%4;

	BYTE indexCard[CardType_GT] = { 0 };
	BYTE teammateCard[CardType_GT] = { 0 };

	std::copy(m_cbCardIndex[index], m_cbCardIndex[index] + CardType_GT, indexCard);
	std::copy(m_cbCardIndex[teammate], m_cbCardIndex[teammate] + CardType_GT, teammateCard);

	auto maxIter = std::max_element(std::begin(indexCard), std::end(indexCard)-3);	// 找到最大元素的迭代器,最后三个元素不比较（小王 大王 癞子）
	BYTE maxValueTemp = *maxIter;
	BYTE maxValue = maxValueTemp + indexCard[14] + indexCard[15] + indexCard[16];
	int maxIndex = std::distance(std::begin(indexCard), maxIter);// 获取最大值和索引

	auto maxIter2 = std::max_element(std::begin(teammateCard), std::end(teammateCard) - 3);
	BYTE maxValueTemp2 = *maxIter2;
	BYTE maxValue2 = maxValueTemp2 + teammateCard[14] + teammateCard[15] + teammateCard[16];
	int maxIndex2 = std::distance(std::begin(teammateCard), maxIter2);

	if (maxValue==maxIndex2)
	{
		return maxIndex > maxIndex2 ? index : teammate;
	}
	else
	{
		return maxValue>maxValue2 ? index : teammate;
	}
}

void CTableFrameSinkOther::JiangfaNum(int index, int Soure)
{
	for (size_t i = 0; i < 4; i++)
	{
		if (i == index)continue;
		m_Jiang[i] -= Soure;
	}
	m_Jiang[index] += Soure * 3;
}

bool CTableFrameSinkOther::IsValidCard(BYTE Card)
{
	BYTE cbValue = (Card&MASK_VALUE);
	BYTE cbColor = (Card&MASK_COLOR) >> 4;
	return (((cbValue >= 1) && (cbValue <= 0x0d) && (cbColor <= 3)) || ((cbValue == 0x0e || cbValue == 0x0f) && cbColor == 4) || (cbValue == 0x01 && cbColor==5));
}

int CTableFrameSinkOther::GetCardCount(BYTE* cbHandCard)
{
	for (BYTE i = 1; i <= 27; ++i)
	{
		if (cbHandCard[i] == 0)
			return i;
	}
	return 27;
}

bool CTableFrameSinkOther::IsCunzaiCardData(WORD wChairID, BYTE cbCardData[], int num)
{
	int n = sizeof(m_cbCardData[wChairID]) / sizeof(m_cbCardData[wChairID][0]);
	std::vector<BYTE> g_vec(m_cbCardData[wChairID], m_cbCardData[wChairID] + n);

	std::vector<BYTE> t_vec(cbCardData, cbCardData + num);

	std::unordered_map<BYTE, BYTE> countA;
	for (auto num : g_vec) 
	{
		countA[num]++;
	}

	for (auto num:t_vec)
	{
		if (countA.find(num) == countA.end() || countA[num] <= 0){ return false; }
		countA[num]--;
	}
	return true;
}

bool CTableFrameSinkOther::BeOutCardFree(WORD wChairID)
{
	for (BYTE i = 0; i < GAME_PLAYER; ++i)
	{
		if (i == wChairID) continue;
		if (m_cbResponse[i] == 2)
			return false;
	}

	ZeroMemory(m_cbResponse, sizeof(m_cbResponse));
	return true;
}

BYTE CTableFrameSinkOther::GetSpecialCard(BYTE cbCardData[], int cbCardCount,BYTE cbCardType)
{
	std::vector<BYTE> t_vec(cbCardData, cbCardData + cbCardCount);
	
	if (cbCardType == CARD_TYPE_SINGLE||
		cbCardType == CARD_TYPE_PAIR || 
		cbCardType == CARD_TYPE_SINGLE_STRAIGHT ||
		cbCardType == CARD_TYPE_PAIR_STRAIGHT)
	{
		std::sort(t_vec.begin(), t_vec.end(), [this](BYTE a, BYTE b) 
		{
			BYTE a_low = a & 0x0F;
			BYTE b_low = b & 0x0F;
			BYTE a_point = CardPoint(a_low);
			BYTE b_point = CardPoint(b_low);
			return a_point > b_point;
		});

		return CardPoint(t_vec[0] & 0x0f);
	}

	if (cbCardType == CARD_TYPE_THREE)
	{
		for (auto &it : t_vec)
		{
			it &= 0x0f;
		}

		int counts[256] = { 0 };
		for (BYTE value : t_vec)
		{
			counts[value]++;
		}

		size_t write_idx = 0;
		for (BYTE value : t_vec)
		{
			if (counts[value] > 2) 
			{
				t_vec[write_idx++] = value;
			}
		}

		t_vec.resize(write_idx);

		std::sort(t_vec.begin(), t_vec.end(), [](int a, int b){return a > b; });

		return CardPoint(t_vec[0] & 0x0f);
	}

	if (cbCardType == CARD_TYPE_AIRPLANE)
	{
		for (auto &it : t_vec)
		{
			it &= 0x0f;
		}

		int counts[256] = { 0 };
		for (BYTE value : t_vec)
		{
			counts[value]++;
		}

		std::vector<BYTE> three_cards;
		for (int i = 0; i < 256; i++)
		{
			if (counts[i] >= 3)
			{
				three_cards.push_back(i);
			}
		}

		if (three_cards.size() < 2)
			return three_cards.empty() ? 0 : three_cards[0];

		for (auto &it : three_cards)
		{
			it=CardPoint(it);
		}
		
		// 降序排序
		std::sort(three_cards.begin(), three_cards.end(), [](BYTE a, BYTE b){
			return a > b;
		});

		// 找最大的连续对
		BYTE max_plane_value = 0;
		for (size_t i = 0; i < three_cards.size() - 1; i++)
		{
			if (three_cards[i] - 1 == three_cards[i + 1])
			{
				max_plane_value = three_cards[i];
				break;
			}
		}



		if (max_plane_value > 0)
			return max_plane_value;
		else
			return three_cards[0];
		
	}

	if (cbCardType == CARD_TYPE_BOMB||
		cbCardType == CARD_TYPE_BOMBKING ||
		cbCardType == CARD_TYPE_510K)
	{
		if (cbCardType == CARD_TYPE_510K &&cbCardCount == 3)
		{
			if (((t_vec[0] & 0xf0) == (t_vec[1] & 0xf0) && (t_vec[1] & 0xf0) == (t_vec[2] & 0xf0)))
			{
				return 101;
			}
			return 100;
		}
		if (cbCardType == CARD_TYPE_BOMB &&cbCardCount == 4){ return 101 + CardPoint(t_vec[0] & 0x0f); }
		if (cbCardType == CARD_TYPE_BOMBKING &&cbCardCount == 2)
		{
			if (t_vec[0] != t_vec[1])//追加的大小王类型
			{
				return 117;
			}
			else
			{
				if (t_vec[0] == 0x4e)
				{
					return 118;
				}
				return 119;
			}
		}
		if (cbCardType == CARD_TYPE_BOMB &&cbCardCount == 5){ return 120 + CardPoint(t_vec[0] & 0x0f); }
		if (cbCardType == CARD_TYPE_BOMB &&cbCardCount == 6){ return 134 + CardPoint(t_vec[0] & 0x0f); }
		if (cbCardType == CARD_TYPE_510K &&cbCardCount == 9){ return 150; }
		if (cbCardType == CARD_TYPE_BOMBKING &&cbCardCount == 3){ return 151; }
		if (cbCardType == CARD_TYPE_BOMB &&cbCardCount == 7){ return 152 + CardPoint(t_vec[0] & 0x0f); }
		if (cbCardType == CARD_TYPE_BOMB &&cbCardCount == 8){ return 166 + CardPoint(t_vec[0] & 0x0f); }
		if (cbCardType == CARD_TYPE_510K &&cbCardCount == 12){ return 182; }
		if (cbCardType == CARD_TYPE_BOMBKING &&cbCardCount == 4 ){ return 183; }
		if (cbCardType == CARD_TYPE_510K &&cbCardCount == 15){ return 184; }
		if (cbCardType == CARD_TYPE_510K &&cbCardCount == 18){ return 185; }
		if (cbCardType == CARD_TYPE_510K &&cbCardCount == 21){ return 186; }
		if (cbCardType == CARD_TYPE_510K &&cbCardCount == 24){ return 187; }
	}
}

bool CTableFrameSinkOther::CheckCardType(CMD_S_GT_OperateResult_CHU_DD& struOutCard, BYTE cbColorCardData[], BYTE CardCount, BYTE& SpecialCard)
{
	BYTE* cbCardData = struOutCard.cbCardData;
	bool bIsOk = false;
	switch (struOutCard.cbCardType)
	{
	case CARD_TYPE_SINGLE:
	{
		if (CardCount==1)
		{
			bIsOk = true;
			//SpecialCard = CardPoint((cbCardData[0] & 0x0f));
		}
		break;
	}
	case CARD_TYPE_PAIR:
	{
		if (CardCount == 2)
		{
			bIsOk = true;
			//SpecialCard = CardPoint((cbCardData[0] & 0x0f));
		}
		break;
	}
	case CARD_TYPE_THREE:
	{
		if (CardCount >= 3 && CardCount <= 5)
		{
			int CardNum = CardThree(cbCardData, CardCount);
			if (!CardCount)
			{
				bIsOk = true;
				//SpecialCard = CardPoint((cbCardData[0] & 0x0f));
			}
		}
		break;
	}
	case CARD_TYPE_BOMB:
	{
		if (CardCount >= 4)
		{
			int CardNum = CardBomb(cbCardData, CardCount);
			if (CardNum == CardCount)
			{
				bIsOk = true;
				//SpecialCard = CardPoint((cbCardData[0] & 0x0f));
			}
		}
		break;
	}
	case CARD_TYPE_SINGLE_STRAIGHT:
	{
		if (CardCount >= 5)
		{
			int CardNum = CardNums(cbCardData, CardCount,1);
			if (CardNum == CardCount)
			{
				bIsOk = true;
				//SpecialCard = CardPoint((cbCardData[0] & 0x0f));
			}
		}
		break;
	}
	case CARD_TYPE_PAIR_STRAIGHT:
	{
		if ((CardCount >= 4) && (CardCount % 2 == 0))
		{
			int CardNum = CardNums(cbCardData, CardCount,2);
			if (CardNum == (CardCount / 2))
			{
				bIsOk = true;
				//SpecialCard = CardPoint((cbCardData[0] & 0x0f));
			}
		}
		break;
	}
	case CARD_TYPE_AIRPLANE:
	{
		if ((CardCount >= 6) && (CardCount % 3 == 0))
		{
			int CardNum = CardNums(cbCardData, CardCount, 3);
			if (CardNum == (CardCount / 3))
			{
				bIsOk = true;
				//SpecialCard = CardPoint((cbCardData[0] & 0x0f));
			}
		}
		break;
	}
	default:
		break;
	}
	return true;
}

BYTE CTableFrameSinkOther::CardPoint(BYTE cardValue)
{
	if (cardValue == 0x01 || cardValue == 0x02 || cardValue == 0x0e || cardValue == 0x0f)
	{
		return cardValue += 13;
	}
	return cardValue;
}

BYTE CTableFrameSinkOther::CardNums(BYTE cbColorCardData[], BYTE CardCount, int num)
{
	std::vector<BYTE> VCard(cbColorCardData, cbColorCardData + CardCount);
	for (auto& it : VCard)
	{
		if (it == 0x4e || it == 0x4f || it == 0x51)
		{
			return 0;
		}
		it &= 0x0f;
		if (it == 0x02)
		{
			return 0;
		}
	}

	std::unordered_map<BYTE, int> umap;
	for (auto& card : VCard)
	{
		umap[card]++;
	}
	for (const auto& pair : umap)
	{
		if (pair.second != num)
		{
			return 0;
		}
	}

	std::set<int> s(VCard.begin(), VCard.end());//借助set去重
	VCard = std::vector<BYTE>(s.begin(), s.end());

	//两两之间相差不为1就返回0
	for (size_t i = 1; i < VCard.size(); i++)
	{
		if (VCard[i] - VCard[i - 1] != 1)
		{
			return 0;
		}
	}
	return VCard.size();
}

BYTE CTableFrameSinkOther::CardThree(BYTE cbColorCardData[], BYTE CardCount)
{
	std::vector<BYTE> VCard(cbColorCardData, cbColorCardData + CardCount);
	for (auto& it : VCard)
	{
		if (it == 0x4e || it == 0x4f || it == 0x51)
		{
			return 0;
		}
		it &= 0x0f;
	}

	std::set<int> s(VCard.begin(), VCard.end());//借助set去重
	VCard = std::vector<BYTE>(s.begin(), s.end());

	if (VCard.size()<0 || VCard.size()>3)
	{
		return 0;
	}
	return VCard.size();
}

BYTE CTableFrameSinkOther::CardBomb(BYTE cbColorCardData[], BYTE CardCount)
{
	std::vector<BYTE> VCard(cbColorCardData, cbColorCardData + CardCount);

	if (CardCount == 4 || CardCount == 5)		//四炸五炸不能带王和癞子
	{
		for (auto &it : VCard)
		{
			if (it == 0x4e || it == 0x4f || it==0x51){ return 0; }
		}
		VCard.erase(std::remove_if(VCard.begin(), VCard.end(), [&](BYTE x)//走不到这里了
		{
			if (x == 0x51) return true;
			return false;
		}), VCard.end());
	}
	else					//六炸及以上(王和癞子只能和五炸及以上的炸弹组成更大的炸弹)
	{
		std::vector<BYTE> TCard{ 0x4e, 0x4f, 0x51 };
		VCard.erase(std::remove_if(VCard.begin(), VCard.end(), [&](BYTE x)
		{
			for (auto it : TCard)
			{
				if (x == it) return true;
			}
			return false;
		}), VCard.end());
	}

	for (auto& it:VCard)
	{
		it = it & 0x0f;
	}
	std::set<int> s(VCard.begin(), VCard.end());//借助set去重
	VCard = std::vector<BYTE>(s.begin(), s.end());
	if (VCard.size() != 1)
	{
		return 0;
	}
	return CardCount;
}

bool CTableFrameSinkOther::CanPickUp(CMD_S_GT_OperateResult_CHU_DD& struOutCard, BYTE CardCount, BYTE SpecialCard)
{
	//是否大于上家牌眼
	if (SpecialCard>m_struOutCard.cbOutCardValue)
	{
		return true;
	}
	else
	{
		return false;
	}
}

bool CTableFrameSinkOther::RemoveCard(WORD wChairId,BYTE cbCardData[], BYTE cbCardCount)
{
	for (size_t i = 0; i < cbCardCount; i++)
	{
		BYTE Card = cbCardData[i] & 0x0f;
		if (m_cbCardIndex[wChairId][Card]>0)
		{
			m_cbCardIndex[wChairId][Card]--; 
			for (size_t j = 0; j < 27; j++)
			{
				if (m_cbCardData[wChairId][j] == cbCardData[i]){ m_cbCardData[wChairId][j] = 0; break; }
			}		
		}
		else
		{
			return false;
		}
	}
	return true;
}

bool CTableFrameSinkOther::NextOperate(WORD wChairId,WORD wCahirGiveID)
{
	bool IsJieFeng = false;
	CMD_S_GT_OperateNotify_DD Operate = {0};
	if (wCahirGiveID != INVALID_CHAIR)
	{
		m_isJieFeng[wCahirGiveID] = true;
		m_wCurrentUser = wCahirGiveID;
		Operate.cbIsFirst = 1;
		IsJieFeng = true;
	}
	else
	{
		m_wCurrentUser = (wChairId + 1) % m_userCount;
		if (m_twoplay && m_wCurrentUser==1)
		{
			return NextOperate(m_wCurrentUser);
		}
		if (0 < m_cbUserYouShu[m_wCurrentUser])//结束了往后推一位
		{
			m_isJieFeng[m_Fenzu[m_wCurrentUser]] = true;//上轮赢家的对家在结束第一圈后没接风成功，则后续无法再接风了
			m_cbResponse[m_wCurrentUser] = 0;//赢家不需要操作状态存储了

			//刚赢，还没收510k的分数

			if (TempWinnum[m_wCurrentUser])
			{
				TempWin[m_wCurrentUser] = true;
				TempWinnum[m_wCurrentUser] = false;
			}
			
			return NextOperate(m_wCurrentUser);
		}
	}

	m_cbOutCardUserFlag[m_wCurrentUser] = 0;
	Operate.cbActionMask = WIK_TISHI | WIK_CHUPAI;

	//发送操作通知
	Operate.wOptUser = m_wCurrentUser;
	if (!IsJieFeng)
	{
		if (!BeOutCardFree(m_wCurrentUser))
		{
			Operate.cbIsFirst = 0;
			JudgeOperateType(m_wCurrentUser);

			//if (0 == m_cbHintNum)
			//{
			//	//如果大不起，则只显示不出
			//	Operate.cbActionMask = WIK_YAOBUQI;
			//}
			//else
			//{
			//	//非自由出牌
			//	Operate.cbActionMask |= WIK_PASS;
			//}

			if (!JudgeOperate(m_wCurrentUser))
			{
				//如果大不起，则只显示不出
				Operate.cbActionMask = WIK_YAOBUQI;
			}
			else
			{
				//非自由出牌
				Operate.cbActionMask |= WIK_PASS;
			}

			if (IsDingJu)
			{
				Operate.cbActionMask |= WIK_END;
			}
		}
		else
		{
			//普通自由出牌
			Operate.cbIsFirst = 1;
		}
	}
	m_wCurrentOperate = Operate.cbActionMask;

	if (IsJieFeng || Operate.cbIsFirst == 1)
	{
		//自由出牌提醒算法

		if (IsJieFeng)
		{
			m_TanPai[m_Fenzu[m_wCurrentUser]] += m_Card510k[0x05] * 5 + (m_Card510k[0x0A] + m_Card510k[0x0d]) * 10;
			CMD_S_JianScore_DD JianScore = { 0 };
			JianScore.updateScore[(wCahirGiveID + 2) % 4] = m_Card510k[0x05] * 5 + (m_Card510k[0x0A] + m_Card510k[0x0d]) * 10;
			CopyMemory(JianScore.nowScore, m_TanPai, sizeof(m_TanPai));
			m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_JIAN_SCORE_DD, &JianScore, sizeof(JianScore));
			m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_JIAN_SCORE_DD, &JianScore, sizeof(JianScore));
			for (auto& pair : m_Card510k) { pair.second = 0; }
		}
		else
		{
			BYTE TempUser = 255;
			for (size_t i = 0; i < m_userCount; i++)
			{
				if (i == 1 && m_twoplay) continue;
				if (TempWin[i])TempUser = i;
			}

			if (TempUser!=255)
			{
				if (TempUser>3)
				{
					CString cstr = L"";
					cstr.Format(L"B未能初始化，TempUser:%d", TempUser);
					CTraceService::TraceString(cstr, TraceLevel_Warning);
					TempUser = 0;
				}
				m_TanPai[TempUser] += m_Card510k[0x05] * 5 + (m_Card510k[0x0A] + m_Card510k[0x0d]) * 10;
				CMD_S_JianScore_DD JianScore = { 0 };
				JianScore.updateScore[TempUser] = m_Card510k[0x05] * 5 + (m_Card510k[0x0A] + m_Card510k[0x0d]) * 10;
				CopyMemory(JianScore.nowScore, m_TanPai, sizeof(m_TanPai));
				m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_JIAN_SCORE_DD, &JianScore, sizeof(JianScore));
				m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_JIAN_SCORE_DD, &JianScore, sizeof(JianScore));
				for (auto& pair : m_Card510k) { pair.second = 0; }
				TempWin[TempUser] = false;

				//定局不打
				if (m_userCount == 4 && !m_IsJiaoDuPlay && m_dingjubuda)
				{
					if (m_cbUserYouShu[TempUser] == 2 && m_cbUserYouShu[m_Fenzu[TempUser]] != 1 && m_TanPai[TempUser] > 104)//头游玩家+队友玩家抓分没满100分，且二游玩家有105分或以上(二游玩家最后一手牌没人接触发)
					{
						int num = 0;
						int temp = 0;
						for (size_t i = 0; i < 4; i++)
						{
							if (i == TempUser || i == m_Fenzu[TempUser])continue;
							num += m_TanPai[i];
							temp = i;//头游或者头游队友随便一个人
						}

						if (num<100)
						{
							IsDingJu = true;
							DingPlay[temp] = 3;
						}
					}

					if (m_cbUserYouShu[TempUser] == 2 && m_cbUserYouShu[m_Fenzu[TempUser]] != 1 && m_TanPai[TempUser] == 200)//头游玩家 + 队友玩家抓分0分，且二游玩家抓200分。
					{
						int temp = 0;
						for (size_t i = 0; i < 4; i++)
						{
							if (i == TempUser || i == m_Fenzu[TempUser])continue;
							temp = i;//头游或者头游队友随便一个人
						}
						
						IsDingJu = true;
						DingPlay[temp] = 4;
					}
				}
				//========
			}
			else
			{
				m_TanPai[m_wCurrentUser] += m_Card510k[0x05] * 5 + (m_Card510k[0x0A] + m_Card510k[0x0d]) * 10;
				CMD_S_JianScore_DD JianScore = { 0 };
				JianScore.updateScore[m_wCurrentUser] = m_Card510k[0x05] * 5 + (m_Card510k[0x0A] + m_Card510k[0x0d]) * 10;
				CopyMemory(JianScore.nowScore, m_TanPai, sizeof(m_TanPai));
				m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_JIAN_SCORE_DD, &JianScore, sizeof(JianScore));
				m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_JIAN_SCORE_DD, &JianScore, sizeof(JianScore));
				for (auto& pair : m_Card510k) { pair.second = 0; }

				//定局不打
				if (m_userCount == 4 && !m_IsJiaoDuPlay && m_dingjubuda)
				{
					if (m_cbUserYouShu[m_Fenzu[m_wCurrentUser]] == 1 && m_TanPai[m_wCurrentUser] + m_TanPai[m_Fenzu[m_wCurrentUser]]==200)//当某玩家当头游+队友分满200分(先决出头游再抓满两百分)
					{
						IsDingJu = true;
						DingPlay[m_wCurrentUser] = 1;
					}

					if (m_cbUserYouShu[m_Fenzu[m_wCurrentUser]] == 1 && m_TanPai[m_wCurrentUser] + m_TanPai[m_Fenzu[m_wCurrentUser]] >= 100)//头游玩家+队友玩家抓分满100分，且二游玩家有5分或以上。(先决出头游再抓满一百分)
					{
						for (size_t i = 0; i < 4; i++)
						{
							if (i == m_wCurrentUser || i == m_Fenzu[m_wCurrentUser]) continue;
							if (m_cbUserYouShu[i] == 2 && m_TanPai[i]>4)
							{
								IsDingJu = true;
								DingPlay[m_wCurrentUser] = 2;
							}
						}
					}
				}
				//========
			}
			
		}

		//FreePromptAlgorithm(m_wCurrentUser);
		FreePromptAlgorithm_PLM(m_wCurrentUser);
		if (IsDingJu)
		{
			Operate.cbActionMask |= WIK_END;
			m_wCurrentOperate = Operate.cbActionMask;
		}
		CopyMemory(&m_OperateResult, &Operate, sizeof(CMD_S_GT_OperateNotify_DD));
		m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_OPERATE_NOTIFY_DD, &Operate, sizeof(CMD_S_GT_OperateNotify_DD));//发送数据 
		m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_OPERATE_NOTIFY_DD, &Operate, sizeof(CMD_S_GT_OperateNotify_DD));
		RepayRecord(INVALID_CHAIR, SUB_S_OPERATE_NOTIFY_DD, &Operate, sizeof(CMD_S_GT_OperateNotify_DD));
		return true;
	}

	if (Operate.cbActionMask == WIK_YAOBUQI)
	{
		if (IsDingJu)
		{
			Operate.cbActionMask |= WIK_END;
			m_wCurrentOperate = Operate.cbActionMask;
		}
		CopyMemory(&m_OperateResult, &Operate, sizeof(CMD_S_GT_OperateNotify_DD));
		for (BYTE i = 0; i < GAME_PLAYER; i++)
		{
			if (m_wCurrentUser == i)
			{
				Operate.cbOptTime = 10;
				m_pITableFrame->SendTableData(i, SUB_S_OPERATE_NOTIFY_DD, &Operate, sizeof(Operate));
			}
			else
			{
				Operate.cbOptTime = 10;
				m_pITableFrame->SendTableData(i, SUB_S_OPERATE_NOTIFY_DD, &Operate, sizeof(Operate));
			}
		}
	}
	else
	{
		if (IsDingJu)
		{
			Operate.cbActionMask |= WIK_END;
			m_wCurrentOperate = Operate.cbActionMask;
		}
		CopyMemory(&m_OperateResult, &Operate, sizeof(CMD_S_GT_OperateNotify_DD));
		Operate.cbOptTime = 10;//缺省
		m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_OPERATE_NOTIFY_DD, &Operate, sizeof(Operate));
	}
	Operate.cbOptTime = 10;//有可能当前玩家是最后一名且要不起
	m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_OPERATE_NOTIFY_DD, &Operate, sizeof(Operate));
	return true;
}

void CTableFrameSinkOther::BombScore(WORD wChairId, BYTE CardCount, WORD Type,BYTE cbCardData[])
{
	std::vector<BYTE> TempCard{ cbCardData, cbCardData + CardCount };
	int black = 0;
	int red = 0;
	int minking = 0; 
	int maxking = 0;

	bool Jiang = false;
	int Jiangscore = 0;
	for (auto it : TempCard)
	{
		if (it == 0x4e)
		{
			minking++;
			continue;
		}
		if (it == 0x4f)
		{
			maxking++;
			continue;
		}
		if (((it & 0xf0) == 0) || ((it & 0xf0) == 0x20))
		{
			black++;
		}
		else if (((it & 0xf0) == 0x10) || ((it & 0xf0) == 0x30))
		{
			red++;
		}
	}

	if (Type == CARD_TYPE_BOMB)
	{
		m_boom[wChairId][0]++;
		if (CardCount == 4)
		{
			if (red == 4 || black == 4)
			{
				m_JiangBoom[wChairId].push_back(TempCard);
				Jiang = true;
				Jiangscore = 1;
			}
			if (!Jiang)
			{
				m_WuJiangBoom[wChairId].push_back(TempCard);
			}      
		}
		if (CardCount == 5)
		{
			if (red == 4 || black == 4)
			{
				m_JiangBoom[wChairId].push_back(TempCard);
				Jiang = true;
				Jiangscore = 2;
			}
			else 
			{
				if (!m_Quankai )
				{
					if (red == 2 || red == 3)
					{
						m_JiangBoom[wChairId].push_back(TempCard);
						Jiang = true;
						Jiangscore = 1;
					}
				}
				else
				{
					m_JiangBoom[wChairId].push_back(TempCard);
					Jiang = true;
					Jiangscore = 1;
				}
			}

			if (!Jiang)
			{
				m_WuJiangBoom[wChairId].push_back(TempCard);
			}
		}
		if (CardCount == 6)
		{
			if (!m_Quankai)
			{
				if (red==3)
				{
					m_JiangBoom[wChairId].push_back(TempCard);
					Jiang = true;
					Jiangscore = 3;
				}

				if (red == 4 || black==4)
				{
					m_JiangBoom[wChairId].push_back(TempCard);
					Jiang = true;
					Jiangscore = 4;
				}
			}
			else
			{
				if (red == 4 || black == 4)
				{
					m_JiangBoom[wChairId].push_back(TempCard);
					Jiang = true;
					Jiangscore = 3;
				}
				else
				{
					m_JiangBoom[wChairId].push_back(TempCard);
					Jiang = true;
					Jiangscore = 2;
				}
			}

			if (!Jiang)
			{
				m_WuJiangBoom[wChairId].push_back(TempCard);
			}
		}
		if (CardCount == 7)
		{
			m_JiangBoom[wChairId].push_back(TempCard);
			Jiang = true;
			if (!m_Quankai)
			{
				Jiangscore = 8;
			}
			else
			{
				Jiangscore = 4;
			}
		}
		if (CardCount == 8)
		{
			m_JiangBoom[wChairId].push_back(TempCard);
			Jiang = true;
			if (!m_Quankai)
			{
				Jiangscore = 10;
			}
			else
			{
				Jiangscore = 6;
			}
		}
	}
	if (Type == CARD_TYPE_510K)
	{
		m_boom[wChairId][1]++;
		m_is510kboom[wChairId] = true;
		if (CardCount>3)
		{
			m_JiangBoom[wChairId].push_back(TempCard);
			Jiang = true;
			if (CardCount == 9)
			{
				if (!m_Quankai)
				{
					Jiangscore = 4;
				}
				else
				{
					Jiangscore = 3;
				}
			}
			else if (CardCount == 12)
			{
				if (!m_Quankai)
				{
					Jiangscore = 10;
				}
				else
				{
					Jiangscore = 4;
				}
			}
			else if (CardCount == 15)
			{
				if (!m_Quankai)
				{
					Jiangscore = 15;
				}
				else
				{
					Jiangscore = 5;
				}
			}
			else if (CardCount == 18)
			{
				if (!m_Quankai)
				{
					Jiangscore = 20;
				}
				else
				{
					Jiangscore = 6;
				}
			}
			else if (CardCount == 21)
			{
				if (!m_Quankai)
				{
					Jiangscore = 25;
				}
				else
				{
					Jiangscore = 7;
				}
			}
			else if (CardCount == 24)
			{
				if (!m_Quankai)
				{
					Jiangscore = 30;
				}
				else
				{
					Jiangscore = 8;
				}
			}
		}
		else
		{
			m_WuJiangBoom[wChairId].push_back(TempCard);
		}
		
	}
	if (Type == CARD_TYPE_BOMBKING)
	{
		m_boom[wChairId][2]++;
		if (CardCount == 2)
		{
			if (minking == 2 || maxking == 2)
			{
				m_JiangBoom[wChairId].push_back(TempCard);
				Jiang = true;
				if (!m_Quankai)
				{
					Jiangscore = 2;
				}
				else
				{
					Jiangscore = 1;
				}
			}
			else
			{
				
				if (!m_Quankai)
				{
					m_JiangBoom[wChairId].push_back(TempCard);
					Jiang = true;
					Jiangscore = 1;
				}
				
			}
		}
		if (CardCount == 3)
		{
			m_JiangBoom[wChairId].push_back(TempCard);
			Jiang = true;
			if (!m_Quankai)
			{
				Jiangscore = 4;
			}
			else
			{
				Jiangscore = 3;
			}
		}
		if (CardCount == 4)
		{
			m_JiangBoom[wChairId].push_back(TempCard);
			Jiang = true;
			if (!m_Quankai)
			{
				Jiangscore = 8;
			}
			else
			{
				Jiangscore = 6;
			}
		}
	}

	if (Jiang)
	{
		int t_play =0;
		int  t_opponent =0;
		CMD_S_GTScore GT = { 0 };
		playerbomb[wChairId] += Jiangscore;
		if (m_twoplay)
		{
			m_Bomb[wChairId] += Jiangscore*m_gameConfig.wDiScore;
			m_Bomb[(wChairId + 2)%4] -= Jiangscore*m_gameConfig.wDiScore;

			m_GameTong[wChairId] += Jiangscore*m_gameConfig.wDiScore;
			m_GameTong[(wChairId + 2) % 4] -= Jiangscore*m_gameConfig.wDiScore;

			t_play=Jiangscore*m_gameConfig.wDiScore;
			t_opponent = -Jiangscore*m_gameConfig.wDiScore;
			for (size_t i = 0; i < m_userCount; i++)
			{
				if (i == 1){ continue; }
				GT.zhaNowScore[i] = m_Bomb[i];
				GT.nowScore[i] = m_GameTong[i];
				if (i == wChairId)
				{
					GT.updateScore[i] = t_play;
					GT.zhaUpdateScore[i] = t_play;
				}
				else
				{  
					GT.updateScore[i] = t_opponent;
					GT.zhaUpdateScore[i] = t_opponent;
				}
			}

			JiangBoomS TempJiangBoom;
			TempJiangBoom.play[(wChairId + 2) % 4] = 1;
			TempJiangBoom.score = Jiangscore*m_gameConfig.wDiScore;
			BaJiangBoom[wChairId].push_back(TempJiangBoom);
		}

		if (m_userCount==3 && !m_twoplay)
		{

#if 0
			if (m_IsJiaoDuPlay)
			{
				if (m_IsJiaoDu[wChairId] == WIK_JiaoDu)
				{
					m_Bomb[wChairId] += Jiangscore*m_gameConfig.wDiScore * 2;
					m_Bomb[(wChairId + 1) % 3] -= Jiangscore*m_gameConfig.wDiScore;
					m_Bomb[(wChairId + 2) % 3] -= Jiangscore*m_gameConfig.wDiScore;

					m_GameTong[wChairId] += Jiangscore*m_gameConfig.wDiScore * 2;
					m_GameTong[(wChairId + 1) % 3] -= Jiangscore*m_gameConfig.wDiScore;
					m_GameTong[(wChairId + 2) % 3] -= Jiangscore*m_gameConfig.wDiScore;

					t_play = Jiangscore*m_gameConfig.wDiScore * 2;
					t_opponent = -Jiangscore*m_gameConfig.wDiScore;
					for (size_t i = 0; i < m_userCount; i++)
					{
						GT.zhaNowScore[i] = m_Bomb[i];
						GT.nowScore[i] = m_GameTong[i];
						if (i == wChairId)
						{
							GT.updateScore[i] = t_play;
							GT.zhaUpdateScore[i] = t_play;
						}
						else
						{
							GT.updateScore[i] = t_opponent;
							GT.zhaUpdateScore[i] = t_opponent;
						}
					}

					JiangBoomS TempJiangBoom;
					TempJiangBoom.play[(wChairId + 1) % 3] = 1;
					TempJiangBoom.play[(wChairId + 2) % 3] = 1;
					TempJiangBoom.score = Jiangscore*m_gameConfig.wDiScore;
					BaJiangBoom[wChairId].push_back(TempJiangBoom);

				}
				else
				{
					m_Bomb[wChairId] += Jiangscore*m_gameConfig.wDiScore;
					m_GameTong[wChairId] += Jiangscore*m_gameConfig.wDiScore;

					for (size_t i = 0; i < m_userCount; i++)
					{
						if (i == wChairId){ continue; }
						if (m_IsJiaoDu[i] == WIK_JiaoDu)
						{
							m_Bomb[i] -= Jiangscore*m_gameConfig.wDiScore;
							m_GameTong[i] -= Jiangscore*m_gameConfig.wDiScore;
						}
					}

					t_play = Jiangscore*m_gameConfig.wDiScore;
					t_opponent = -Jiangscore*m_gameConfig.wDiScore;
					for (size_t i = 0; i < m_userCount; i++)
					{
						GT.zhaNowScore[i] = m_Bomb[i];
						GT.nowScore[i] = m_GameTong[i];
						if (i == wChairId)
						{
							GT.updateScore[i] = t_play;
							GT.zhaUpdateScore[i] = t_play;
						}
						else if (m_IsJiaoDu[i] == WIK_JiaoDu)
						{
							GT.updateScore[i] = t_opponent;
							GT.zhaUpdateScore[i] = t_opponent;
						}
					}


					JiangBoomS TempJiangBoom;
					for (size_t t = 0; t < m_userCount; t++)
					{
						if (m_IsJiaoDu[t] == WIK_JiaoDu)
						{
							TempJiangBoom.play[t] = 1;
						}
					}
					TempJiangBoom.score = Jiangscore*m_gameConfig.wDiScore;
					BaJiangBoom[wChairId].push_back(TempJiangBoom);
				}
			}
			else
			{
				m_Bomb[wChairId] += Jiangscore*m_gameConfig.wDiScore * 2;
				m_Bomb[(wChairId + 1) % 3] -= Jiangscore*m_gameConfig.wDiScore;
				m_Bomb[(wChairId + 2) % 3] -= Jiangscore*m_gameConfig.wDiScore;

				m_GameTong[wChairId] += Jiangscore*m_gameConfig.wDiScore * 2;
				m_GameTong[(wChairId + 1) % 3] -= Jiangscore*m_gameConfig.wDiScore;
				m_GameTong[(wChairId + 2) % 3] -= Jiangscore*m_gameConfig.wDiScore;

				t_play = Jiangscore*m_gameConfig.wDiScore * 2;
				t_opponent = -Jiangscore*m_gameConfig.wDiScore;
				for (size_t i = 0; i < m_userCount; i++)
				{
					GT.zhaNowScore[i] = m_Bomb[i];
					GT.nowScore[i] = m_GameTong[i];
					if (i == wChairId)
					{
						GT.updateScore[i] = t_play;
						GT.zhaUpdateScore[i] = t_play;
					}
					else
					{
						GT.updateScore[i] = t_opponent;
						GT.zhaUpdateScore[i] = t_opponent;
					}
				}

				JiangBoomS TempJiangBoom;
				TempJiangBoom.play[(wChairId + 1) % 3] = 1;
				TempJiangBoom.play[(wChairId + 2) % 3] = 1;
				TempJiangBoom.score = Jiangscore*m_gameConfig.wDiScore;
				BaJiangBoom[wChairId].push_back(TempJiangBoom);
			}
#endif
			m_Bomb[wChairId] += Jiangscore*m_gameConfig.wDiScore * 2;
			m_Bomb[(wChairId + 1) % 3] -= Jiangscore*m_gameConfig.wDiScore;
			m_Bomb[(wChairId + 2) % 3] -= Jiangscore*m_gameConfig.wDiScore;

			m_GameTong[wChairId] += Jiangscore*m_gameConfig.wDiScore * 2;
			m_GameTong[(wChairId + 1) % 3] -= Jiangscore*m_gameConfig.wDiScore;
			m_GameTong[(wChairId + 2) % 3] -= Jiangscore*m_gameConfig.wDiScore;

			t_play = Jiangscore*m_gameConfig.wDiScore * 2;
			t_opponent = -Jiangscore*m_gameConfig.wDiScore;
			for (size_t i = 0; i < m_userCount; i++)
			{
				GT.zhaNowScore[i] = m_Bomb[i];
				GT.nowScore[i] = m_GameTong[i];
				if (i == wChairId)
				{
					GT.updateScore[i] = t_play;
					GT.zhaUpdateScore[i] = t_play;
				}
				else
				{
					GT.updateScore[i] = t_opponent;
					GT.zhaUpdateScore[i] = t_opponent;
				}
			}

			JiangBoomS TempJiangBoom;
			TempJiangBoom.play[(wChairId + 1) % 3] = 1;
			TempJiangBoom.play[(wChairId + 2) % 3] = 1;
			TempJiangBoom.score = Jiangscore*m_gameConfig.wDiScore;
			BaJiangBoom[wChairId].push_back(TempJiangBoom);
		}

		if (m_userCount == 4)
		{

#if 0
			if (m_IsJiaoDuPlay)
			{
				if (m_IsJiaoDu[wChairId] == WIK_JiaoDu)
				{
					m_Bomb[wChairId] += Jiangscore*m_gameConfig.wDiScore * 3;
					m_Bomb[(wChairId + 1) % 4] -= Jiangscore*m_gameConfig.wDiScore;
					m_Bomb[(wChairId + 2) % 4] -= Jiangscore*m_gameConfig.wDiScore;
					m_Bomb[(wChairId + 3) % 4] -= Jiangscore*m_gameConfig.wDiScore;

					m_GameTong[wChairId] += Jiangscore*m_gameConfig.wDiScore * 3;
					m_GameTong[(wChairId + 1) % 4] -= Jiangscore*m_gameConfig.wDiScore;
					m_GameTong[(wChairId + 2) % 4] -= Jiangscore*m_gameConfig.wDiScore;
					m_GameTong[(wChairId + 3) % 4] -= Jiangscore*m_gameConfig.wDiScore;

					t_play = Jiangscore*m_gameConfig.wDiScore * 3;
					t_opponent = -Jiangscore*m_gameConfig.wDiScore;
					for (size_t i = 0; i < m_userCount; i++)
					{
						GT.zhaNowScore[i] = m_Bomb[i];
						GT.nowScore[i] = m_GameTong[i];
						if (i == wChairId)
						{
							GT.updateScore[i] = t_play;
							GT.zhaUpdateScore[i] = t_play;
						}
						else
						{
							GT.updateScore[i] = t_opponent;
							GT.zhaUpdateScore[i] = t_opponent;
						}
					}

					JiangBoomS TempJiangBoom;
					TempJiangBoom.play[(wChairId + 1) % 4] = 1;
					TempJiangBoom.play[(wChairId + 2) % 4] = 1;
					TempJiangBoom.play[(wChairId + 3) % 4] = 1;
					TempJiangBoom.score = Jiangscore*m_gameConfig.wDiScore;
					BaJiangBoom[wChairId].push_back(TempJiangBoom);
				}
				else
				{		//需求变更 三家全给
					m_Bomb[wChairId] += Jiangscore*m_gameConfig.wDiScore * 3;
					m_GameTong[wChairId] += Jiangscore*m_gameConfig.wDiScore * 3;

					for (size_t i = 0; i < m_userCount; i++)
					{
						if (i == wChairId){ continue; }
						m_Bomb[i] -= Jiangscore*m_gameConfig.wDiScore;
						m_GameTong[i] -= Jiangscore*m_gameConfig.wDiScore;
					}

					t_play = Jiangscore*m_gameConfig.wDiScore;
					t_opponent = -Jiangscore*m_gameConfig.wDiScore;
					for (size_t i = 0; i < m_userCount; i++)
					{
						GT.zhaNowScore[i] = m_Bomb[i];
						GT.nowScore[i] = m_GameTong[i];
						if (i == wChairId)
						{
							GT.updateScore[i] = t_play;
							GT.zhaUpdateScore[i] = t_play;
						}
						else
						{
							GT.updateScore[i] = t_opponent;
							GT.zhaUpdateScore[i] = t_opponent;
						}

					}

					JiangBoomS TempJiangBoom;
					for (size_t t = 0; t < m_userCount; t++)
					{
						if (t != wChairId)
						{
							TempJiangBoom.play[t] = 1;
						}
					}
					TempJiangBoom.score = Jiangscore*m_gameConfig.wDiScore;
					BaJiangBoom[wChairId].push_back(TempJiangBoom);
				}
			}
			else
			{
				m_Bomb[wChairId] += Jiangscore*m_gameConfig.wDiScore * 2;
				m_GameTong[wChairId] += Jiangscore*m_gameConfig.wDiScore * 2;

				for (size_t i = 0; i < m_userCount; i++)
				{
					if (i == wChairId || i == m_Fenzu[wChairId]){ continue; }
					m_Bomb[i] -= Jiangscore*m_gameConfig.wDiScore;
					m_GameTong[i] -= Jiangscore*m_gameConfig.wDiScore;
				}

				t_play = Jiangscore*m_gameConfig.wDiScore * 2;
				t_opponent = -Jiangscore*m_gameConfig.wDiScore;
				for (size_t i = 0; i < m_userCount; i++)
				{
					GT.zhaNowScore[i] = m_Bomb[i];
					GT.nowScore[i] = m_GameTong[i];
					if (i == wChairId)
					{
						GT.updateScore[i] = t_play;
						GT.zhaUpdateScore[i] = t_play;
					}
					else if (i != m_Fenzu[wChairId])
					{
						GT.updateScore[i] = t_opponent;
						GT.zhaUpdateScore[i] = t_opponent;
					}
				}

				JiangBoomS TempJiangBoom;
				for (size_t t = 0; t < m_userCount; t++)
				{
					if (t == wChairId || t == m_Fenzu[wChairId]){ continue; }
					TempJiangBoom.play[t] = 1;
				}
				TempJiangBoom.score = Jiangscore*m_gameConfig.wDiScore;
				BaJiangBoom[wChairId].push_back(TempJiangBoom);
			} 
#endif
			m_Bomb[wChairId] += Jiangscore*m_gameConfig.wDiScore * 3;
			m_Bomb[(wChairId + 1) % 4] -= Jiangscore*m_gameConfig.wDiScore;
			m_Bomb[(wChairId + 2) % 4] -= Jiangscore*m_gameConfig.wDiScore;
			m_Bomb[(wChairId + 3) % 4] -= Jiangscore*m_gameConfig.wDiScore;

			m_GameTong[wChairId] += Jiangscore*m_gameConfig.wDiScore * 3;
			m_GameTong[(wChairId + 1) % 4] -= Jiangscore*m_gameConfig.wDiScore;
			m_GameTong[(wChairId + 2) % 4] -= Jiangscore*m_gameConfig.wDiScore;
			m_GameTong[(wChairId + 3) % 4] -= Jiangscore*m_gameConfig.wDiScore;

			t_play = Jiangscore*m_gameConfig.wDiScore * 3;
			t_opponent = -Jiangscore*m_gameConfig.wDiScore;
			for (size_t i = 0; i < m_userCount; i++)
			{
				GT.zhaNowScore[i] = m_Bomb[i];
				GT.nowScore[i] = m_GameTong[i];
				if (i == wChairId)
				{
					GT.updateScore[i] = t_play;
					GT.zhaUpdateScore[i] = t_play;
				}
				else
				{
					GT.updateScore[i] = t_opponent;
					GT.zhaUpdateScore[i] = t_opponent;
				}
			}

			JiangBoomS TempJiangBoom;
			TempJiangBoom.play[(wChairId + 1) % 4] = 1;
			TempJiangBoom.play[(wChairId + 2) % 4] = 1;
			TempJiangBoom.play[(wChairId + 3) % 4] = 1;
			TempJiangBoom.score = Jiangscore*m_gameConfig.wDiScore;
			BaJiangBoom[wChairId].push_back(TempJiangBoom);
		}

		for (size_t i = 0; i < 4; i++)
		{
			m_pITableFrame->SendTableData(i, SUB_S_GANG_SCORE_DD, &GT, sizeof(GT));//发送数据 
		}
		m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_GANG_SCORE_DD, &GT, sizeof(GT));
		RepayRecord(INVALID_CHAIR, SUB_S_GANG_SCORE_DD, &GT, sizeof(GT));
	}
}

void CTableFrameSinkOther::YuanzhaEnd()
{
	for (size_t i = 0; i < m_userCount; i++)
	{
		if (m_twoplay && i == 1){ continue; }
		if ((m_boom[i][0] + m_boom[i][2]) == 3 && m_boom[i][1] > 0){ temp_yuan[i] = 1; playerbomb[i] += 2; }
		if ((m_boom[i][0] + m_boom[i][2]) > 3){ temp_yuan[i] = 2; playerbomb[i] += 4; }
	}

	for (size_t i = 0; i < m_userCount; i++)
	{
		if (m_twoplay && i == 1){ continue; }

		LONG Type = 0x0000;
		if (temp_yuan[i] == 1){ Type |= 0x0001; }
		if (temp_yuan[i] == 2){ Type |= 0x0010; }

		if (m_bajiang[i] == 1){ Type |= 0x0100; }

		/*switch (Type)
		{
		case 0x0001:
		{
			m_Bomb[i] += 4 * m_gameConfig.wDiScore * (m_userCount - 1);
			for (size_t j = 0; j < m_userCount; j++)
			{
				if (j == i){ continue; }
				m_Bomb[j] -= 4 * m_gameConfig.wDiScore;
			}

			m_GameTong[i] += 4 * m_gameConfig.wDiScore * (m_userCount - 1);
			for (size_t i = 0; i < m_userCount; i++)
			{
				m_GameTong[i] -= 4 * m_gameConfig.wDiScore;
			}
			break;
		}
		case 0x0010:
		{
			m_Bomb[i] += 2 * m_gameConfig.wDiScore * (m_userCount - 1);
			for (size_t j = 0; j < m_userCount; j++)
			{
				if (j == i){ continue; }
				m_Bomb[j] -= 2 * m_gameConfig.wDiScore;
			}

			m_GameTong[i] += 2 * m_gameConfig.wDiScore * (m_userCount - 1);
			for (size_t i = 0; i < m_userCount; i++)
			{
				m_GameTong[i] -= 2 * m_gameConfig.wDiScore;
			}
			break;
		}
		case 0x0101:
		{
			m_Bomb[i] += 4 * m_gameConfig.wDiScore * (m_userCount - 1) * 2;
			for (size_t j = 0; j < m_userCount; j++)
			{
				if (j == i){ continue; }
				m_Bomb[j] -= 4 * m_gameConfig.wDiScore * 2;
			}

			m_GameTong[i] += 4 * m_gameConfig.wDiScore * (m_userCount - 1) * 2;
			for (size_t i = 0; i < m_userCount; i++)
			{
				m_GameTong[i] -= 4 * m_gameConfig.wDiScore * 2;
			}
			break;
		}
		case 0x0110:
		{
			m_Bomb[i] += 2 * m_gameConfig.wDiScore * (m_userCount - 1) * 2;
			for (size_t j = 0; j < m_userCount; j++)
			{
				if (j == i){ continue; }
				m_Bomb[j] -= 2 * m_gameConfig.wDiScore * 2;
			}

			m_GameTong[i] += 2 * m_gameConfig.wDiScore * (m_userCount - 1) * 2;
			for (size_t i = 0; i < m_userCount; i++)
			{
				m_GameTong[i] -= 2 * m_gameConfig.wDiScore * 2;
			}
			break;
		}
		default:
			break;
		}*/

		if (m_twoplay)
		{
			switch (Type)
			{
			case 0x0001:
			{
				m_Bomb[i] += 2 * m_gameConfig.wDiScore;
				m_Bomb[(i + 2) % 4] -= 2 * m_gameConfig.wDiScore;
				m_GameTong[i] += 2 * m_gameConfig.wDiScore;
				m_GameTong[(i + 2) % 4] -= 2 * m_gameConfig.wDiScore;
				break;
			}
			case 0x0010:
			{
				m_Bomb[i] += 4 * m_gameConfig.wDiScore;
				m_Bomb[(i + 2) % 4] -= 4 * m_gameConfig.wDiScore;
				m_GameTong[i] += 4 * m_gameConfig.wDiScore;
				m_GameTong[(i + 2) % 4] -= 4 * m_gameConfig.wDiScore;
				break;
			}
			case 0x0101:
			{
				m_Bomb[i] += 2 * 2 * m_gameConfig.wDiScore;
				m_Bomb[(i + 2) % 4] -= 2 * 2 * m_gameConfig.wDiScore;
				m_GameTong[i] += 2 * 2 * m_gameConfig.wDiScore;
				m_GameTong[(i + 2) % 4] -= 2 * 2 * m_gameConfig.wDiScore;
				break;
			}
			case 0x0110:
			{
				m_Bomb[i] += 4 * 2 * m_gameConfig.wDiScore;
				m_Bomb[(i + 2) % 4] -= 4 * 2 * m_gameConfig.wDiScore;
				m_GameTong[i] += 4 * 2 * m_gameConfig.wDiScore;
				m_GameTong[(i + 2) % 4] -= 4 * 2 * m_gameConfig.wDiScore;
				break;
			}
			default:
				break;
			}
		}
		else
		{
			switch (Type)
			{
			case 0x0001:
			{
				m_Bomb[i] += 2 * m_gameConfig.wDiScore * (m_userCount - 1);
				for (size_t j = 0; j < m_userCount; j++)
				{
					if (j == i){ continue; }
					m_Bomb[j] -= 2 * m_gameConfig.wDiScore;
				}

				m_GameTong[i] += 2 * m_gameConfig.wDiScore * (m_userCount - 1);
				for (size_t j = 0; j < m_userCount; j++)
				{
					if (j == i){ continue; }
					m_GameTong[j] -= 2 * m_gameConfig.wDiScore;
				}
				break;
			}
			case 0x0010:
			{
				m_Bomb[i] += 4 * m_gameConfig.wDiScore * (m_userCount - 1);
				for (size_t j = 0; j < m_userCount; j++)
				{
					if (j == i){ continue; }
					m_Bomb[j] -= 4 * m_gameConfig.wDiScore;
				}

				m_GameTong[i] += 4 * m_gameConfig.wDiScore * (m_userCount - 1);
				for (size_t j = 0; j < m_userCount; j++)
				{
					if (j == i){ continue; }
					m_GameTong[j] -= 4 * m_gameConfig.wDiScore;
				}
				break;
			}
			case 0x0101:
			{
				m_Bomb[i] += 2 * m_gameConfig.wDiScore * (m_userCount - 1) * 2;
				for (size_t j = 0; j < m_userCount; j++)
				{
					if (j == i){ continue; }
					m_Bomb[j] -= 2 * m_gameConfig.wDiScore * 2;
				}

				m_GameTong[i] += 2 * m_gameConfig.wDiScore * (m_userCount - 1) * 2;
				for (size_t j = 0; j < m_userCount; j++)
				{
					if (j == i){ continue; }
					m_GameTong[j] -= 2 * m_gameConfig.wDiScore * 2;
				}
				break;
			}
			case 0x0110:
			{
				m_Bomb[i] += 4 * m_gameConfig.wDiScore * (m_userCount - 1) * 2;
				for (size_t j = 0; j < m_userCount; j++)
				{
					if (j == i){ continue; }
					m_Bomb[j] -= 4 * m_gameConfig.wDiScore * 2;
				}

				m_GameTong[i] += 4 * m_gameConfig.wDiScore * (m_userCount - 1) * 2;
				for (size_t j = 0; j < m_userCount; j++)
				{
					if (j == i){ continue; }
					m_GameTong[j] -= 4 * m_gameConfig.wDiScore * 2;
				}
				break;
			}
			default:
				break;
			}
		}
#if 0
			if (!m_twoplay && m_userCount == 3)
			{



				if (m_IsJiaoDuPlay)
				{
					BYTE Du = 255;
					for (size_t j = 0; j < m_userCount; j++)
					{
						if (m_IsJiaoDu[j] == WIK_JiaoDu)
						{
							Du = j;
						}
					}

					if (m_IsJiaoDu[i] == WIK_JiaoDu)
					{
						switch (Type)
						{
						case 0x0001:
						{
							m_Bomb[i] += 4 * m_gameConfig.wDiScore * (m_userCount - 1);
							for (size_t j = 0; j < m_userCount; j++)
							{
								if (j == i){ continue; }
								m_Bomb[j] -= 4 * m_gameConfig.wDiScore;
							}

							m_GameTong[i] += 4 * m_gameConfig.wDiScore * (m_userCount - 1);
							for (size_t i = 0; i < m_userCount; i++)
							{
								m_GameTong[i] -= 4 * m_gameConfig.wDiScore;
							}
							break;
						}
						case 0x0010:
						{
							m_Bomb[i] += 2 * m_gameConfig.wDiScore * (m_userCount - 1);
							for (size_t j = 0; j < m_userCount; j++)
							{
								if (j == i){ continue; }
								m_Bomb[j] -= 2 * m_gameConfig.wDiScore;
							}

							m_GameTong[i] += 2 * m_gameConfig.wDiScore * (m_userCount - 1);
							for (size_t i = 0; i < m_userCount; i++)
							{
								m_GameTong[i] -= 2 * m_gameConfig.wDiScore;
							}
							break;
						}
						case 0x0101:
						{
							m_Bomb[i] += 4 * m_gameConfig.wDiScore * (m_userCount - 1) * 2;
							for (size_t j = 0; j < m_userCount; j++)
							{
								if (j == i){ continue; }
								m_Bomb[j] -= 4 * m_gameConfig.wDiScore * 2;
							}

							m_GameTong[i] += 4 * m_gameConfig.wDiScore * (m_userCount - 1) * 2;
							for (size_t i = 0; i < m_userCount; i++)
							{
								m_GameTong[i] -= 4 * m_gameConfig.wDiScore * 2;
							}
							break;
						}
						case 0x0110:
						{
							m_Bomb[i] += 2 * m_gameConfig.wDiScore * (m_userCount - 1) * 2;
							for (size_t j = 0; j < m_userCount; j++)
							{
								if (j == i){ continue; }
								m_Bomb[j] -= 2 * m_gameConfig.wDiScore * 2;
							}

							m_GameTong[i] += 2 * m_gameConfig.wDiScore * (m_userCount - 1) * 2;
							for (size_t i = 0; i < m_userCount; i++)
							{
								m_GameTong[i] -= 2 * m_gameConfig.wDiScore * 2;
							}
							break;
						}
						default:
							break;
						}
					}
					else
					{
						switch (Type)
						{
						case 0x0001:
						{
							m_Bomb[i] += 4 * m_gameConfig.wDiScore;
							m_Bomb[Du] -= 4 * m_gameConfig.wDiScore;

							m_GameTong[i] += 4 * m_gameConfig.wDiScore;
							m_GameTong[Du] -= 4 * m_gameConfig.wDiScore;
							break;
						}
						case 0x0010:
						{
							m_Bomb[i] += 2 * m_gameConfig.wDiScore;
							m_Bomb[Du] -= 2 * m_gameConfig.wDiScore;

							m_GameTong[i] += 2 * m_gameConfig.wDiScore;
							m_GameTong[Du] -= 2 * m_gameConfig.wDiScore;
							break;
						}
						case 0x0101:
						{
							m_Bomb[i] += 4 * m_gameConfig.wDiScore * 2;
							m_Bomb[Du] -= 4 * m_gameConfig.wDiScore * 2;

							m_GameTong[i] += 4 * m_gameConfig.wDiScore * 2;
							m_GameTong[Du] -= 4 * m_gameConfig.wDiScore * 2;
							break;
						}
						case 0x0110:
						{
							m_Bomb[i] += 2 * m_gameConfig.wDiScore * 2;
							m_Bomb[Du] -= 2 * m_gameConfig.wDiScore * 2;

							m_GameTong[i] += 2 * m_gameConfig.wDiScore * 2;
							m_GameTong[Du] -= 2 * m_gameConfig.wDiScore * 2;
							break;
						}
						default:
							break;
						}
					}
				}
				else
				{
					switch (Type)
					{
					case 0x0001:
					{
						m_Bomb[i] += 4 * m_gameConfig.wDiScore * (m_userCount - 1);
						for (size_t j = 0; j < m_userCount; j++)
						{
							if (j == i){ continue; }
							m_Bomb[j] -= 4 * m_gameConfig.wDiScore;
						}

						m_GameTong[i] += 4 * m_gameConfig.wDiScore * (m_userCount - 1);
						for (size_t i = 0; i < m_userCount; i++)
						{
							m_GameTong[i] -= 4 * m_gameConfig.wDiScore;
						}
						break;
					}
					case 0x0010:
					{
						m_Bomb[i] += 2 * m_gameConfig.wDiScore * (m_userCount - 1);
						for (size_t j = 0; j < m_userCount; j++)
						{
							if (j == i){ continue; }
							m_Bomb[j] -= 2 * m_gameConfig.wDiScore;
						}

						m_GameTong[i] += 2 * m_gameConfig.wDiScore * (m_userCount - 1);
						for (size_t i = 0; i < m_userCount; i++)
						{
							m_GameTong[i] -= 2 * m_gameConfig.wDiScore;
						}
						break;
					}
					case 0x0101:
					{
						m_Bomb[i] += 4 * m_gameConfig.wDiScore * (m_userCount - 1) * 2;
						for (size_t j = 0; j < m_userCount; j++)
						{
							if (j == i){ continue; }
							m_Bomb[j] -= 4 * m_gameConfig.wDiScore * 2;
						}

						m_GameTong[i] += 4 * m_gameConfig.wDiScore * (m_userCount - 1) * 2;
						for (size_t i = 0; i < m_userCount; i++)
						{
							m_GameTong[i] -= 4 * m_gameConfig.wDiScore * 2;
						}
						break;
					}
					case 0x0110:
					{
						m_Bomb[i] += 2 * m_gameConfig.wDiScore * (m_userCount - 1) * 2;
						for (size_t j = 0; j < m_userCount; j++)
						{
							if (j == i){ continue; }
							m_Bomb[j] -= 2 * m_gameConfig.wDiScore * 2;
						}

						m_GameTong[i] += 2 * m_gameConfig.wDiScore * (m_userCount - 1) * 2;
						for (size_t i = 0; i < m_userCount; i++)
						{
							m_GameTong[i] -= 2 * m_gameConfig.wDiScore * 2;
						}
						break;
					}
					default:
						break;
					}
				}
			}

			if (m_userCount == 4)
			{
				if (m_IsJiaoDuPlay)//打独
				{
					BYTE Du = 255;
					for (size_t j = 0; j < m_userCount; j++)
					{
						if (m_IsJiaoDu[j] == WIK_JiaoDu)
						{
							Du = j;
						}
					}

					if (m_IsJiaoDu[i] == WIK_JiaoDu)
					{
						switch (Type)
						{
						case 0x0001:
						{
							m_Bomb[i] += 4 * m_gameConfig.wDiScore * (m_userCount - 1);
							for (size_t j = 0; j < m_userCount; j++)
							{
								if (j == i){ continue; }
								m_Bomb[j] -= 4 * m_gameConfig.wDiScore;
							}

							m_GameTong[i] += 4 * m_gameConfig.wDiScore * (m_userCount - 1);
							for (size_t i = 0; i < m_userCount; i++)
							{
								m_GameTong[i] -= 4 * m_gameConfig.wDiScore;
							}
							break;
						}
						case 0x0010:
						{
							m_Bomb[i] += 2 * m_gameConfig.wDiScore * (m_userCount - 1);
							for (size_t j = 0; j < m_userCount; j++)
							{
								if (j == i){ continue; }
								m_Bomb[j] -= 2 * m_gameConfig.wDiScore;
							}

							m_GameTong[i] += 2 * m_gameConfig.wDiScore * (m_userCount - 1);
							for (size_t i = 0; i < m_userCount; i++)
							{
								m_GameTong[i] -= 2 * m_gameConfig.wDiScore;
							}
							break;
						}
						case 0x0101:
						{
							m_Bomb[i] += 4 * m_gameConfig.wDiScore * (m_userCount - 1) * 2;
							for (size_t j = 0; j < m_userCount; j++)
							{
								if (j == i){ continue; }
								m_Bomb[j] -= 4 * m_gameConfig.wDiScore * 2;
							}

							m_GameTong[i] += 4 * m_gameConfig.wDiScore * (m_userCount - 1) * 2;
							for (size_t i = 0; i < m_userCount; i++)
							{
								m_GameTong[i] -= 4 * m_gameConfig.wDiScore * 2;
							}
							break;
						}
						case 0x0110:
						{
							m_Bomb[i] += 2 * m_gameConfig.wDiScore * (m_userCount - 1) * 2;
							for (size_t j = 0; j < m_userCount; j++)
							{
								if (j == i){ continue; }
								m_Bomb[j] -= 2 * m_gameConfig.wDiScore * 2;
							}

							m_GameTong[i] += 2 * m_gameConfig.wDiScore * (m_userCount - 1) * 2;
							for (size_t i = 0; i < m_userCount; i++)
							{
								m_GameTong[i] -= 2 * m_gameConfig.wDiScore * 2;
							}
							break;
						}
						default:
							break;
						}
					}
					else
					{
						switch (Type)
						{
						case 0x0001:
						{
							m_Bomb[i] += 4 * m_gameConfig.wDiScore;
							m_Bomb[Du] -= 4 * m_gameConfig.wDiScore;

							m_GameTong[i] += 4 * m_gameConfig.wDiScore;
							m_GameTong[Du] -= 4 * m_gameConfig.wDiScore;
							break;
						}
						case 0x0010:
						{
							m_Bomb[i] += 2 * m_gameConfig.wDiScore;
							m_Bomb[Du] -= 2 * m_gameConfig.wDiScore;

							m_GameTong[i] += 2 * m_gameConfig.wDiScore;
							m_GameTong[Du] -= 2 * m_gameConfig.wDiScore;
							break;
						}
						case 0x0101:
						{
							m_Bomb[i] += 4 * m_gameConfig.wDiScore * 2;
							m_Bomb[Du] -= 4 * m_gameConfig.wDiScore * 2;

							m_GameTong[i] += 4 * m_gameConfig.wDiScore * 2;
							m_GameTong[Du] -= 4 * m_gameConfig.wDiScore * 2;
							break;
						}
						case 0x0110:
						{
							m_Bomb[i] += 2 * m_gameConfig.wDiScore * 2;
							m_Bomb[Du] -= 2 * m_gameConfig.wDiScore * 2;

							m_GameTong[i] += 2 * m_gameConfig.wDiScore * 2;
							m_GameTong[Du] -= 2 * m_gameConfig.wDiScore * 2;
							break;
						}
						default:
							break;
						}
					}
				}
				else //不打独
				{
					switch (Type)
					{
					case 0x0001:
					{
						m_Bomb[i] += 4 * m_gameConfig.wDiScore*2;
						m_GameTong[i] += 4 * m_gameConfig.wDiScore * 2;
						for (size_t j = 0; j < m_userCount; j++)
						{
							if (j == i || j == m_Fenzu[i]){ continue; }
							m_Bomb[i] -= 4 * m_gameConfig.wDiScore;
							m_GameTong[i] -= 4 * m_gameConfig.wDiScore ;
						}
						break;
					}
					case 0x0010:
					{
						m_Bomb[i] += 2 * m_gameConfig.wDiScore * 2;
						m_GameTong[i] += 2 * m_gameConfig.wDiScore * 2;
						for (size_t j = 0; j < m_userCount; j++)
						{
							if (j == i || j == m_Fenzu[i]){ continue; }
							m_Bomb[i] -= 2 * m_gameConfig.wDiScore ;
							m_GameTong[i] -= 2 * m_gameConfig.wDiScore ;
						}
						break;
					}
					case 0x0101:
					{
						m_Bomb[i] += 4 * m_gameConfig.wDiScore * 2 * 2;
						m_GameTong[i] += 4 * m_gameConfig.wDiScore * 2 * 2;
						for (size_t j = 0; j < m_userCount; j++)
						{
							if (j == i || j == m_Fenzu[i]){ continue; }
							m_Bomb[i] -= 4 * m_gameConfig.wDiScore * 2;
							m_GameTong[i] -= 4 * m_gameConfig.wDiScore * 2;
						}
						break;
					}
					case 0x0110:
					{
						m_Bomb[i] += 2 * m_gameConfig.wDiScore * 2 * 2;
						m_GameTong[i] += 2 * m_gameConfig.wDiScore * 2 * 2;
						for (size_t j = 0; j < m_userCount; j++)
						{
							if (j == i || j == m_Fenzu[i]){ continue; }
							m_Bomb[i] -= 2 * m_gameConfig.wDiScore * 2;
							m_GameTong[i] -= 2 * m_gameConfig.wDiScore * 2;
						}
						break;
					}
					default:
						break;
					}
				}
			}
#endif
	}
}

void CTableFrameSinkOther::Score510K(WORD wChairId)
{
	m_TanPai[wChairId] += m_Card510k.find(0x05)->second * 5;
	m_TanPai[wChairId] += m_Card510k.find(0x0A)->second * 10;
	m_TanPai[wChairId] += m_Card510k.find(0x0d)->second * 10;

	for (auto& pair : m_Card510k) 
	{
		pair.second = 0;
	}
}

bool CTableFrameSinkOther::Nofirst()
{
	if (m_CardDataNum[0] == 41 && m_CardDataNum[1] == 41 && m_CardDataNum[2] == 41 && m_CardDataNum[3] == 41){ return false; }
	return true;
}

void CTableFrameSinkOther::AddCard(BYTE cbCardData[], BYTE CardCount)
{
	for (size_t i = 0; i < CardCount; i++)
	{
		if (((cbCardData[i] & 0x0f) == 0x05) || ((cbCardData[i] & 0x0f) == 0x0A) || ((cbCardData[i] & 0x0f) == 0x0d))
		{
			m_Card510k[cbCardData[i] & 0x0f]++;
		}
	}
}

std::vector<BYTE> CTableFrameSinkOther::FindCard(WORD wChairID, std::vector<BYTE>& Value)
{
	int size = sizeof(m_cbCardData[wChairID]) / sizeof(m_cbCardData[wChairID][0]);
	std::vector<BYTE> tempCard(m_cbCardData[wChairID], m_cbCardData[wChairID] + size);
	size = Value.size();
	std::vector<BYTE> red{};
	for (size_t i = 0; i < size; i++)
	{
		for (auto& it : tempCard)
		{
			if ((it & 0x0f) == Value[i] && it!=0x51)
			{
				red.push_back(it);
				it = 0;
				break;
			}
		}
	}
	
	return red;
}

std::vector<BYTE> CTableFrameSinkOther::FindCard_All(WORD wChairID, std::vector<BYTE>& Value)
{
	int size = sizeof(m_cbCardData[wChairID]) / sizeof(m_cbCardData[wChairID][0]);
	std::vector<BYTE> tempCard(m_cbCardData[wChairID], m_cbCardData[wChairID] + size);
	size = Value.size();
	std::vector<BYTE> red{};
	for (size_t i = 0; i < size; i++)
	{
		for (auto& it : tempCard)
		{
			if ((it & 0x0f) == Value[i] && it != 0x51)
			{
				red.push_back(it);
			}
		}
	}

	return red;
}

bool CTableFrameSinkOther::JudgeOperateType(WORD wChairID)
{
	/*CString cstr = L"提示操作开始";
	CTraceService::TraceString(cstr, TraceLevel_Warning);*/
	//清空上次的提示信息
	m_cbHintNum = 0;
	m_cbCurrentHintNum = 0;
	ZeroMemory(m_cbHintCard, sizeof(m_cbHintCard));
	//ZeroMemory(m_cbHintCardType, sizeof(m_cbHintCardType));

	m_cbHintNum_Show = 0;
	m_cbCurrentHintNum_Show = 0;
	ZeroMemory(m_cbHintCard_Show, sizeof(m_cbHintCard_Show));

	switch (m_struOutCard.cbOutCardType)
	{
	case CARD_TYPE_SINGLE:
	{
		//HintSignle(wChairID, 1);
		HintSignle_PLM(wChairID, 1);
		break;
	}
	case CARD_TYPE_PAIR:
	{
		//HintSignle(wChairID, 2);
		HintSignle_PLM(wChairID, 2);
		break;
	}
	case CARD_TYPE_THREE:
	{
		//HintSignle(wChairID, 3);
		HintSignle_There_PLM(wChairID,3);
		break;
	}
	case CARD_TYPE_SINGLE_STRAIGHT:
	{
		//HintSignleStraight(wChairID,1);
		HintSignleStraight_PLM(wChairID, 1);
		break;
	}
	case CARD_TYPE_PAIR_STRAIGHT:
	{
		//HintSignleStraight(wChairID, 2);
		HintSignleStraight_PLM(wChairID, 2);
		break;
	}
	case CARD_TYPE_AIRPLANE:
	{
		//HintSignleStraight(wChairID, 3);
		HintSignleStraight_There_PLM(wChairID, 3);
		break;
	}
	case CARD_TYPE_BOMB:
	case CARD_TYPE_510K:
	case CARD_TYPE_BOMBKING:
	{ 
		HintBomb_DD(wChairID);
		HintBomb_510K(wChairID);
		HintBomb_King(wChairID);
		break;
	}
	default:
		break;
	}

	if (m_struOutCard.cbOutCardType != CARD_TYPE_BOMB &&m_struOutCard.cbOutCardType != CARD_TYPE_510K && m_struOutCard.cbOutCardType != CARD_TYPE_BOMBKING)
	{
		HintBomb_DD(wChairID);
		HintBomb_510K(wChairID);
		HintBomb_King(wChairID);
	}

	if (m_cbHintNum>0)
	{
		return true;

	}
	return false;
}

bool CTableFrameSinkOther::JudgeOperate(WORD wChairID)
{
	switch (m_struOutCard.cbOutCardType)
	{
	case CARD_TYPE_SINGLE:
	{
		if (CardIsBoom(wChairID) || CradIsValue(wChairID,1))
		{
			return true;
		}
		break;
	}
	case CARD_TYPE_PAIR:
	{
		if (CardIsBoom(wChairID) || CradIsValue(wChairID, 2))
		{
			return true;
		}
		break;
	}
	case CARD_TYPE_THREE:
	{
		if (CardIsBoom(wChairID) || CradIsValue(wChairID,3))
		{
			return true;
		}
		break;
	}
	case CARD_TYPE_SINGLE_STRAIGHT:
	{
		if (CardIsBoom(wChairID) || CradIsValueList(wChairID, 1))
		{
			return true;
		}
		break;
	}
	case CARD_TYPE_PAIR_STRAIGHT:
	{
		if (CardIsBoom(wChairID) || CradIsValueList(wChairID,2))
		{
			return true;
		}
		break;
	}
	case CARD_TYPE_AIRPLANE:
	{
		if (CardIsBoom(wChairID) || CradIsValueList(wChairID, 1))
		{
			return true;
		}
		break;
	}
	case CARD_TYPE_BOMB:
	{
		if (CardIsBombValue(CARD_TYPE_BOMB, wChairID))
		{
			return true;
		}
		break;
	}
	case CARD_TYPE_BOMBKING:
	{
		if (CardIsBombValue(CARD_TYPE_BOMBKING, wChairID))
		{
			return true;
		}
		
		break;
	}
	case CARD_TYPE_510K:
	{
		if (CardIsBombValue(CARD_TYPE_510K, wChairID))
		{
			return true;
		}
		break;
	}
	}
	return false;
}

bool CTableFrameSinkOther::CardIsBombValue(PokerType Type, WORD wChairID)
{
	if (Type == CARD_TYPE_BOMB)
	{
		//和炸弹比
		for (size_t i = 1; i < 14; i++)
		{
			if (m_cbCardIndex[wChairID][i]>m_struOutCard.cbOutCardCount ||
				(m_cbCardIndex[wChairID][i] == m_struOutCard.cbOutCardCount && CardPoint(i)>CardPoint(m_struOutCard.cbOutCardData[0]&0x0f)))
			{
				return true;
			}
		}

		//和510k炸弹比
		if (m_cbCardIndex[wChairID][5]>0 && m_cbCardIndex[wChairID][10]>0 && m_cbCardIndex[wChairID][13]>0)
		{
			int num = min(min(m_cbCardIndex[wChairID][5], m_cbCardIndex[wChairID][10]), m_cbCardIndex[wChairID][13]);
			
			if (m_struOutCard.cbOutCardCount<7)
			{
				if (num>2)
				{
					return true;
				}
			}
			else
			{
				if (num>3)
				{
					return true;
				}
			}
		}

		//和王炸比
		if (m_struOutCard.cbOutCardCount == 4)
		{
			if (!m_Quankai && (m_cbCardIndex[wChairID][14] + m_cbCardIndex[wChairID][15]>1))
			{
				return true;
			}
			if (m_cbCardIndex[wChairID][14] + m_cbCardIndex[wChairID][15]>2)
			{
				return true;
			}
		}

		if (m_struOutCard.cbOutCardCount > 4 && m_struOutCard.cbOutCardCount < 7)
		{
			if (m_cbCardIndex[wChairID][14] + m_cbCardIndex[wChairID][15]>2)
			{
				return true;
			}
		}

		if (m_struOutCard.cbOutCardCount >6)
		{
			if (m_cbCardIndex[wChairID][14] + m_cbCardIndex[wChairID][15]>3)
			{
				return true;
			}
		}
	}


	if (Type == CARD_TYPE_510K)
	{
		//和炸弹比
		if (m_struOutCard.cbOutCardCount==3)
		{
			for (size_t i = 1; i < 14; i++)
			{
				if (m_cbCardIndex[wChairID][i]>3)
					return true;
			}
		}

		if (m_struOutCard.cbOutCardCount == 9)
		{
			for (size_t i = 1; i < 14; i++)
			{
				if (m_cbCardIndex[wChairID][i]>6)
					return true;
			}
		}

		//和510k炸弹比
		if (m_cbCardIndex[wChairID][5] > 0 && m_cbCardIndex[wChairID][10] > 0 && m_cbCardIndex[wChairID][13] > 0)
		{
			int num = min(min(m_cbCardIndex[wChairID][5], m_cbCardIndex[wChairID][10]), m_cbCardIndex[wChairID][13]);

			if (num>m_struOutCard.cbOutCardCount/3)
			{
				return true;
			}

			if (m_struOutCard.cbOutCardCount == 3 && num==1)
			{
				BYTE n0 = m_struOutCard.cbOutCardData[0] & 0xf0;
				BYTE n1= m_struOutCard.cbOutCardData[1] & 0xf0;
				BYTE n2= m_struOutCard.cbOutCardData[2] & 0xf0;

				if (n0==n1&& n1==n2)
				{

				}
				else
				{
					if (TempMap[wChairID][5].FK != 0 && TempMap[wChairID][10].FK != 0 && TempMap[wChairID][13].FK != 0)
						return true;
					if (TempMap[wChairID][5].HT != 0 && TempMap[wChairID][10].HT != 0 && TempMap[wChairID][13].HT != 0)
						return true;
					if (TempMap[wChairID][5].MH != 0 && TempMap[wChairID][10].MH != 0 && TempMap[wChairID][13].MH != 0)
						return true;
					if (TempMap[wChairID][5].TX != 0 && TempMap[wChairID][10].TX != 0 && TempMap[wChairID][13].TX != 0)
						return true;
				}
			}

		}

		//和王炸比
		if (m_struOutCard.cbOutCardCount == 3)
		{
			if (!m_Quankai && (m_cbCardIndex[wChairID][14] + m_cbCardIndex[wChairID][15]>1))
			{
				return true;
			}
			if (m_cbCardIndex[wChairID][14] + m_cbCardIndex[wChairID][15]>2)
			{
				return true;
			}
		}

		if (m_struOutCard.cbOutCardCount == 9)
		{
			if (m_cbCardIndex[wChairID][14] + m_cbCardIndex[wChairID][15]>2)
			{
				return true;
			}
		}

		if (m_struOutCard.cbOutCardCount == 12)
		{
			if (m_cbCardIndex[wChairID][14] + m_cbCardIndex[wChairID][15]>3)
			{
				return true;
			}
		}
	}

	if (Type == CARD_TYPE_BOMBKING)
	{
		//和炸弹比
		if (m_struOutCard.cbOutCardCount == 2)
		{
			for (size_t i = 1; i < 14; i++)
			{
				if (m_cbCardIndex[wChairID][i]>4)
					return true;
			}
		}

		if (m_struOutCard.cbOutCardCount == 3)
		{
			for (size_t i = 1; i < 14; i++)
			{
				if (m_cbCardIndex[wChairID][i]>6)
					return true;
			}
		}

		//和510k炸弹比
		if (m_cbCardIndex[wChairID][5] > 0 && m_cbCardIndex[wChairID][10] > 0 && m_cbCardIndex[wChairID][13] > 0)
		{
			int num = min(min(m_cbCardIndex[wChairID][5], m_cbCardIndex[wChairID][10]), m_cbCardIndex[wChairID][13]);
			
			if (m_struOutCard.cbOutCardCount == 2)
			{
				if (num>2)
				{
					return true;
				}
			}

			if (m_struOutCard.cbOutCardCount == 3)
			{
				if (num>3)
				{
					return true;
				}
			}

			if (m_struOutCard.cbOutCardCount == 4)
			{
				if (num>5)
				{
					return true;
				}
			}
		}

		//和王炸比

		if (m_struOutCard.cbOutCardCount==2)
		{
			if (m_cbCardIndex[wChairID][14] + m_cbCardIndex[wChairID][15]>2)
			{
				return true;
			}

			if (m_struOutCard.cbOutCardData[0] == m_struOutCard.cbOutCardData[1] && m_struOutCard.cbOutCardData[0]==0x4e)
			{
				if (m_cbCardIndex[wChairID][14]>0 && m_cbCardIndex[wChairID][15]>0 || m_cbCardIndex[wChairID][15]>1)
				{
					return true;
				}
			}

			if (m_struOutCard.cbOutCardData[0] == m_struOutCard.cbOutCardData[1] && m_struOutCard.cbOutCardData[0] == 0x4f)
			{
				if (m_cbCardIndex[wChairID][14] + m_cbCardIndex[wChairID][15]>2)
				{
					return true;
				}
			}

			if (m_struOutCard.cbOutCardData[0] != m_struOutCard.cbOutCardData[1])
			{
				if (m_cbCardIndex[wChairID][15]>1 || m_cbCardIndex[wChairID][14]+ m_cbCardIndex[wChairID][15]>2)
				{
					return true;
				}
			}

		}

		if (m_struOutCard.cbOutCardCount == 3)
		{
			if (m_cbCardIndex[wChairID][14] + m_cbCardIndex[wChairID][15]>3)
			{
				return true;
			}
		}

	}
	return false;
}

bool CTableFrameSinkOther::CardIsBoom(WORD wChairID)
{
	for (size_t i = 1; i < 14; i++)
	{
		if (m_cbCardIndex[wChairID][i]>3)
			return true;
	}
	if (m_cbCardIndex[wChairID][5]>0 && m_cbCardIndex[wChairID][10]>0 && m_cbCardIndex[wChairID][13]>0)
	{
		return true;
	}

	
	if (!m_Quankai)//全开王炸
	{
		if ((m_cbCardIndex[wChairID][14]>0 && m_cbCardIndex[wChairID][15]>0) ||
			(m_cbCardIndex[wChairID][14] > 1) ||
			(m_cbCardIndex[wChairID][15] > 1))
		{
			return true;
		}
	}
	else     //半开王炸
	{
		if (m_cbCardIndex[wChairID][14] + m_cbCardIndex[wChairID][15] > 2)
		{
			return true;
		}
	}

	return false;
}

bool CTableFrameSinkOther::CradIsValue(WORD wChairID, BYTE num)
{
	if (m_struOutCard.cbOutCardValue<14)
	{
		if (m_cbCardIndex[wChairID][1] >(num - 1) || m_cbCardIndex[wChairID][2] > (num - 1) || m_cbCardIndex[wChairID][0x0e] > (num - 1) || m_cbCardIndex[wChairID][0x0f] > (num - 1))
			return true;

		for (size_t i = m_struOutCard.cbOutCardValue; i < 14; i++)
		{
			if (m_cbCardIndex[wChairID][i + 1] >(num - 1))
				return true;
		}
	}

	if (m_struOutCard.cbOutCardValue == 14)
	{
		if (m_cbCardIndex[wChairID][2] > (num - 1) || m_cbCardIndex[wChairID][0x0e] > (num - 1) || m_cbCardIndex[wChairID][0x0f] >(num - 1))
			return true;
	}

	if (m_struOutCard.cbOutCardValue == 15)
	{
		if (m_cbCardIndex[wChairID][0x0e] >(num - 1) || m_cbCardIndex[wChairID][0x0f] >(num - 1))
			return true;
	}

	if (m_struOutCard.cbOutCardValue == (0x0e + 13))//小王
	{
		if (m_cbCardIndex[wChairID][0x0f] >(num - 1))
			return true;
	}
	return false;
}

bool CTableFrameSinkOther::CradIsValueList(WORD wChairID, BYTE num)
{
	bool bIsOk = false;
	for (BYTE i = 3; i < 14; i++)
	{
		if (i == 2)break;
		if (CardPoint(i)>(m_struOutCard.cbOutCardValue) && m_cbCardIndex[wChairID][i] >= num)
		{
			bIsOk = true;
			for (BYTE j = 1; j < num; j++)
			{
				BYTE n = i;
				if (i == 1){ n += 13; }
				if ((m_cbCardIndex[wChairID][n - j] < num) || (n - j == 2) || (n - j<0))
				{
					bIsOk = false;
					break;
				}
			}
		}

		if (bIsOk)
		{
			return true;
		}
		if (i == 13){ i = 0; }
		if (i == 2){ break; }
	}
	return false;
}

void CTableFrameSinkOther::HintSignle(WORD wChairID, BYTE tmp)
{
	for (size_t i = 3; i < 14; i++)
	{
		if (CardPoint(i) >(m_struOutCard.cbOutCardValue ) && m_cbCardIndex[wChairID][i] >= tmp)
		{

			//不拆炸弹
			if (m_cbCardIndex[wChairID][i] > 3){continue;}

			//提示真值
			std::vector<BYTE> temp(tmp,i);
			temp=FindCard(wChairID, temp);

			int k = 0;
			for (auto it : temp)
			{
				m_cbHintCard[m_cbHintNum][k] =it;
				k++;
			}
			++m_cbHintNum;
		}
	}

	for (size_t i = 1; i < 3; i++)
	{
		if (CardPoint(i) >(m_struOutCard.cbOutCardValue) && m_cbCardIndex[wChairID][i] >= tmp)
		{

			//不拆炸弹
			if (m_cbCardIndex[wChairID][i] > 3){ continue; }

			//提示真值
			std::vector<BYTE> temp(tmp, i);
			temp = FindCard(wChairID, temp);

			int k = 0;
			for (auto it : temp)
			{
				m_cbHintCard[m_cbHintNum][k] = it;
				k++;
			}
			++m_cbHintNum;
		}
	}
}

void CTableFrameSinkOther::HintSignleStraight(WORD wChairID, BYTE tmp)
{
	int size = sizeof(m_struOutCard.cbOutCardData) / sizeof(m_struOutCard.cbOutCardData[0]);
	std::vector<BYTE> t_vec(m_struOutCard.cbOutCardData, m_struOutCard.cbOutCardData + size);

	for (auto &it : t_vec)
	{
		it &= 0x0f;
	}

	int counts[256] = { 0 };
	for (BYTE value : t_vec)
	{
		counts[value]++;
	}

	size_t write_idx = 0;
	for (BYTE value : t_vec)
	{
		if (counts[value] > 2)
		{
			t_vec[write_idx++] = value;
		}
	}

	t_vec.resize(write_idx);	//飞机中三张牌的数目


	//提示真值的算法
	bool bIsOk = false;
	std::vector<BYTE> temp{};
	for (BYTE i = 3; i < 14; i++)
	{
		if (i == 2)break;
		if (CardPoint(i)>(CardPoint(m_struOutCard.cbOutCardValue )) && m_cbCardIndex[wChairID][i] >= tmp)
		{
			bIsOk = true;
			temp.insert(temp.end(), tmp, i);
			for (BYTE j = 1; j < t_vec.size() / tmp; j++)
			{
				BYTE n = i;
				if (i == 1){ n += 13; }

				if ((m_cbCardIndex[wChairID][n - j] < tmp) || (n - j == 2) || (n - j<0))
				{
					bIsOk = false;
					temp.clear();
					break;
				}
				temp.insert(temp.end(), tmp, (n - j));
			}
		}

		if (bIsOk)
		{
			temp = FindCard(wChairID, temp);
			int k = 0;
			for (auto it : temp)
			{
				m_cbHintCard[m_cbHintNum][k] = it;
				k++;
			}
			++m_cbHintNum;
			temp.clear();
		}
		if (i == 13){ i = 0; }
		if (i == 2){ break; }
	}
}

void CTableFrameSinkOther::HintBomb(WORD wChairID, BYTE tmp)
{
	//合集 全部提示
	if (m_struOutCard.cbOutCardType == CARD_TYPE_BOMB)
	{
		for (size_t i = 3; i < 14; i++)//3-k	
		{
			if ((m_cbCardIndex[wChairID][i] == tmp&& CardPoint(i) >CardPoint((m_struOutCard.cbOutCardValue ))) ||
				m_cbCardIndex[wChairID][i] > tmp 
				)
			{
				std::vector<BYTE> temp(tmp, i);
				temp = FindCard(wChairID, temp);
				int k = 0;
				for (auto it : temp)
				{
					m_cbHintCard[m_cbHintNum][k] = it;
					k++;
				}
				++m_cbHintNum;
			}
		}
		for (size_t i = 1; i < 3; i++)//A,2
		{
			if ((m_cbCardIndex[wChairID][i] == tmp&& CardPoint(i) >CardPoint((m_struOutCard.cbOutCardValue))) ||
				m_cbCardIndex[wChairID][i] > tmp
				)
			{
				std::vector<BYTE> temp(tmp, i);
				temp = FindCard(wChairID, temp);
				int k = 0;
				for (auto it : temp)
				{
					m_cbHintCard[m_cbHintNum][k] = it;
					k++;
				}
				++m_cbHintNum;
			}
		}
	}
	else if (m_struOutCard.cbOutCardType == CARD_TYPE_510K)
	{
		for (size_t i = 3; i < 14; i++)//3-k	
		{
			if ((m_cbCardIndex[wChairID][i] >3&& CardPoint(i) >CardPoint((m_struOutCard.cbOutCardValue))))
			{
				std::vector<BYTE> temp(tmp, i);
				temp = FindCard(wChairID, temp);
				int k = 0;
				for (auto it : temp)
				{
					m_cbHintCard[m_cbHintNum][k] = it;
					k++;
				}
				++m_cbHintNum;
			}
		}
	}
}

void CTableFrameSinkOther::HintBomb510K(WORD wChairID, BYTE tmp){}
void CTableFrameSinkOther::HintBombKing(WORD wChairID, BYTE tmp){}


bool CTableFrameSinkOther::FreePromptAlgorithm(WORD wChairID)
{
	ZeroMemory(&m_struOutCard, sizeof(m_struOutCard));

	//清空上次的提示信息
	m_cbHintNum = 0;
	m_cbCurrentHintNum = 0;
	ZeroMemory(m_cbHintCard, sizeof(m_cbHintCard));

	for (size_t i = 12; i >= 2; i--)
	{
		HintSignleStraightFree_1(wChairID, 3, i);
	}
	for (size_t i = 12; i >= 2; i--)
	{
		HintSignleStraightFree_1(wChairID, 2, i);
	}
	
	for (size_t i = 12; i >= 5; i--)
	{
		HintSignleStraightFree_1(wChairID, 1, i);
	}
	
	HintSignleFree(wChairID, 3);
	HintSignleFree(wChairID, 2);
	HintSignleFree(wChairID, 1);
	for (size_t i = 4; i < 21; i++)
	{
		HintBomb(wChairID, i);
	}
	return true;
}

void CTableFrameSinkOther::HintSignleFree(WORD wChairID, BYTE tmp)
{
	for (size_t i = 3; i < 14; i++)
	{																			//这里换成==  不拆炸弹
		if (CardPoint(i) >(m_struOutCard.cbOutCardValue) && m_cbCardIndex[wChairID][i] == tmp)
		{
			//提示真值
			std::vector<BYTE> temp(tmp, i);
			temp = FindCard(wChairID, temp);

			int k = 0;
			for (auto it : temp)
			{
				m_cbHintCard[m_cbHintNum][k] = it;
				k++;
			}
			++m_cbHintNum;
		}
	}

	for (size_t i = 1; i < 3; i++)
	{																			//这里换成==  不拆炸弹
		if (CardPoint(i) >(m_struOutCard.cbOutCardValue) && m_cbCardIndex[wChairID][i] == tmp)
		{
			//提示真值
			std::vector<BYTE> temp(tmp, i);
			temp = FindCard(wChairID, temp);

			int k = 0;
			for (auto it : temp)
			{
				m_cbHintCard[m_cbHintNum][k] = it;
				k++;
			}
			++m_cbHintNum;
		}
	}
}

void CTableFrameSinkOther::HintSignleStraightFree_1(WORD wChairID, BYTE tmp, BYTE num)
{
	//提示真值的算法
	bool bIsOk = false;
	std::vector<BYTE> temp{};
	int max = 0;
	if (tmp==1){max = 11;}
	else{max = 14;}
	for (size_t i = 3; i<max; i++)
	{
		if (m_cbCardIndex[wChairID][i] >= tmp)
		{
			bIsOk = true;
			temp.insert(temp.end(), tmp, i);

			for (BYTE j = 1; j < num; j++)
			{
				BYTE n = i;		//不拆炸弹
				BYTE m = n + j;
				if (m == 14)
				{
					m = 1;
				}
				if ((m_cbCardIndex[wChairID][m] < tmp) || (n + j == 2) || (n + j> 14) || (m_cbCardIndex[wChairID][m] >3) || (m_cbCardIndex[wChairID][n] >3))
				{
					bIsOk = false;
					temp.clear();
					break;
				}
				temp.insert(temp.end(), tmp, m);
			}
		}

		if (bIsOk)
		{
			temp = FindCard(wChairID, temp);
			int k = 0;
			for (auto it : temp)
			{
				m_cbHintCard[m_cbHintNum][k] = it;
				k++;
			}
			++m_cbHintNum;
			temp.clear();
		}
	}
}

bool CTableFrameSinkOther::OnlyKing(WORD wChairID)
{
	for (size_t i = 0; i < 17; i++)
	{
		if (i<14 &&m_cbCardIndex[wChairID][i]!=0)
		{
			return false;
		}
	}
	return true;
}

bool CTableFrameSinkOther::OutOnlyCard(WORD wChairID)
{
	int t_num = 0;
	for (size_t i = 14; i < 17; i++)
	{
		t_num += m_cbCardIndex[wChairID][i];
		m_cbCardIndex[wChairID][i] = 0;
	}

	std::vector<BYTE> t_vec{};
	for (size_t i = 0; i < 41; i++)
	{
		if (m_cbCardData[wChairID][i] == 0x4e || m_cbCardData[wChairID][i] == 0x4f || m_cbCardData[wChairID][i] == 0x51)
		{ 
			t_vec.push_back(m_cbCardData[wChairID][i]);
			m_cbCardData[wChairID][i] = 0; 
		}
	}

	if (t_num>=4)
	{
		//BombScore(wChairID, t_num);
	}

	CMD_S_GT_OperateResult_CHU struOutCard = { 0 };
	struOutCard.wOptUser = wChairID;
	std::copy(t_vec.begin(), t_vec.end(), struOutCard.cbCardData);
	struOutCard.cbIsFirst = 1;
	struOutCard.cbIsTrust = 1;
	struOutCard.cbLeftCard = 0;

	//出牌记录
	ZeroMemory(&m_struOutCard, sizeof(m_struOutCard));
	m_struOutCard.cbOutCardCount = t_num;
	std::copy(t_vec.begin(), t_vec.end(), m_struOutCard.cbOutCardData);
	
	switch (t_num)
	{
	case 1:
	{
		m_struOutCard.cbOutCardType = CARD_TYPE_SINGLE;
		struOutCard.cbCardType = CARD_TYPE_SINGLE;
		break;
	}
	case 2:
	{
		m_struOutCard.cbOutCardType = CARD_TYPE_PAIR;
		struOutCard.cbCardType = CARD_TYPE_PAIR;
		break;
	}
	case 3:
	{
		m_struOutCard.cbOutCardType = CARD_TYPE_THREE;
		struOutCard.cbCardType = CARD_TYPE_THREE;
		break;
	}
	default:
		m_struOutCard.cbOutCardType = CARD_TYPE_BOMB;
		struOutCard.cbCardType = CARD_TYPE_BOMB;
		break;
	}
	
	m_struOutCard.cbOutCardValue = 0;
	m_struOutCard.wOutCardUser = wChairID;

	m_listOutCard.push_back(m_struOutCard);
	//要牌记录
	m_cbResponse[wChairID] = 2;
	m_CardDataNum[wChairID] -= t_num;
	struOutCard.Fenshu = m_Card510k[5] * 5 + (m_Card510k[10] + m_Card510k[13]) * 10;
	if (struOutCard.cbLeftCard == 0)
	{
		m_cbYouShu++;
		struOutCard.cbYouShu = m_cbYouShu;
		m_cbUserYouShu[wChairID] = m_cbYouShu;
		m_cbplaynum--;
	}
	
	m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_OPERATE_CHU_RESULT_GT, &struOutCard, sizeof(struOutCard));
	m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_OPERATE_CHU_RESULT_GT, &struOutCard, sizeof(struOutCard));
	RepayRecord(INVALID_CHAIR, SUB_S_OPERATE_CHU_RESULT_GT, &struOutCard, sizeof(struOutCard));

	if (struOutCard.cbLeftCard == 0)
	{
		/*CMD_S_OUT_TEAMPOKERHAND cbTeammateCardData;
		for (size_t i = 0; i < 41; i++)
		{
			cbTeammateCardData.idUser = wChairID;
			cbTeammateCardData.cbTeamHandCardData[i] = m_cbCardData[(wChairID + 2) % 4][i];
		}
		m_pITableFrame->SendTableData(wChairID, SUB_S_OUT_TEAMPOKERHAND, &cbTeammateCardData, sizeof(cbTeammateCardData));
		RepayRecord(INVALID_CHAIR, SUB_S_OUT_TEAMPOKERHAND, &cbTeammateCardData, sizeof(cbTeammateCardData));*/
	}

	if (struOutCard.cbLeftCard == 0)
	{
		if (m_CardDataNum[(wChairID + 2) % 4] == 0)
		{
			OnEventGameConclude(0, NULL, GER_NORMAL);
			return true;
		}
	}

	//下家操作
	return NextOperate(wChairID);
}

void CTableFrameSinkOther::GameBombScore(std::vector<std::vector<CardAndColor>>& Temp)
{
	std::unordered_map<BYTE, BYTE> umap = { { 6, 1 }, { 7, 2 }, { 8, 4 }, { 9, 6 }, { 10, 8 }, { 11, 10 }, { 12, 12 }, { 13, 14 }, { 14, 16 }, { 15, 18 }, { 16, 20 }, { 17, 22 }, { 18, 24 }, { 19, 26 }, { 20, 28 } };
	std::vector<std::vector<CardAndColor>> Temps(Temp);

	BYTE Laizi[4] = { 0 };
	BYTE Wang[4] = { 0 };
	for (size_t i = 0; i < 4; i++){Laizi[i] += m_cbCardIndex[i][16];}
	for (size_t i = 0; i < 4; i++)
	{
		for (size_t j = 14; j < 16; j++)
		{
			Wang[i] += m_cbCardIndex[i][j];
		}
	}

	
	for (size_t i = 0; i < 4; i++)
	{
		int MaxBomb = 0;
		int k = 0;
		for (size_t j = 1; j < 14; j++)
		{
			if (Temps[i][j].Num>3)
			{
				if (Temps[i][j].Num>MaxBomb)
				{
					MaxBomb = Temps[i][j].Num;
					k = j;
				}
			}
		}

		if (MaxBomb == 0 && Laizi[i]==2)	//3-A 都是3张(或更少 由王顶替) 再加两张癞子 只能凑个5炸
		{
			return;
		}

		if (MaxBomb>4)
		{
			Temps[i][k].Num = Temps[i][k].Num + Laizi[i] + Wang[i];
		}
		else if (MaxBomb==4)
		{
			Temps[i][k].Num = Temps[i][k].Num + Laizi[i];
		}

		for (size_t j = 1; j < 14; j++)
		{
			if (Temps[i][j].Num>5)
			{
				BYTE score = umap.find(Temps[i][j].Num)->second;

				m_Bomb[i] += score * 2;
				m_Bomb[(i + 1) % 4] -= score;
				m_Bomb[(i + 3) % 4] -= score;
			}
		}

	}

}

void CTableFrameSinkOther::calculate510k()
{
	if (m_twoplay)
	{
		if (m_cbUserYouShu[0] == 1)
		{
			if (!m_Quankai)
			{
				m_PaiMing[0] += 3; m_cbWinCount[0] = 1; m_IsWin[0]++;
				m_PaiMing[2] -= 3; m_cbWinCount[2] = 0;
			}
			else
			{
				m_PaiMing[0] += 2; m_cbWinCount[0] = 1; m_IsWin[0]++;
				m_PaiMing[2] -= 2; m_cbWinCount[2] = 0;
			}
		}

		if (m_cbUserYouShu[2] == 1)
		{
			if (!m_Quankai)
			{
				m_PaiMing[0] -= 3; m_cbWinCount[0] = 0;
				m_PaiMing[2] += 3; m_cbWinCount[2] = 1; m_IsWin[2]++;
			}
			else
			{
				m_PaiMing[0] -= 2; m_cbWinCount[0] = 0;
				m_PaiMing[2] += 2; m_cbWinCount[2] = 1; m_IsWin[2]++;
			}
		}
	}
	
	if (!m_twoplay && m_userCount==3)
	{
		if (m_IsJiaoDuPlay)
		{
			BYTE DuPlay = 255;
			for (size_t i = 0; i < m_userCount; i++)
			{
				if (m_IsJiaoDu[i] == 1){ DuPlay = i; }
			}

			if (DuPlay>3)
			{
				CString cstr = L"";
				cstr.Format(L"DuPlay未能初始化，DuPlay:%d", DuPlay);
				CTraceService::TraceString(cstr, TraceLevel_Warning);
				DuPlay = 0;
			}

			if (m_cbUserYouShu[DuPlay]==1)
			{
				if (!m_Quankai)
				{
					m_PaiMing[DuPlay] += 12;
					m_cbWinCount[DuPlay] = 1; m_IsWin[DuPlay]++;
					for (size_t i = 0; i < m_userCount; i++)
					{
						if (i == DuPlay){ continue; }
						m_PaiMing[i] -= 6;
						m_cbWinCount[i] = 0;
					}
				}
				else
				{
					m_PaiMing[DuPlay] += 8;
					m_cbWinCount[DuPlay] = 1; m_IsWin[DuPlay]++;
					for (size_t i = 0; i < m_userCount; i++)
					{
						if (i == DuPlay){ continue; }
						m_PaiMing[i] -= 4;
						m_cbWinCount[i] = 0;
					}
				}
				
			}
			else
			{
				if (!m_Quankai)
				{
					m_PaiMing[DuPlay] -= 12;
					m_cbWinCount[DuPlay] = 0;
					for (size_t i = 0; i < m_userCount; i++)
					{
						if (i == DuPlay){ continue; }
						m_PaiMing[i] += 6;
						m_cbWinCount[i] = 1; m_IsWin[i]++;
					}
				}
				else
				{
					m_PaiMing[DuPlay] -= 8;
					m_cbWinCount[DuPlay] = 0;
					for (size_t i = 0; i < m_userCount; i++)
					{
						if (i == DuPlay){ continue; }
						m_PaiMing[i] += 4;
						m_cbWinCount[i] = 1; m_IsWin[i]++;
					}
				}
			}
		}
		else   //不打独
		{
			for (size_t i = 0; i < m_userCount; i++)
			{
				if (m_cbUserYouShu[i] == 1){ m_PaiMing[i] += 2; m_cbWinCount[i] = 1;  m_IsWin[i]++; }
				if (m_cbUserYouShu[i] == 2){ m_PaiMing[i] += 1; m_cbWinCount[i] = 1;  m_IsWin[i]++; }
				if (m_cbUserYouShu[i] == 0){ m_PaiMing[i] -= 3; m_cbWinCount[i] = 0; }
			}
		}

	}

	if (m_userCount==4)
	{
		if (m_IsJiaoDuPlay)
		{
			BYTE DuPlay = 255;

			for (size_t i = 0; i < m_userCount; i++)
			{
				if (m_IsJiaoDu[i] == 1){ DuPlay = i; }
			}
			if (DuPlay>3)
			{
				CString cstr = L"";
				cstr.Format(L"DuPlay未能初始化，DuPlay:%d", DuPlay);
				CTraceService::TraceString(cstr, TraceLevel_Warning);
				DuPlay = 0;
			}
			if (m_cbUserYouShu[DuPlay] == 1)
			{
				if (!m_Quankai)
				{
					m_PaiMing[DuPlay] += 18;
					m_cbWinCount[DuPlay] = 1; m_IsWin[DuPlay]++;
					for (size_t i = 0; i < m_userCount; i++)
					{
						if (i == DuPlay){ continue; }
						m_PaiMing[i] -= 6;
						m_cbWinCount[i] = 0;
					}
				}
				else
				{
					m_PaiMing[DuPlay] += 12;
					m_cbWinCount[DuPlay] = 1; m_IsWin[DuPlay]++;
					for (size_t i = 0; i < m_userCount; i++)
					{
						if (i == DuPlay){ continue; }
						m_PaiMing[i] -= 4;
						m_cbWinCount[i] = 0;
					}
				}

			}
			else
			{
				if (!m_Quankai)
				{
					m_PaiMing[DuPlay] -= 18;
					m_cbWinCount[DuPlay] = 0;
					for (size_t i = 0; i < m_userCount; i++)
					{
						if (i == DuPlay){ continue; }
						m_PaiMing[i] += 6;
						m_cbWinCount[i] = 1; m_IsWin[i]++;
					}
				}
				else
				{
					m_PaiMing[DuPlay] -= 12;
					m_cbWinCount[DuPlay] = 0;
					for (size_t i = 0; i < m_userCount; i++)
					{
						if (i == DuPlay){ continue; }
						m_PaiMing[i] += 4;
						m_cbWinCount[i] = 1; m_IsWin[i]++;
					}
				}
			}
		}
		else     //不打独
		{
			BYTE OnePlay = 255;
			for (size_t i = 0; i < m_userCount; i++)
			{
				if (m_cbUserYouShu[i] == 1)
				{
					OnePlay = i;
				}
			}

			if (OnePlay>3)
			{
				CString cstr = L"";
				cstr.Format(L"OnePlay未能初始化，OnePlay:%d", OnePlay);
				CTraceService::TraceString(cstr, TraceLevel_Warning);
				OnePlay = 0;
			}

			BYTE Onefriend = m_Fenzu[OnePlay];

			//末游给分
			for (size_t i = 0; i < m_userCount; i++)
			{
				if (m_cbUserYouShu[i] == 0)
				{
					//末游手里没打出去的分数归对家分数最高的那个人
					for (size_t j = 0; j < m_userCount; j++)
					{
						if (j == i || j == m_Fenzu[i]){ continue; }
						if (m_TanPai[j]>m_TanPai[m_Fenzu[j]])
						{
							m_TanPai[j] += m_cbCardIndex[i][5] * 5 + (m_cbCardIndex[i][0x0a] + m_cbCardIndex[i][0x0d]) * 10;
						}
						else
						{
							m_TanPai[m_Fenzu[j]] += m_cbCardIndex[i][5] * 5 + (m_cbCardIndex[i][0x0a] + m_cbCardIndex[i][0x0d]) * 10;
						}
						break;
					}

					//已经抓到的分数归头游
					m_TanPai[OnePlay] += m_TanPai[i];
					m_TanPai[i] = 0;
					//break;
				}
			}


			if (!m_Quankai)
			{
				if (m_cbUserYouShu[Onefriend] == 2 || (m_TanPai[OnePlay] + m_TanPai[Onefriend]==200))
				{
					m_PaiMing[OnePlay] += 4; m_cbWinCount[OnePlay] = 1; m_IsWin[OnePlay]++;
					m_PaiMing[Onefriend] += 4; m_cbWinCount[Onefriend] = 1; m_IsWin[Onefriend]++;
					for (size_t i = 0; i < m_userCount; i++)
					{
						if (i == OnePlay || i == Onefriend) { continue; }
						m_PaiMing[i] -= 4; m_cbWinCount[i] = 0;
					}
				}
				else
				{
					if (m_TanPai[OnePlay]+m_TanPai[Onefriend]>=100)
					{
						m_PaiMing[OnePlay] += 3; m_cbWinCount[OnePlay] = 1; m_IsWin[OnePlay]++;
						m_PaiMing[Onefriend] += 3; m_cbWinCount[Onefriend] = 1; m_IsWin[Onefriend]++;
						for (size_t i = 0; i < m_userCount; i++)
						{
							if (i == OnePlay || i == Onefriend) { continue; }
							m_PaiMing[i] -= 3; m_cbWinCount[i] = 0;
						}
					}
					else
					{
						m_PaiMing[OnePlay] -= 3; m_cbWinCount[OnePlay] = 0;
						m_PaiMing[Onefriend] -= 3; m_cbWinCount[Onefriend] = 0;
						for (size_t i = 0; i < m_userCount; i++)
						{
							if (i == OnePlay || i == Onefriend) { continue; }
							m_PaiMing[i] += 3; m_cbWinCount[i] = 1; m_IsWin[i]++;
						}
					}
				}
			}
			else
			{
				if (m_cbUserYouShu[Onefriend] == 2)
				{
					m_PaiMing[OnePlay] += 3; m_cbWinCount[OnePlay] = 1; m_IsWin[OnePlay]++;
					m_PaiMing[Onefriend] += 3; m_cbWinCount[Onefriend] = 1; m_IsWin[Onefriend]++;
					for (size_t i = 0; i < m_userCount; i++)
					{
						if (i == OnePlay || i == Onefriend) { continue; }
						m_PaiMing[i] -= 3; m_cbWinCount[i] = 0;
					}
				}
				else
				{
					if (m_TanPai[OnePlay] + m_TanPai[Onefriend] >= 100)
					{
						m_PaiMing[OnePlay] += 2; m_cbWinCount[OnePlay] = 1;
						m_PaiMing[Onefriend] += 2; m_cbWinCount[Onefriend] = 1;
						for (size_t i = 0; i < m_userCount; i++)
						{
							if (i == OnePlay || i == Onefriend) { continue; }
							m_PaiMing[i] -= 2; m_cbWinCount[i] = 0;
						}
					}
					else
					{
						m_PaiMing[OnePlay] -= 2; m_cbWinCount[OnePlay] = 0;
						m_PaiMing[Onefriend] -= 2; m_cbWinCount[Onefriend] = 0;
						for (size_t i = 0; i < m_userCount; i++)
						{
							if (i == OnePlay || i == Onefriend) { continue; }
							m_PaiMing[i] += 2; m_cbWinCount[i] = 1; m_IsWin[i]++;
						}
					}
				}

			}
		}
	}


	for (size_t i = 0; i < m_userCount; i++)
	{
		if (m_twoplay && i == 1){ continue; }
		if (m_cbUserYouShu[i] == 1){ m_wNextBankerUser = i; }
	}
}

void CTableFrameSinkOther::ShowCard()
{
	m_nGameStatus = GAME_STATUS_LiangZha;

	BYTE LiangZha[50 * 4];
	ZeroMemory(LiangZha, sizeof(LiangZha));

	for (size_t i = 0; i < 4; i++)
	{

		//先找出最大的炸弹
		BYTE maxArr = m_cbCardIndex[i][0];
		BYTE index = 0;
		for (size_t j = 1; j < 14; j++)
		{
			if (m_cbCardIndex[i][j] > maxArr)
			{
				maxArr = m_cbCardIndex[i][j];
				index = j;
			}
		}

		size_t rowStart = i * 50;
		size_t currentPos = 0;
		for (size_t j = 0; j < 41; j++)
		{
			if (index == (m_cbCardData[i][j] & 0x0f))
			{
				LiangZha[rowStart + currentPos] = m_cbCardData[i][j];
				currentPos++;
			}
		}

		if (currentPos<5)//没有纯5炸,不用去组王和癞子了
		{
			for (size_t j = 0; j < 50; j++)
			{
				LiangZha[rowStart + j] = 0;
				break;
			}
		}
		else
		{
			//把大小王癞子全加上
			for (size_t j = 0; j < 41; j++)
			{
				if (0x4e == m_cbCardData[i][j])
				{
					for (size_t k = 0; k < m_cbCardData[i][14]; k++)
					{
						LiangZha[rowStart + currentPos] = 0x4e;
						currentPos++;
					}
				}
				if (0x4f == m_cbCardData[i][j])
				{
					for (size_t k = 0; k < m_cbCardData[i][15]; k++)
					{
						LiangZha[rowStart + currentPos] = 0x4f;
						currentPos++;
					}
				}
				if (0x51 == m_cbCardData[i][j])
				{
					for (size_t k = 0; k < m_cbCardData[i][15]; k++)
					{
						LiangZha[rowStart + currentPos] = 0x51;
						currentPos++;
					}
				}

				if (currentPos<7)//没有6炸以上的炸弹(有5炸但王和癞子组不成6炸以上)
				{
					for (size_t j = 0; j < 50; j++)
					{
						LiangZha[rowStart + j] = 0;
						break;
					}
				}
			}
		}


		//找出剩余大于6炸的炸弹
		LiangZha[rowStart + currentPos] = 0; //中间先插入一个0
		currentPos++;

		for (size_t j = 1; j < 14; j++)
		{
			if (j==index){continue;}
			if (m_cbCardIndex[i][j]>6)
			{
				for (size_t k = 0; k < 41; k++)
				{
					if (j == (m_cbCardData[i][k] & 0x0f))
					{
						LiangZha[rowStart + currentPos] = m_cbCardData[i][k];
						currentPos++;
					}
				}
			}
			LiangZha[rowStart + currentPos] = 0;
			currentPos++;
		}

	}

	CMD_S_KAN_POKER  KanPoker = { 0 };
	CopyMemory(KanPoker.cbKanCardData, LiangZha, sizeof(LiangZha));
	CopyMemory(m_LiangZha, LiangZha, sizeof(LiangZha));
	m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_KAN_POKER, &KanPoker, sizeof(KanPoker));//发送数据 
	m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_KAN_POKER, &KanPoker, sizeof(KanPoker));
	RepayRecord(INVALID_CHAIR, SUB_S_KAN_POKER, &KanPoker, sizeof(KanPoker));
}

void CTableFrameSinkOther::HintSignle_PLM(WORD wChairID, BYTE tmp)
{
	for (size_t i = 3; i < 14; i++)
	{
		if (CardPoint(i) >(m_struOutCard.cbOutCardValue) && m_cbCardIndex[wChairID][i] == tmp)
		{
			//不拆炸弹
			if (m_cbCardIndex[wChairID][i] > 3){continue;}

			//提示真值
			std::vector<BYTE> temp(tmp, i);
			temp = FindCard(wChairID, temp);

			int k = 0;
			for (auto it : temp)
			{
				if (k >= HANDCARD_NUM_DD)
				{
					CString cstr = L"";
					cstr.Format(L"内存中手牌超出27张");
					CTraceService::TraceString(cstr, TraceLevel_Normal);
					return;
				}
				m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
				k++;
			}

			if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
			{
				CString cstr = L"";
				cstr.Format(L"提示手牌超出最大值");
				CTraceService::TraceString(cstr, TraceLevel_Normal);
				return;
			}

			++m_cbHintNum_Show;
		}
	}
	
	for (size_t i = 1; i < 3; i++)
	{
		if (CardPoint(i) >(m_struOutCard.cbOutCardValue) && m_cbCardIndex[wChairID][i] == tmp)
		{
			//不拆炸弹
			if (m_cbCardIndex[wChairID][i] > 3){ continue; }

			//提示真值
			std::vector<BYTE> temp(tmp, i);
			temp = FindCard(wChairID, temp);

			int k = 0;
			for (auto it : temp)
			{
				if (k >= HANDCARD_NUM_DD)
				{
					CString cstr = L"";
					cstr.Format(L"内存中手牌超出27张");
					CTraceService::TraceString(cstr, TraceLevel_Normal);
					return;
				}
				m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
				k++;
			}
			if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
			{
				CString cstr = L"";
				cstr.Format(L"提示手牌超出最大值");
				CTraceService::TraceString(cstr, TraceLevel_Normal);
				return;
			}
			++m_cbHintNum_Show;
		}
	}

	for (size_t i = 14; i < 16; i++)
	{
		if (CardPoint(i) >(m_struOutCard.cbOutCardValue) && m_cbCardIndex[wChairID][i] == tmp)
		{
			//不拆炸弹
			if (m_cbCardIndex[wChairID][i] > 2
				|| (!m_Quankai && (m_cbCardIndex[wChairID][14] + m_cbCardIndex[wChairID][15]>1))
				) 
			{ 
				continue;
			}

			//提示真值
			std::vector<BYTE> temp(tmp, i);
			temp = FindCard(wChairID, temp);

			int k = 0;
			for (auto it : temp)
			{
				if (k >= HANDCARD_NUM_DD)
				{
					CString cstr = L"";
					cstr.Format(L"内存中手牌超出27张");
					CTraceService::TraceString(cstr, TraceLevel_Normal);
					return;
				}
				m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
				k++;
			}
			if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
			{
				CString cstr = L"";
				cstr.Format(L"提示手牌超出最大值");
				CTraceService::TraceString(cstr, TraceLevel_Normal);
				return;
			}
			++m_cbHintNum_Show;
		}
	}

	if (tmp==1)
	{
		for (size_t i = 3; i < 14; i++)
		{
			if (CardPoint(i) >(m_struOutCard.cbOutCardValue) && m_cbCardIndex[wChairID][i] == 2)
			{
				//不拆炸弹
				if (m_cbCardIndex[wChairID][i] > 3){ continue; }

				//提示真值
				std::vector<BYTE> temp(tmp, i);
				temp = FindCard(wChairID, temp);

				int k = 0;
				for (auto it : temp)
				{
					if (k >= HANDCARD_NUM_DD)
					{
						CString cstr = L"";
						cstr.Format(L"内存中手牌超出27张");
						CTraceService::TraceString(cstr, TraceLevel_Normal);
						return;
					}
					m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
					k++;
				}
				if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
				{
					CString cstr = L"";
					cstr.Format(L"提示手牌超出最大值");
					CTraceService::TraceString(cstr, TraceLevel_Normal);
					return;
				}
				++m_cbHintNum_Show;
			}
		}

		for (size_t i = 1; i < 3; i++)
		{
			if (CardPoint(i) >(m_struOutCard.cbOutCardValue ) && m_cbCardIndex[wChairID][i] ==2)
			{
				//不拆炸弹
				if (m_cbCardIndex[wChairID][i] > 3){ continue; }

				//提示真值
				std::vector<BYTE> temp(tmp, i);
				temp = FindCard(wChairID, temp);

				int k = 0;
				for (auto it : temp)
				{
					if (k >= HANDCARD_NUM_DD)
					{
						CString cstr = L"";
						cstr.Format(L"内存中手牌超出27张");
						CTraceService::TraceString(cstr, TraceLevel_Normal);
						return;
					}
					m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
					k++;
				}
				if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
				{
					CString cstr = L"";
					cstr.Format(L"提示手牌超出最大值");
					CTraceService::TraceString(cstr, TraceLevel_Normal);
					return;
				}
				++m_cbHintNum_Show;
			}
		}

		for (size_t i = 3; i < 14; i++)
		{
			if (CardPoint(i) >(m_struOutCard.cbOutCardValue ) && m_cbCardIndex[wChairID][i] == 3)
			{
				//不拆炸弹
				if (m_cbCardIndex[wChairID][i] > 3){ continue; }

				//提示真值
				std::vector<BYTE> temp(tmp, i);
				temp = FindCard(wChairID, temp);

				int k = 0;
				for (auto it : temp)
				{
					if (k >= HANDCARD_NUM_DD)
					{
						CString cstr = L"";
						cstr.Format(L"内存中手牌超出27张");
						CTraceService::TraceString(cstr, TraceLevel_Normal);
						return;
					}
					m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
					k++;
				}
				if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
				{
					CString cstr = L"";
					cstr.Format(L"提示手牌超出最大值");
					CTraceService::TraceString(cstr, TraceLevel_Normal);
					return;
				}
				++m_cbHintNum_Show;
			}
		}

		for (size_t i = 1; i < 3; i++)
		{
			if (CardPoint(i) >(m_struOutCard.cbOutCardValue ) && m_cbCardIndex[wChairID][i] == 3)
			{
				//不拆炸弹
				if (m_cbCardIndex[wChairID][i] > 3){ continue; }

				//提示真值
				std::vector<BYTE> temp(tmp, i);
				temp = FindCard(wChairID, temp);

				int k = 0;
				for (auto it : temp)
				{
					if (k >= HANDCARD_NUM_DD)
					{
						CString cstr = L"";
						cstr.Format(L"内存中手牌超出27张");
						CTraceService::TraceString(cstr, TraceLevel_Normal);
						return;
					}
					m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
					k++;
				}
				if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
				{
					CString cstr = L"";
					cstr.Format(L"提示手牌超出最大值");
					CTraceService::TraceString(cstr, TraceLevel_Normal);
					return;
				}
				++m_cbHintNum_Show;
			}
		}
	}

	else
	{
		for (size_t i = 3; i < 14; i++)
		{
			if (CardPoint(i) >(m_struOutCard.cbOutCardValue ) && m_cbCardIndex[wChairID][i] > tmp)
			{
				//不拆炸弹
				if (m_cbCardIndex[wChairID][i] > 3){ continue; }

				//提示真值
				std::vector<BYTE> temp(tmp, i);
				temp = FindCard(wChairID, temp);

				int k = 0;
				for (auto it : temp)
				{
					if (k >= HANDCARD_NUM_DD)
					{
						CString cstr = L"";
						cstr.Format(L"内存中手牌超出27张");
						CTraceService::TraceString(cstr, TraceLevel_Normal);
						return;
					}
					m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
					k++;
				}
				if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
				{
					CString cstr = L"";
					cstr.Format(L"提示手牌超出最大值");
					CTraceService::TraceString(cstr, TraceLevel_Normal);
					return;
				}
				++m_cbHintNum_Show;
			}
		}

		for (size_t i = 1; i < 3; i++)
		{
			if (CardPoint(i) >(m_struOutCard.cbOutCardValue ) && m_cbCardIndex[wChairID][i] > tmp)
			{
				//不拆炸弹
				if (m_cbCardIndex[wChairID][i] > 3){ continue; }

				//提示真值
				std::vector<BYTE> temp(tmp, i);
				temp = FindCard(wChairID, temp);

				int k = 0;
				for (auto it : temp)
				{
					if (k >= HANDCARD_NUM_DD)
					{
						CString cstr = L"";
						cstr.Format(L"内存中手牌超出27张");
						CTraceService::TraceString(cstr, TraceLevel_Normal);
						return;
					}
					m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
					k++;
				}
				if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
				{
					CString cstr = L"";
					cstr.Format(L"提示手牌超出最大值");
					CTraceService::TraceString(cstr, TraceLevel_Normal);
					return;
				}
				++m_cbHintNum_Show;
			}
		}
	}

	
	
}

void CTableFrameSinkOther::HintSignleStraight_PLM(WORD wChairID, BYTE tmp)
{
	//提示真值的算法
	bool bIsOk = false;
	std::vector<BYTE> temp{};
	for (BYTE i = 3; i < 14; i++)
	{
		if (i == 2)break;
		if (CardPoint(i)>(CardPoint(m_struOutCard.cbOutCardValue )) && m_cbCardIndex[wChairID][i] >= tmp)
		{
			if (m_cbCardIndex[wChairID][i] > 3){ continue; }

			bIsOk = true;
			temp.insert(temp.end(), tmp, i);
			for (BYTE j = 1; j < m_struOutCard.cbOutCardCount / tmp; j++)
			{
				BYTE n = i;
				if (i == 1){ n += 13; }
	
				if ((m_cbCardIndex[wChairID][n - j] < tmp) || (n - j == 2) || (n - j<0) || m_cbCardIndex[wChairID][n - j] >3)
				{
					bIsOk = false;
					temp.clear();
					break;
				}
				temp.insert(temp.end(), tmp, (n - j));
			}
		}
		
		if (bIsOk)
		{
			temp = FindCard(wChairID, temp);
			int k = 0;
			for (auto it : temp)
			{
				if (k >= HANDCARD_NUM_DD)
				{
					CString cstr = L"";
					cstr.Format(L"内存中手牌超出27张");
					CTraceService::TraceString(cstr, TraceLevel_Normal);
					return;
				}
				m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
				k++;
			}
			if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
			{
				CString cstr = L"";
				cstr.Format(L"提示手牌超出最大值");
				CTraceService::TraceString(cstr, TraceLevel_Normal);
				return;
			}
			++m_cbHintNum_Show;
			temp.clear();
		}
		if (i == 13){ i = 0; }
		if (i == 2){ break; }
	}
}

bool CTableFrameSinkOther::FreePromptAlgorithm_PLM(WORD wChairID)
{
	ZeroMemory(&m_struOutCard, sizeof(m_struOutCard));

	//清空上次的提示信息
	m_cbHintNum_Show = 0;
	m_cbCurrentHintNum_Show = 0;
	ZeroMemory(m_cbHintCard_Show, sizeof(m_cbHintCard_Show));

	bool t_num = false;
	for (size_t i = 3; i < 14; i++)
	{
		if (m_cbCardIndex[wChairID][i]>3 || m_cbCardIndex[wChairID][i]<1){ continue; }
		//提示真值

		std::vector<BYTE> temp(m_cbCardIndex[wChairID][i], i);

		if (m_cbCardIndex[wChairID][i] == 3 && m_CardDataNum[wChairID]>3)
		{
			if (m_CardDataNum[wChairID] == 4)
			{
				for (size_t j = 1; j < 16; j++)
				{
					if (m_cbCardIndex[wChairID][j]== 1)
					{
						BYTE Card = j;
						if (j == 14){ Card = 0x0e; };
						if (j == 15){ Card = 0x0f; };
						temp.insert(temp.end(), 1, Card);
					}
				}

			}
			else
			{
				int num = 2;
				for (size_t k = 1; k <= 3; k++)
				{
					for (size_t j = 3; j < 14; j++)
					{
						if (num && m_cbCardIndex[wChairID][j] == k)
						{
							if (j == i){ continue; }

							std::vector<BYTE> temp0;
							if (num>1 && k>1)
							{
								temp.insert(temp.end(), num, j);
								num = 0;
							}
							else
							{
								temp.insert(temp.end(), 1, j);
								num--;
							}
						}
					}
					for (size_t j = 1; j < 3; j++)
					{
						if (num && m_cbCardIndex[wChairID][j] == k)
						{
							if (j == i){ continue; }

							std::vector<BYTE> temp0;
							if (num>1 && k>1)
							{
								temp.insert(temp.end(), num, j);
								num = 0;
							}
							else
							{
								temp.insert(temp.end(), 1, j);
								num--;
							}
						}
					}
				}
			}

			temp = FindCard(wChairID, temp);
			int k = 0;
			for (auto it : temp)
			{
				if (k >= HANDCARD_NUM_DD)
				{
					CString cstr = L"";
					cstr.Format(L"内存中手牌超出27张");
					CTraceService::TraceString(cstr, TraceLevel_Normal);
					return true;
				}
				m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
				k++;
			}
			if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
			{
				CString cstr = L"";
				cstr.Format(L"提示手牌超出最大值");
				CTraceService::TraceString(cstr, TraceLevel_Normal);
				return true;
			}
			++m_cbHintNum_Show;
			t_num = true;

		}
		else
		{
			temp = FindCard(wChairID, temp);
			int k = 0;
			for (auto it : temp)
			{
				if (k >= HANDCARD_NUM_DD)
				{
					CString cstr = L"";
					cstr.Format(L"内存中手牌超出27张");
					CTraceService::TraceString(cstr, TraceLevel_Normal);
					return true;
				}
				m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
				k++;
			}
			if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
			{
				CString cstr = L"";
				cstr.Format(L"提示手牌超出最大值");
				CTraceService::TraceString(cstr, TraceLevel_Normal);
				return true;
			}
			++m_cbHintNum_Show;
			t_num = true;
		}
		
	}

	for (size_t i = 1; i < 3; i++)
	{
		if (m_cbCardIndex[wChairID][i]>3 || m_cbCardIndex[wChairID][i]<1){ continue; }
		//提示真值

		std::vector<BYTE> temp(m_cbCardIndex[wChairID][i], i);

		if (m_cbCardIndex[wChairID][i] == 3 && m_CardDataNum[wChairID]>3)
		{
			if (m_CardDataNum[wChairID] == 4)
			{
				for (size_t j = 1; j < 16; j++)
				{
					if (m_cbCardIndex[wChairID][j] == 1)
					{
						BYTE Card = j;
						if (j == 14){ Card = 0x0e; };
						if (j == 15){ Card = 0x0f; };
						temp.insert(temp.end(), 1, Card);
					}
				}

			}
			else
			{
				int num = 2;
				for (size_t k = 1; k <= 3; k++)
				{
					for (size_t j = 1; j < 14; j++)
					{
						if (num && m_cbCardIndex[wChairID][j] == k)
						{
							if (j == i){ continue; }

							std::vector<BYTE> temp0;
							if (num>1 && k>1)
							{
								temp.insert(temp.end(), num, j);
								num = 0;
							}
							else
							{
								temp.insert(temp.end(), 1, j);
								num--;
							}


						}
					}

					for (size_t j = 1; j < 3; j++)
					{
						if (num && m_cbCardIndex[wChairID][j] == k)
						{
							if (j == i){ continue; }

							std::vector<BYTE> temp0;
							if (num>1 && k>1)
							{
								temp.insert(temp.end(), num, j);
								num = 0;
							}
							else
							{
								temp.insert(temp.end(), 1, j);
								num--;
							}


						}
					}

				}

			}

			temp = FindCard(wChairID, temp);
			int k = 0;
			for (auto it : temp)
			{
				if (k >= HANDCARD_NUM_DD)
				{
					CString cstr = L"";
					cstr.Format(L"内存中手牌超出27张");
					CTraceService::TraceString(cstr, TraceLevel_Normal);
					return true;
				}
				m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
				k++;
			}
			if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
			{
				CString cstr = L"";
				cstr.Format(L"提示手牌超出最大值");
				CTraceService::TraceString(cstr, TraceLevel_Normal);
				return true;
			}
			++m_cbHintNum_Show;
			t_num = true;

		}
		else
		{
			temp = FindCard(wChairID, temp);
			int k = 0;
			for (auto it : temp)
			{
				if (k >= HANDCARD_NUM_DD)
				{
					CString cstr = L"";
					cstr.Format(L"内存中手牌超出27张");
					CTraceService::TraceString(cstr, TraceLevel_Normal);
					return true;
				}
				m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
				k++;
			}
			if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
			{
				CString cstr = L"";
				cstr.Format(L"提示手牌超出最大值");
				CTraceService::TraceString(cstr, TraceLevel_Normal);
				return true;
			}
			++m_cbHintNum_Show;
			t_num = true;
		}
	}
	
	if (!t_num)	//手里只有炸弹了
	{
		for (size_t j = 4;j < 9; j++)
		{
			for (size_t i = 3; i < 14; i++)
			{
				if (m_cbCardIndex[wChairID][i] == j)
				{
					std::vector<BYTE> temp(m_cbCardIndex[wChairID][i], i);
					temp = FindCard(wChairID, temp);
					int k = 0;
					for (auto it : temp)
					{
						if (k >= HANDCARD_NUM_DD)
						{
							CString cstr = L"";
							cstr.Format(L"内存中手牌超出27张");
							CTraceService::TraceString(cstr, TraceLevel_Normal);
							return true;
						}
						m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
						k++;
					}
					if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
					{
						CString cstr = L"";
						cstr.Format(L"提示手牌超出最大值");
						CTraceService::TraceString(cstr, TraceLevel_Normal);
						return true;
					}
					++m_cbHintNum_Show;
				}
			}
			for (size_t i = 1; i < 3; i++)
			{
				if (m_cbCardIndex[wChairID][i] == j)
				{
					std::vector<BYTE> temp(m_cbCardIndex[wChairID][i], i);
					temp = FindCard(wChairID, temp);
					int k = 0;
					for (auto it : temp)
					{
						if (k >= HANDCARD_NUM_DD)
						{
							CString cstr = L"";
							cstr.Format(L"内存中手牌超出27张");
							CTraceService::TraceString(cstr, TraceLevel_Normal);
							return true;
						}
						m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
						k++;
					}
					if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
					{
						CString cstr = L"";
						cstr.Format(L"提示手牌超出最大值");
						CTraceService::TraceString(cstr, TraceLevel_Normal);
						return true;
					}
					++m_cbHintNum_Show;;
				}
				
			}
		}

		if (!m_Quankai && m_cbCardIndex[wChairID][14] + m_cbCardIndex[wChairID][15] == 2)
		{
			std::vector<BYTE> temp(m_cbCardIndex[wChairID][14],0x0e);
			temp.insert(temp.end(), m_cbCardIndex[wChairID][15], 0x0f);
			temp = FindCard(wChairID, temp);
			int k = 0;
			for (auto it : temp)
			{
				if (k >= HANDCARD_NUM_DD)
				{
					CString cstr = L"";
					cstr.Format(L"内存中手牌超出27张");
					CTraceService::TraceString(cstr, TraceLevel_Normal);
					return true;
				}
				m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
				k++;
			}
			if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
			{
				CString cstr = L"";
				cstr.Format(L"提示手牌超出最大值");
				CTraceService::TraceString(cstr, TraceLevel_Normal);
				return true;
			}
			++m_cbHintNum_Show;;
		}
		if (m_cbCardIndex[wChairID][14] + m_cbCardIndex[wChairID][15] >2)
		{
			std::vector<BYTE> temp(m_cbCardIndex[wChairID][14], 0x0e);
			temp.insert(temp.end(), m_cbCardIndex[wChairID][15], 0x0f);
			temp = FindCard(wChairID, temp);
			int k = 0;
			for (auto it : temp)
			{
				if (k >= HANDCARD_NUM_DD)
				{
					CString cstr = L"";
					cstr.Format(L"内存中手牌超出27张");
					CTraceService::TraceString(cstr, TraceLevel_Normal);
					return true;
				}
				m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
				k++;
			}
			if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
			{
				CString cstr = L"";
				cstr.Format(L"提示手牌超出最大值");
				CTraceService::TraceString(cstr, TraceLevel_Normal);
				return true;
			}
			++m_cbHintNum_Show;;
		}

	}
	

	return true;
}

void CTableFrameSinkOther::HintBomb_PLM(WORD wChairID, BYTE tmp)
{
	bool bIsTrue = false;

	//加上相同数目炸弹
	for (size_t i = 3; i < 14; i++)
	{
		if (m_cbCardIndex[wChairID][i] == tmp)
		{
			if (CardPoint(i) >(m_struOutCard.cbOutCardValue))
			{
				std::vector<BYTE> temp(tmp, i);
				temp = FindCard(wChairID, temp);
				int k = 0;
				for (auto it : temp)
				{
					m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
					k++;
				}
				++m_cbHintNum_Show;
				bIsTrue = true;
			}
		}
	}

	for (size_t i = 1; i < 3; i++)
	{
		if (m_cbCardIndex[wChairID][i] == tmp)
		{
			if (CardPoint(i) >(m_struOutCard.cbOutCardValue ))
			{
				std::vector<BYTE> temp(tmp, i);
				temp = FindCard(wChairID, temp);
				int k = 0;
				for (auto it : temp)
				{
					m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
					k++;
				}
				++m_cbHintNum_Show;
				bIsTrue = true;
			}
		}
	}

	//加上更大数量的炸弹
	for (size_t i = 3; i < 14; i++)
	{
		if (m_cbCardIndex[wChairID][i] > tmp)
		{
			std::vector<BYTE> temp(m_cbCardIndex[wChairID][i], i);//全部加上
			temp = FindCard(wChairID, temp);
			int k = 0;
			for (auto it : temp)
			{
				m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
				k++;
			}
			++m_cbHintNum_Show;
			bIsTrue = true;
		}
	}

	for (size_t i = 1; i < 3; i++)
	{
		if (m_cbCardIndex[wChairID][i] > tmp)
		{
			std::vector<BYTE> temp(m_cbCardIndex[wChairID][i], i);//全部加上
			temp = FindCard(wChairID, temp);
			int k = 0;
			for (auto it : temp)
			{
				m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
				k++;
			}
			++m_cbHintNum_Show;
			bIsTrue = true;
		}
	}

	if (!bIsTrue)
	{
		Bu_PLM(wChairID, tmp);
	}
}

void CTableFrameSinkOther::Bu_PLM(WORD wChairID, BYTE tmp)
{
	//补到刚好够就行

	bool bIsTrue = false;

	for (size_t i = 3; i < 14; i++)
	{
		std::vector<BYTE> t_vec{};
		t_vec.insert(t_vec.end(), m_cbCardIndex[wChairID][16], 0x51);
		t_vec.insert(t_vec.end(), m_cbCardIndex[wChairID][15], 0x4f);
		t_vec.insert(t_vec.end(), m_cbCardIndex[wChairID][14], 0x4e);
		
		int count = tmp - m_cbCardIndex[wChairID][i];
		if (t_vec.size() >= count && m_cbCardIndex[wChairID][i]>4)
		{
			for (size_t j = 1; j <= t_vec.size(); j++)
			{
				if ((m_cbCardIndex[wChairID][i] + j == tmp) && (CardPoint(i) >(m_struOutCard.cbOutCardValue)))
				{
					std::vector<BYTE> temp(m_cbCardIndex[wChairID][i], i);//全部加上
					temp.insert(temp.end(), t_vec.rbegin(), t_vec.rbegin() + j);
					temp = FindCard_PLM(wChairID, temp);
					int k = 0;
					for (auto it : temp)
					{
						m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
						k++;
					}
					++m_cbHintNum_Show;
					bIsTrue = true;
					break;			//直接跳过 去选下一张
				}

			}
		}
	}

	for (size_t i = 1; i < 3; i++)
	{
		std::vector<BYTE> t_vec{};
		t_vec.insert(t_vec.end(), m_cbCardIndex[wChairID][16], 0x51);
		t_vec.insert(t_vec.end(), m_cbCardIndex[wChairID][15], 0x4f);
		t_vec.insert(t_vec.end(), m_cbCardIndex[wChairID][14], 0x4e);

		int count = tmp - m_cbCardIndex[wChairID][i];
		if (t_vec.size() >= count && m_cbCardIndex[wChairID][i]>4)
		{
			for (size_t j = 1; j <= t_vec.size(); j++)
			{
				if ((m_cbCardIndex[wChairID][i] + j == tmp) && (CardPoint(i) >(m_struOutCard.cbOutCardValue )))
				{
					std::vector<BYTE> temp(m_cbCardIndex[wChairID][i], i);//全部加上
					temp.insert(temp.end(), t_vec.rbegin(), t_vec.rbegin() + j);
					temp = FindCard_PLM(wChairID, temp);
					int k = 0;
					for (auto it : temp)
					{
						m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
						k++;
					}
					++m_cbHintNum_Show;
					bIsTrue = true;
					break;			//直接跳过 去选下一张
				}
			}
		}
	}


	if (!bIsTrue)
	{
		for (size_t i = 3; i < 14; i++)
		{
			std::vector<BYTE> t_vec{};
			t_vec.insert(t_vec.end(), m_cbCardIndex[wChairID][16], 0x51);
			t_vec.insert(t_vec.end(), m_cbCardIndex[wChairID][15], 0x4f);
			t_vec.insert(t_vec.end(), m_cbCardIndex[wChairID][14], 0x4e);

			int count = tmp - m_cbCardIndex[wChairID][i];
			if (t_vec.size() >= count && m_cbCardIndex[wChairID][i]>4)
			{
				for (size_t j = 1; j <= t_vec.size(); j++)
				{
					if (m_cbCardIndex[wChairID][i] + j > tmp)
					{
						std::vector<BYTE> temp(m_cbCardIndex[wChairID][i], i);//全部加上
						temp.insert(temp.end(), t_vec.rbegin(), t_vec.rbegin() + j);
						temp = FindCard_PLM(wChairID, temp);
						int k = 0;
						for (auto it : temp)
						{
							m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
							k++;
						}
						++m_cbHintNum_Show;
						break;			//直接跳过 去选下一张
					}

				}
			}
		}

		for (size_t i = 1; i < 3; i++)
		{
			std::vector<BYTE> t_vec{};
			t_vec.insert(t_vec.end(), m_cbCardIndex[wChairID][16], 0x51);
			t_vec.insert(t_vec.end(), m_cbCardIndex[wChairID][15], 0x4f);
			t_vec.insert(t_vec.end(), m_cbCardIndex[wChairID][14], 0x4e);

			int count = tmp - m_cbCardIndex[wChairID][i];
			if (t_vec.size() >= count && m_cbCardIndex[wChairID][i]>4)
			{
				for (size_t j = 1; j <= t_vec.size(); j++)
				{
					if (m_cbCardIndex[wChairID][i] + j> tmp)
					{
						std::vector<BYTE> temp(m_cbCardIndex[wChairID][i], i);//全部加上
						temp.insert(temp.end(), t_vec.rbegin(), t_vec.rbegin() + j);
						temp = FindCard_PLM(wChairID, temp);
						int k = 0;
						for (auto it : temp)
						{
							m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
							k++;
						}
						++m_cbHintNum_Show;
						break;			//直接跳过 去选下一张
					}
				}
			}
		}
	}
	
}

std::vector<BYTE> CTableFrameSinkOther::FindCard_PLM(WORD wChairID, std::vector<BYTE>& Value)
{
	int size = sizeof(m_cbCardData[wChairID]) / sizeof(m_cbCardData[wChairID][0]);
	std::vector<BYTE> tempCard(m_cbCardData[wChairID], m_cbCardData[wChairID] + size);
	size = Value.size();
	std::vector<BYTE> red{};
	for (size_t i = 0; i < size; i++)
	{
		for (auto& it : tempCard)
		{
			if ((it & 0x0f) == Value[i])
			{
				red.push_back(it);
				it = 0;
				break;
			}
			if (it == 0x4e && it == Value[i])
			{
				red.push_back(it);
				it = 0;
				break;
			}
			if (it == 0x4f && it == Value[i])
			{
				red.push_back(it);
				it = 0;
				break;
			}
			if (it == 0x51 && it == Value[i])
			{
				red.push_back(it);
				it = 0;
				break;
			}
		}
	}

	return red;
}

void CTableFrameSinkOther::HintSignle_There_PLM(WORD wChairID, BYTE tmp)
{
	for (size_t i = 3; i < 14; i++)
	{
		if (CardPoint(i) >(m_struOutCard.cbOutCardValue) && m_cbCardIndex[wChairID][i] == tmp)
		{
			//不拆炸弹
			if (m_cbCardIndex[wChairID][i] > 3){ continue; }

			//提示真值
			std::vector<BYTE> temp(tmp, i);
			temp = FindCard(wChairID, temp);

			int k = 0;
			for (auto it : temp)
			{
				if (k >= HANDCARD_NUM_DD)
				{
					CString cstr = L"";
					cstr.Format(L"内存中手牌超出27张");
					CTraceService::TraceString(cstr, TraceLevel_Normal);
					return;
				}
				m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
				k++;
			}

			//找另外两张
			if (m_CardDataNum[wChairID] == 3)
			{
				if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
				{
					CString cstr = L"";
					cstr.Format(L"提示手牌超出最大值");
					CTraceService::TraceString(cstr, TraceLevel_Normal);
					return;
				}
				++m_cbHintNum_Show;
				
			}
			else if (m_CardDataNum[wChairID] == 4)
			{
				for (size_t j = 1; j < 16; j++)
				{
					if (m_cbCardIndex[wChairID][j]==1)
					{
						std::vector<BYTE> temp(1, j);
						temp = FindCard(wChairID, temp);

						for (auto it : temp)
						{
							if (k >= HANDCARD_NUM_DD)
							{
								CString cstr = L"";
								cstr.Format(L"内存中手牌超出27张");
								CTraceService::TraceString(cstr, TraceLevel_Normal);
								return;
							}
							m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
							k++;
						}
					}
				}
				if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
				{
					CString cstr = L"";
					cstr.Format(L"提示手牌超出最大值");
					CTraceService::TraceString(cstr, TraceLevel_Normal);
					return;
				}
				++m_cbHintNum_Show;
			}
			else
			{
				int twonum = 2;
				for (size_t num = 1; num < 4; num++)
				{
					for (size_t j = 3; j < 14; j++)
					{
						if (twonum && m_cbCardIndex[wChairID][j] == num)
						{
							if (j == i){ continue; }

							std::vector<BYTE> temp0;
							if (num>1)
							{
								temp0.insert(temp0.end(), twonum, j);
								twonum =0;
							}
							else
							{
								temp0.insert(temp0.end(), 1, j);
								twonum--;
							}
							temp = FindCard(wChairID, temp0);

							for (auto it : temp)
							{
								if (k >= HANDCARD_NUM_DD)
								{
									CString cstr = L"";
									cstr.Format(L"内存中手牌超出27张");
									CTraceService::TraceString(cstr, TraceLevel_Normal);
									return;
								}
								m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
								k++;
							}
						}
					}

					for (size_t j = 1; j < 3; j++)
					{
						if (twonum && m_cbCardIndex[wChairID][j] == num)
						{
							if (j == i){ continue; }

							std::vector<BYTE> temp0;
							if (num>1)
							{
								temp0.insert(temp0.end(), twonum, j);
								twonum = 0;
							}
							else
							{
								temp0.insert(temp0.end(), 1, j);
								twonum--;
							}
							temp = FindCard(wChairID, temp0);

							for (auto it : temp)
							{
								if (k >= HANDCARD_NUM_DD)
								{
									CString cstr = L"";
									cstr.Format(L"内存中手牌超出27张");
									CTraceService::TraceString(cstr, TraceLevel_Normal);
									return;
								}
								m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
								k++;
							}
						}
					}

					//王直接不提示了
					/*for (size_t j = 14; j < 16; j++)
					{
						if (twonum && m_cbCardIndex[wChairID][j] == num && (m_cbCardIndex[wChairID][j]<2 || (m_cbCardIndex[wChairID][14] + m_cbCardIndex[wChairID][15]<2)))
						{
							if (j == i){ continue; }  

							std::vector<BYTE> temp0;
							if (num>1)
							{
								temp0.insert(temp0.end(), twonum, j);
								twonum = 0;;
							}
							else
							{
								temp0.insert(temp0.end(), 1, j);
								twonum--;
							}
							temp = FindCard(wChairID, temp0);

							for (auto it : temp)
							{
								m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
								k++;
							}
						}
					}*/

				}
				if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
				{
					CString cstr = L"";
					cstr.Format(L"提示手牌超出最大值");
					CTraceService::TraceString(cstr, TraceLevel_Normal);
					return;
				}
				++m_cbHintNum_Show;
			}
		}
	}

	for (size_t i = 1; i < 3; i++)
	{
		if (CardPoint(i) >(m_struOutCard.cbOutCardValue) && m_cbCardIndex[wChairID][i] == tmp)
		{
			//不拆炸弹
			if (m_cbCardIndex[wChairID][i] > 3){ continue; }

			//提示真值
			std::vector<BYTE> temp(tmp, i);
			temp = FindCard(wChairID, temp);

			int k = 0;
			for (auto it : temp)
			{
				if (k >= HANDCARD_NUM_DD)
				{
					CString cstr = L"";
					cstr.Format(L"内存中手牌超出27张");
					CTraceService::TraceString(cstr, TraceLevel_Normal);
					return;
				}
				m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
				k++;
			}

			//找另外两张
			if (m_CardDataNum[wChairID] == 3)
			{
				if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
				{
					CString cstr = L"";
					cstr.Format(L"提示手牌超出最大值");
					CTraceService::TraceString(cstr, TraceLevel_Normal);
					return;
				}
				++m_cbHintNum_Show;

			}
			else if (m_CardDataNum[wChairID] == 4)
			{
				for (size_t j = 1; j < 16; j++)
				{
					if (m_cbCardIndex[wChairID][j] == 1)
					{
						std::vector<BYTE> temp(1, j);
						temp = FindCard(wChairID, temp);

						for (auto it : temp)
						{
							if (k >= HANDCARD_NUM_DD)
							{
								CString cstr = L"";
								cstr.Format(L"内存中手牌超出27张");
								CTraceService::TraceString(cstr, TraceLevel_Normal);
								return;
							}
							m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
							k++;
						}
					}
				}
				if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
				{
					CString cstr = L"";
					cstr.Format(L"提示手牌超出最大值");
					CTraceService::TraceString(cstr, TraceLevel_Normal);
					return;
				}
				++m_cbHintNum_Show;
			}
			else
			{
				int twonum = 2;
				for (size_t num = 1; num < 4; num++)
				{
					for (size_t j = 3; j < 14; j++)
					{
						if (twonum && m_cbCardIndex[wChairID][j] == num)
						{
							if (j == i){ continue; }

							std::vector<BYTE> temp0;
							if (num>1)
							{
								temp0.insert(temp0.end(), twonum, j);
								twonum = 0;
							}
							else
							{
								temp0.insert(temp0.end(), 1, j);
								twonum--;
							}
							temp = FindCard(wChairID, temp0);

							for (auto it : temp)
							{
								if (k >= HANDCARD_NUM_DD)
								{
									CString cstr = L"";
									cstr.Format(L"内存中手牌超出27张");
									CTraceService::TraceString(cstr, TraceLevel_Normal);
									return;
								}
								m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
								k++;
							}
						}
					}

					for (size_t j = 1; j < 3; j++)
					{
						if (twonum && m_cbCardIndex[wChairID][j] == num)
						{
							if (j == i){ continue; }

							std::vector<BYTE> temp0;
							if (num>1)
							{
								temp0.insert(temp0.end(), twonum, j);
								twonum = 0;
							}
							else
							{
								temp0.insert(temp0.end(), 1, j);
								twonum--;
							}
							temp = FindCard(wChairID, temp0);

							for (auto it : temp)
							{
								if (k >= HANDCARD_NUM_DD)
								{
									CString cstr = L"";
									cstr.Format(L"内存中手牌超出27张");
									CTraceService::TraceString(cstr, TraceLevel_Normal);
									return;
								}
								m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
								k++;
							}
						}
					}

					for (size_t j = 14; j < 16; j++)
					{
						if (twonum && m_cbCardIndex[wChairID][j] == num && (m_cbCardIndex[wChairID][j]<2 || (m_cbCardIndex[wChairID][14] + m_cbCardIndex[wChairID][15]<2)))
						{
							if (j == i){ continue; }

							std::vector<BYTE> temp0;
							if (num>1)
							{     
								temp0.insert(temp0.end(), twonum, j);
								twonum = 0;
							}
							else
							{
								temp0.insert(temp0.end(), 1, j);
								twonum--;
							}
							temp = FindCard(wChairID, temp0);

							for (auto it : temp)
							{
								if (k >= HANDCARD_NUM_DD)
								{
									CString cstr = L"";
									cstr.Format(L"内存中手牌超出27张");
									CTraceService::TraceString(cstr, TraceLevel_Normal);
									return;
								}
								m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
								k++;
							}
						}
					}

				}
				if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
				{
					CString cstr = L"";
					cstr.Format(L"提示手牌超出最大值");
					CTraceService::TraceString(cstr, TraceLevel_Normal);
					return;
				}
				++m_cbHintNum_Show;
			}
		}
		 
	}
}

void CTableFrameSinkOther::HintSignleStraight_There_PLM(WORD wChairID, BYTE tmp)
{
	int size = sizeof(m_struOutCard.cbOutCardData) / sizeof(m_struOutCard.cbOutCardData[0]);
	std::vector<BYTE> t_vec(m_struOutCard.cbOutCardData, m_struOutCard.cbOutCardData + size);

	for (auto &it : t_vec)
	{
		it &= 0x0f;
	}

	int counts[256] = { 0 };
	for (BYTE value : t_vec)
	{
		counts[value]++;
	}

	size_t write_idx = 0;
	for (BYTE value : t_vec)
	{
		if (counts[value] > 2)
		{
			t_vec[write_idx++] = value;
		}
	}

	t_vec.resize(write_idx);	//飞机中三张牌的数目


	//提示真值的算法
	bool bIsOk = false;
	std::vector<BYTE> temp{};
	for (BYTE i = 3; i < 14; i++)
	{
		if (i == 2)break;
		if (CardPoint(i)>(CardPoint(m_struOutCard.cbOutCardValue )) && m_cbCardIndex[wChairID][i] >= tmp)
		{
			if (m_cbCardIndex[wChairID][i] > 3){ continue; }

			bIsOk = true;
			temp.insert(temp.end(), tmp, i);
			for (BYTE j = 1; j <t_vec.size() / tmp; j++)
			{
				BYTE n = i;
				if (i == 1){ n += 13; }

				if ((m_cbCardIndex[wChairID][n - j] < tmp) || (n - j == 2) || (n - j<0) || m_cbCardIndex[wChairID][n - j] >3)
				{
					bIsOk = false;
					temp.clear();
					break;
				}
				temp.insert(temp.end(), tmp, (n - j));
			}
		}

		if (bIsOk)
		{
			//补齐剩下的数目
			if (m_CardDataNum[wChairID] == t_vec.size())
			{
				temp = FindCard(wChairID, temp);
				int k = 0;
				for (auto it : temp)
				{
					if (k >= HANDCARD_NUM_DD)
					{
						CString cstr = L"";
						cstr.Format(L"内存中手牌超出27张");
						CTraceService::TraceString(cstr, TraceLevel_Normal);
						return;
					}
					m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
					k++;
				}

				if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
				{
					CString cstr = L"";
					cstr.Format(L"提示手牌超出最大值");
					CTraceService::TraceString(cstr, TraceLevel_Normal);
					return;
				}
				++m_cbHintNum_Show;
				temp.clear();
			}
			else if (m_CardDataNum[wChairID] > t_vec.size() && m_CardDataNum[wChairID] <t_vec.size() + t_vec.size() / 3 * 2)
			{
				for (size_t j = 1; j < 16; j++)
				{
					if (m_cbCardIndex[wChairID][j] == 1)
					{
						std::vector<BYTE> temp0(1, j);
						temp0 = FindCard(wChairID, temp);
						temp.insert(temp.end(), temp0.begin(), temp0.end());
						int k = 0;
						for (auto it : temp)
						{
							if (k >= HANDCARD_NUM_DD)
							{
								CString cstr = L"";
								cstr.Format(L"内存中手牌超出27张");
								CTraceService::TraceString(cstr, TraceLevel_Normal);
								return;
							}
							m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
							k++;
						}
					}
				}
				if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
				{
					CString cstr = L"";
					cstr.Format(L"提示手牌超出最大值");
					CTraceService::TraceString(cstr, TraceLevel_Normal);
					return;
				}
				++m_cbHintNum_Show;
				temp.clear();
			}
			else
			{
				int twonum = t_vec.size() / 3 * 2;
				int tag = 0;
				for (size_t num = 1; num < 4; num++)
				{
					for (size_t j = 3; j < 14; j++)
					{
						if (twonum && m_cbCardIndex[wChairID][j] == num)
						{
							std::vector<BYTE> temp0;
							if (j == i){ continue; }
							if (twonum >= num)
							{
								temp0.insert(temp0.end(), num, j);
								twonum -= num;
							}
							else
							{
								temp0.insert(temp0.end(), twonum, j);
								twonum = 0;;
							}
							temp0 = FindCard(wChairID, temp);
							temp.insert(temp.end(), temp0.begin(), temp0.end());
							int k = 0;
							for (auto it : temp)
							{
								if (k >= HANDCARD_NUM_DD)
								{
									CString cstr = L"";
									cstr.Format(L"内存中手牌超出27张");
									CTraceService::TraceString(cstr, TraceLevel_Normal);
									return;
								}
								m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
								k++;
							}
						}
					}

					for (size_t j = 1; j < 3; j++)
					{
						if (twonum && m_cbCardIndex[wChairID][j] == num)
						{
							std::vector<BYTE> temp0;
							if (j == i){ continue; }
							if (twonum >= num)
							{
								temp0.insert(temp0.end(), num, j);
								twonum -= num;
							}
							else
							{
								temp0.insert(temp0.end(), twonum, j);
								twonum = 0;;
							}
							temp0 = FindCard(wChairID, temp);
							temp.insert(temp.end(), temp0.begin(), temp0.end());
							int k = 0;
							for (auto it : temp)
							{
								if (k >= HANDCARD_NUM_DD)
								{
									CString cstr = L"";
									cstr.Format(L"内存中手牌超出27张");
									CTraceService::TraceString(cstr, TraceLevel_Normal);
									return;
								}
								m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
								k++;
							}
						}
					}

					for (size_t j = 14; j < 16; j++)
					{
						if (twonum && m_cbCardIndex[wChairID][j] == num)
						{
							std::vector<BYTE> temp0;
							if (j == i){ continue; }
							if (twonum >= num)
							{
								temp0.insert(temp0.end(), num, j);
								twonum -= num;
							}
							else
							{
								temp0.insert(temp0.end(), twonum, j);
								twonum = 0;;
							}
							temp0 = FindCard(wChairID, temp);
							temp.insert(temp.end(), temp0.begin(), temp0.end());
							int k = 0;
							for (auto it : temp)
							{
								if (k >= HANDCARD_NUM_DD)
								{
									CString cstr = L"";
									cstr.Format(L"内存中手牌超出27张");
									CTraceService::TraceString(cstr, TraceLevel_Normal);
									return;
								}
								m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
								k++;
							}
						}
					}
				}
				if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
				{
					CString cstr = L"";
					cstr.Format(L"提示手牌超出最大值");
					CTraceService::TraceString(cstr, TraceLevel_Normal);
					return;
				}
				++m_cbHintNum_Show;
				temp.clear();
			}
			//====================================
			/*temp = FindCard(wChairID, temp);
			int k = 0;
			for (auto it : temp)
			{
				m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
				k++;
			}
			++m_cbHintNum_Show;
			temp.clear();*/
			//=========================
		}
		if (i == 13){ i = 0; }
		if (i == 2){ break; }
	}
}

void CTableFrameSinkOther::HintBomb_DD(WORD wChairID, BYTE tmp)
{
	if (m_struOutCard.cbOutCardType == CARD_TYPE_BOMB)
	{
		for (size_t i = 3; i < 14; i++)
		{
			if (m_cbCardIndex[wChairID][i]>m_struOutCard.cbOutCardCount ||
				(m_cbCardIndex[wChairID][i] == m_struOutCard.cbOutCardCount && CardPoint(i) > CardPoint(m_struOutCard.cbOutCardData[0]&0x0f)))
			{
				std::vector<BYTE> temp(m_cbCardIndex[wChairID][i], i);
				temp = FindCard(wChairID, temp);

				int k = 0;
				for (auto it : temp)
				{
					if (k >= HANDCARD_NUM_DD)
					{
						CString cstr = L"";
						cstr.Format(L"内存中手牌超出27张");
						CTraceService::TraceString(cstr, TraceLevel_Normal);
						return;
					}
					m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
					k++;
				}
				if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
				{
					CString cstr = L"";
					cstr.Format(L"提示手牌超出最大值");
					CTraceService::TraceString(cstr, TraceLevel_Normal);
					return;
				}
				++m_cbHintNum_Show;
			}
		}
		for (size_t i = 1; i < 3; i++)
		{
			if (m_cbCardIndex[wChairID][i]>m_struOutCard.cbOutCardCount ||
				(m_cbCardIndex[wChairID][i] == m_struOutCard.cbOutCardCount && CardPoint(i) >CardPoint(m_struOutCard.cbOutCardData[0]&0x0f)))
			{
				std::vector<BYTE> temp(m_cbCardIndex[wChairID][i], i);
				temp = FindCard(wChairID, temp);

				int k = 0;
				for (auto it : temp)
				{
					if (k >= HANDCARD_NUM_DD)
					{
						CString cstr = L"";
						cstr.Format(L"内存中手牌超出27张");
						CTraceService::TraceString(cstr, TraceLevel_Normal);
						return;
					}
					m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
					k++;
				}
				if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
				{
					CString cstr = L"";
					cstr.Format(L"提示手牌超出最大值");
					CTraceService::TraceString(cstr, TraceLevel_Normal);
					return;
				}
				++m_cbHintNum_Show;
			}
		}
	}
	else if (m_struOutCard.cbOutCardType == CARD_TYPE_510K)
	{
		if (m_struOutCard.cbOutCardCount == 3)
		{
			for (size_t i = 3; i < 14; i++)
			{
				if (m_cbCardIndex[wChairID][i] > 3)
				{
					std::vector<BYTE> temp(m_cbCardIndex[wChairID][i], i);
					temp = FindCard(wChairID, temp);

					int k = 0;
					for (auto it : temp)
					{
						if (k >= HANDCARD_NUM_DD)
						{
							CString cstr = L"";
							cstr.Format(L"内存中手牌超出27张");
							CTraceService::TraceString(cstr, TraceLevel_Normal);
							return;
						}
						m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
						k++;
					}
					if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
					{
						CString cstr = L"";
						cstr.Format(L"提示手牌超出最大值");
						CTraceService::TraceString(cstr, TraceLevel_Normal);
						return;
					}
					++m_cbHintNum_Show;
				}
			}

			for (size_t i = 1; i < 3; i++)
			{
				if (m_cbCardIndex[wChairID][i] > 3)
				{
					std::vector<BYTE> temp(m_cbCardIndex[wChairID][i], i);
					temp = FindCard(wChairID, temp);

					int k = 0;
					for (auto it : temp)
					{
						if (k >= HANDCARD_NUM_DD)
						{
							CString cstr = L"";
							cstr.Format(L"内存中手牌超出27张");
							CTraceService::TraceString(cstr, TraceLevel_Normal);
							return;
						}
						m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
						k++;
					}
					if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
					{
						CString cstr = L"";
						cstr.Format(L"提示手牌超出最大值");
						CTraceService::TraceString(cstr, TraceLevel_Normal);
						return;
					}
					++m_cbHintNum_Show;
				}
			}
		}

		if (m_struOutCard.cbOutCardCount == 9)
		{
			for (size_t i = 3; i < 14; i++)
			{
				if (m_cbCardIndex[wChairID][i] > 6)
				{
					std::vector<BYTE> temp(m_cbCardIndex[wChairID][i], i);
					temp = FindCard(wChairID, temp);

					int k = 0;
					for (auto it : temp)
					{
						if (k >= HANDCARD_NUM_DD)
						{
							CString cstr = L"";
							cstr.Format(L"内存中手牌超出27张");
							CTraceService::TraceString(cstr, TraceLevel_Normal);
							return;
						}
						m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
						k++;
					}
					if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
					{
						CString cstr = L"";
						cstr.Format(L"提示手牌超出最大值");
						CTraceService::TraceString(cstr, TraceLevel_Normal);
						return;
					}
					++m_cbHintNum_Show;
				}
			}

			for (size_t i = 1; i < 3; i++)
			{
				if (m_cbCardIndex[wChairID][i] > 6)
				{
					std::vector<BYTE> temp(m_cbCardIndex[wChairID][i], i);
					temp = FindCard(wChairID, temp);

					int k = 0;
					for (auto it : temp)
					{
						if (k >= HANDCARD_NUM_DD)
						{
							CString cstr = L"";
							cstr.Format(L"内存中手牌超出27张");
							CTraceService::TraceString(cstr, TraceLevel_Normal);
							return;
						}
						m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
						k++;
					}
					if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
					{
						CString cstr = L"";
						cstr.Format(L"提示手牌超出最大值");
						CTraceService::TraceString(cstr, TraceLevel_Normal);
						return;
					}
					++m_cbHintNum_Show;
				}
			}
		}

	}
	else if (m_struOutCard.cbOutCardType == CARD_TYPE_BOMBKING)
	{
		if (m_struOutCard.cbOutCardCount == 2)
		{
			for (size_t i = 3; i < 14; i++)
			{
				if (m_cbCardIndex[wChairID][i]>4)
				{
					std::vector<BYTE> temp(m_cbCardIndex[wChairID][i], i);
					temp = FindCard(wChairID, temp);

					int k = 0;
					for (auto it : temp)
					{
						if (k >= HANDCARD_NUM_DD)
						{
							CString cstr = L"";
							cstr.Format(L"内存中手牌超出27张");
							CTraceService::TraceString(cstr, TraceLevel_Normal);
							return;
						}
						m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
						k++;
					}
					if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
					{
						CString cstr = L"";
						cstr.Format(L"提示手牌超出最大值");
						CTraceService::TraceString(cstr, TraceLevel_Normal);
						return;
					}
					++m_cbHintNum_Show;
				}
			}
			for (size_t i = 1; i < 3; i++)
			{
				if (m_cbCardIndex[wChairID][i]>4)
				{
					std::vector<BYTE> temp(m_cbCardIndex[wChairID][i], i);
					temp = FindCard(wChairID, temp);

					int k = 0;
					for (auto it : temp)
					{
						if (k >= HANDCARD_NUM_DD)
						{
							CString cstr = L"";
							cstr.Format(L"内存中手牌超出27张");
							CTraceService::TraceString(cstr, TraceLevel_Normal);
							return;
						}
						m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
						k++;
					}
					if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
					{
						CString cstr = L"";
						cstr.Format(L"提示手牌超出最大值");
						CTraceService::TraceString(cstr, TraceLevel_Normal);
						return;
					}
					++m_cbHintNum_Show;
				}
			}
		}

		if (m_struOutCard.cbOutCardCount == 3)
		{
			for (size_t i = 3; i < 14; i++)
			{
				if (m_cbCardIndex[wChairID][i]>6)
				{
					std::vector<BYTE> temp(m_cbCardIndex[wChairID][i], i);
					temp = FindCard(wChairID, temp);

					int k = 0;
					for (auto it : temp)
					{
						if (k >= HANDCARD_NUM_DD)
						{
							CString cstr = L"";
							cstr.Format(L"内存中手牌超出27张");
							CTraceService::TraceString(cstr, TraceLevel_Normal);
							return;
						}
						m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
						k++;
					}
					if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
					{
						CString cstr = L"";
						cstr.Format(L"提示手牌超出最大值");
						CTraceService::TraceString(cstr, TraceLevel_Normal);
						return;
					}
					++m_cbHintNum_Show;
				}
			}
			for (size_t i = 1; i < 3; i++)
			{
				if (m_cbCardIndex[wChairID][i]>6)
				{
					std::vector<BYTE> temp(m_cbCardIndex[wChairID][i], i);
					temp = FindCard(wChairID, temp);

					int k = 0;
					for (auto it : temp)
					{
						if (k >= HANDCARD_NUM_DD)
						{
							CString cstr = L"";
							cstr.Format(L"内存中手牌超出27张");
							CTraceService::TraceString(cstr, TraceLevel_Normal);
							return;
						}
						m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
						k++;
					}
					if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
					{
						CString cstr = L"";
						cstr.Format(L"提示手牌超出最大值");
						CTraceService::TraceString(cstr, TraceLevel_Normal);
						return;
					}
					++m_cbHintNum_Show;
				}
			}
		}
	}
	else
	{
		for (size_t i = 3; i <14; i++)
		{
			if (m_cbCardIndex[wChairID][i]>3)
			{
				std::vector<BYTE> temp(m_cbCardIndex[wChairID][i], i);
				temp = FindCard(wChairID, temp);

				int k = 0;
				for (auto it : temp)
				{
					if (k >= HANDCARD_NUM_DD)
					{
						CString cstr = L"";
						cstr.Format(L"内存中手牌超出27张");
						CTraceService::TraceString(cstr, TraceLevel_Normal);
						return;
					}
					m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
					k++;
				}
				if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
				{
					CString cstr = L"";
					cstr.Format(L"提示手牌超出最大值");
					CTraceService::TraceString(cstr, TraceLevel_Normal);
					return;
				}
				++m_cbHintNum_Show;
			}
		}
		for (size_t i = 1; i <3; i++)
		{
			if (m_cbCardIndex[wChairID][i]>3)
			{
				std::vector<BYTE> temp(m_cbCardIndex[wChairID][i], i);
				temp = FindCard(wChairID, temp);

				int k = 0;
				for (auto it : temp)
				{
					if (k >= HANDCARD_NUM_DD)
					{
						CString cstr = L"";
						cstr.Format(L"内存中手牌超出27张");
						CTraceService::TraceString(cstr, TraceLevel_Normal);
						return;
					}
					m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
					k++;
				}
				if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
				{
					CString cstr = L"";
					cstr.Format(L"提示手牌超出最大值");
					CTraceService::TraceString(cstr, TraceLevel_Normal);
					return;
				}
				++m_cbHintNum_Show;
			}
		}
	}
}

void CTableFrameSinkOther::FindCols510k(WORD wChairID, int colos)
{
	bool is_5 = false;
	bool is_10 = false;
	bool is_k = false;
	
	std::vector<BYTE> temp{};
	for (size_t i = 0; i < 27; i++)
	{
		if ((m_cbCardData[wChairID][i] & 0x0f) == 5 && !is_5 &&m_cbCardData[wChairID][i] & 0xf0 == colos)
		{
			is_5 = true;
			temp.push_back(m_cbCardData[wChairID][i]);
		}
		if ((m_cbCardData[wChairID][i] & 0x0f) == 10 && !is_10 &&m_cbCardData[wChairID][i] & 0xf0 == colos)
		{
			is_10 = true;
			temp.push_back(m_cbCardData[wChairID][i]);
		}
		if ((m_cbCardData[wChairID][i] & 0x0f) == 13 && !is_k &&m_cbCardData[wChairID][i] & 0xf0 == colos)
		{
			is_k = true;
			temp.push_back(m_cbCardData[wChairID][i]);
		}
	}

	temp = FindCard(wChairID, temp);
	int k = 0;
	for (auto it : temp)
	{
		m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
		k++;
	}
	++m_cbHintNum_Show;
}

void CTableFrameSinkOther::HintBomb_510K(WORD wChairID, BYTE tmp)
{
	if (m_struOutCard.cbOutCardType == CARD_TYPE_BOMB)
	{
		//提示最大的510k炸弹
		if (m_cbCardIndex[wChairID][5] > 0 && m_cbCardIndex[wChairID][10] > 0 && m_cbCardIndex[wChairID][13] > 0)
		{
			int num = min(min(m_cbCardIndex[wChairID][5], m_cbCardIndex[wChairID][10]), m_cbCardIndex[wChairID][13]);

			if (m_struOutCard.cbOutCardCount == 4 && num>2||
				m_struOutCard.cbOutCardCount == 5 && num>2||
				m_struOutCard.cbOutCardCount == 6 && num>2||
				m_struOutCard.cbOutCardCount == 7 && num>3||
				m_struOutCard.cbOutCardCount == 8 && num>3)
			{

				std::vector<BYTE> temp(num, 5);
				temp.insert(temp.end(), num, 10);
				temp.insert(temp.end(), num, 0x0d);
				temp = FindCard(wChairID, temp);

				int k = 0;
				for (auto it : temp)
				{
					if (k >= HANDCARD_NUM_DD)
					{
						CString cstr = L"";
						cstr.Format(L"内存中手牌超出27张");
						CTraceService::TraceString(cstr, TraceLevel_Normal);
						return;
					}
					m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
					k++;
				}
				if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
				{
					CString cstr = L"";
					cstr.Format(L"提示手牌超出最大值");
					CTraceService::TraceString(cstr, TraceLevel_Normal);
					return;
				}
				++m_cbHintNum_Show;
			}
		}

	}
	else if (m_struOutCard.cbOutCardType == CARD_TYPE_510K)
	{
		//提示最大的510k炸弹
		if (m_cbCardIndex[wChairID][5] > 0 && m_cbCardIndex[wChairID][10] > 0 && m_cbCardIndex[wChairID][13] > 0)
		{
			int num = min(min(m_cbCardIndex[wChairID][5], m_cbCardIndex[wChairID][10]), m_cbCardIndex[wChairID][13]);
			if (m_struOutCard.cbOutCardCount == 3)//单独判断一下三张510k是否同花色
			{
				if (!((m_struOutCard.cbOutCardData[0] & 0xf0) == (m_struOutCard.cbOutCardData[1] & 0xf0)
					&& (m_struOutCard.cbOutCardData[1] & 0xf0) == (m_struOutCard.cbOutCardData[2] & 0xf0)))//三张牌不是同花色的
				{
					bool IsClosFK = false;
					bool IsClosHT = false;
					bool IsClosMH = false;
					bool IsClosTX = false;

					if (TempMap[wChairID][5].FK != 0 && TempMap[wChairID][10].FK != 0 && TempMap[wChairID][13].FK != 0){IsClosFK = true; }
					if (TempMap[wChairID][5].HT != 0 && TempMap[wChairID][10].HT != 0 && TempMap[wChairID][13].HT != 0){IsClosHT = true; }
					if (TempMap[wChairID][5].MH != 0 && TempMap[wChairID][10].MH != 0 && TempMap[wChairID][13].MH != 0){IsClosMH = true; }
					if (TempMap[wChairID][5].TX != 0 && TempMap[wChairID][10].TX != 0 && TempMap[wChairID][13].TX != 0){IsClosTX = true; }

					if (IsClosFK){FindCols510k(wChairID,0x30);}
					if (IsClosHT){FindCols510k(wChairID, 0x00);}
					if (IsClosMH){FindCols510k(wChairID, 0x20);}
					if (IsClosTX){FindCols510k(wChairID, 0x10);}
				}
			}

			if (num>m_struOutCard.cbOutCardCount/3)
			{

				std::vector<BYTE> temp(num, 5);
				temp.insert(temp.end(), num, 10);
				temp.insert(temp.end(), num, 0x0d);
				temp = FindCard(wChairID, temp);

				int k = 0;
				for (auto it : temp)
				{
					if (k >= HANDCARD_NUM_DD)
					{
						CString cstr = L"";
						cstr.Format(L"内存中手牌超出27张");
						CTraceService::TraceString(cstr, TraceLevel_Normal);
						return;
					}
					m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
					k++;
				}
				if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
				{
					CString cstr = L"";
					cstr.Format(L"提示手牌超出最大值");
					CTraceService::TraceString(cstr, TraceLevel_Normal);
					return;
				}
				++m_cbHintNum_Show;
			}

		}

	}       
	else if (m_struOutCard.cbOutCardType == CARD_TYPE_BOMBKING)
	{
		if (m_cbCardIndex[wChairID][5] > 0 && m_cbCardIndex[wChairID][10] > 0 && m_cbCardIndex[wChairID][13] > 0)
		{
			int num = min(min(m_cbCardIndex[wChairID][5], m_cbCardIndex[wChairID][10]), m_cbCardIndex[wChairID][13]);
			if (m_struOutCard.cbOutCardCount == 2 && num>2)
			{

				std::vector<BYTE> temp(num, 5);
				temp.insert(temp.end(), num, 10);
				temp.insert(temp.end(), num, 0x0d);
				temp = FindCard(wChairID, temp);

				int k = 0;
				for (auto it : temp)
				{
					if (k >= HANDCARD_NUM_DD)
					{
						CString cstr = L"";
						cstr.Format(L"内存中手牌超出27张");
						CTraceService::TraceString(cstr, TraceLevel_Normal);
						return;
					}
					m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
					k++;
				}
				if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
				{
					CString cstr = L"";
					cstr.Format(L"提示手牌超出最大值");
					CTraceService::TraceString(cstr, TraceLevel_Normal);
					return;
				}
				++m_cbHintNum_Show;
			}
			else if (m_struOutCard.cbOutCardCount == 3&& num>3)
			{

				std::vector<BYTE> temp(num, 5);
				temp.insert(temp.end(), num, 10);
				temp.insert(temp.end(), num, 0x0d);
				temp = FindCard(wChairID, temp);

				int k = 0;
				for (auto it : temp)
				{
					if (k >= HANDCARD_NUM_DD)
					{
						CString cstr = L"";
						cstr.Format(L"内存中手牌超出27张");
						CTraceService::TraceString(cstr, TraceLevel_Normal);
						return;
					}
					m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
					k++;
				}
				if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
				{
					CString cstr = L"";
					cstr.Format(L"提示手牌超出最大值");
					CTraceService::TraceString(cstr, TraceLevel_Normal);
					return;
				}
				++m_cbHintNum_Show;
			}
			else if (m_struOutCard.cbOutCardCount == 4 && num>4)
			{

				std::vector<BYTE> temp(num, 5);
				temp.insert(temp.end(), num, 10);
				temp.insert(temp.end(), num, 0x0d);
				temp = FindCard(wChairID, temp);

				int k = 0;
				for (auto it : temp)
				{
					if (k >= HANDCARD_NUM_DD)
					{
						CString cstr = L"";
						cstr.Format(L"内存中手牌超出27张");
						CTraceService::TraceString(cstr, TraceLevel_Normal);
						return;
					}
					m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
					k++;
				}
				if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
				{
					CString cstr = L"";
					cstr.Format(L"提示手牌超出最大值");
					CTraceService::TraceString(cstr, TraceLevel_Normal);
					return;
				}

				++m_cbHintNum_Show;
			}
		}
	}
	else
	{
		//提示最大的510k炸弹
		if (m_cbCardIndex[wChairID][5] > 0 && m_cbCardIndex[wChairID][10] > 0 && m_cbCardIndex[wChairID][13] > 0)
		{
			int num = min(min(m_cbCardIndex[wChairID][5], m_cbCardIndex[wChairID][10]), m_cbCardIndex[wChairID][13]);

			std::vector<BYTE> temp(num,5);
			temp.insert(temp.end(), num,10 );
			temp.insert(temp.end(),num,0x0d);
			temp = FindCard(wChairID, temp);

			int k = 0;
			for (auto it : temp)
			{
				if (k >= HANDCARD_NUM_DD)
				{
					CString cstr = L"";
					cstr.Format(L"内存中手牌超出27张");
					CTraceService::TraceString(cstr, TraceLevel_Normal);
					return;
				}
				m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
				k++;
			}
			if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
			{
				CString cstr = L"";
				cstr.Format(L"提示手牌超出最大值");
				CTraceService::TraceString(cstr, TraceLevel_Normal);
				return;
			}
			++m_cbHintNum_Show;
		}
	}
}

void CTableFrameSinkOther::HintBomb_King(WORD wChairID, BYTE tmp)
{
	if (m_struOutCard.cbOutCardType == CARD_TYPE_BOMB)
	{
		int num = m_cbCardIndex[wChairID][14] + m_cbCardIndex[wChairID][15];

		if (m_struOutCard.cbOutCardCount==4)
		{
			if (!m_Quankai)
			{
				if (num>1)
				{
					std::vector<BYTE> temp(m_cbCardIndex[wChairID][14], 0x0e);
					temp.insert(temp.end(), m_cbCardIndex[wChairID][15], 0x0f);
					temp = FindCard(wChairID, temp);

					int k = 0;
					for (auto it : temp)
					{
						if (k >= HANDCARD_NUM_DD)
						{
							CString cstr = L"";
							cstr.Format(L"内存中手牌超出27张");
							CTraceService::TraceString(cstr, TraceLevel_Normal);
							return;
						}
						m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
						k++;
					}
					if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
					{
						CString cstr = L"";
						cstr.Format(L"提示手牌超出最大值");
						CTraceService::TraceString(cstr, TraceLevel_Normal);
						return;
					}
					++m_cbHintNum_Show;
				}
			}
			else
			{
				if (num>2)
				{
					std::vector<BYTE> temp(m_cbCardIndex[wChairID][14], 0x0e);
					temp.insert(temp.end(), m_cbCardIndex[wChairID][15], 0x0f);
					temp = FindCard(wChairID, temp);

					int k = 0;
					for (auto it : temp)
					{
						if (k >= HANDCARD_NUM_DD)
						{
							CString cstr = L"";
							cstr.Format(L"内存中手牌超出27张");
							CTraceService::TraceString(cstr, TraceLevel_Normal);
							return;
						}
						m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
						k++;
					}
					if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
					{
						CString cstr = L"";
						cstr.Format(L"提示手牌超出最大值");
						CTraceService::TraceString(cstr, TraceLevel_Normal);
						return;
					}
					++m_cbHintNum_Show;
				}
			}
		}
		else if (m_struOutCard.cbOutCardCount > 4 && m_struOutCard.cbOutCardCount < 7)
		{
			if (num>2)
			{
				std::vector<BYTE> temp(m_cbCardIndex[wChairID][14], 0x0e);
				temp.insert(temp.end(), m_cbCardIndex[wChairID][15], 0x0f);
				temp = FindCard(wChairID, temp);

				int k = 0;
				for (auto it : temp)
				{
					if (k >= HANDCARD_NUM_DD)
					{
						CString cstr = L"";
						cstr.Format(L"内存中手牌超出27张");
						CTraceService::TraceString(cstr, TraceLevel_Normal);
						return;
					}
					m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
					k++;
				}
				if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
				{
					CString cstr = L"";
					cstr.Format(L"提示手牌超出最大值");
					CTraceService::TraceString(cstr, TraceLevel_Normal);
					return;
				}
				++m_cbHintNum_Show;
			}
		}
		else if (m_struOutCard.cbOutCardCount >6)
		{
			if (num>3)
			{
				std::vector<BYTE> temp(m_cbCardIndex[wChairID][14], 0x0e);
				temp.insert(temp.end(), m_cbCardIndex[wChairID][15], 0x0f);
				temp = FindCard(wChairID, temp);

				int k = 0;
				for (auto it : temp)
				{
					if (k >= HANDCARD_NUM_DD)
					{
						CString cstr = L"";
						cstr.Format(L"内存中手牌超出27张");
						CTraceService::TraceString(cstr, TraceLevel_Normal);
						return;
					}
					m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
					k++;

				}
				if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
				{
					CString cstr = L"";
					cstr.Format(L"提示手牌超出最大值");
					CTraceService::TraceString(cstr, TraceLevel_Normal);
					return;
				}
				++m_cbHintNum_Show;
			}
		}

	}
	else if (m_struOutCard.cbOutCardType == CARD_TYPE_510K)
	{
		int num = m_cbCardIndex[wChairID][14] + m_cbCardIndex[wChairID][15];

		if (m_struOutCard.cbOutCardCount == 3)
		{
			if (!m_Quankai)
			{
				if (num>1)
				{
					std::vector<BYTE> temp(m_cbCardIndex[wChairID][14], 0x0e);
					temp.insert(temp.end(), m_cbCardIndex[wChairID][15], 0x0f);
					temp = FindCard(wChairID, temp);

					int k = 0;
					for (auto it : temp)
					{
						if (k >= HANDCARD_NUM_DD)
						{
							CString cstr = L"";
							cstr.Format(L"内存中手牌超出27张");
							CTraceService::TraceString(cstr, TraceLevel_Normal);
							return;
						}
						m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
						k++;
					}
					if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
					{
						CString cstr = L"";
						cstr.Format(L"提示手牌超出最大值");
						CTraceService::TraceString(cstr, TraceLevel_Normal);
						return;
					}
					++m_cbHintNum_Show;
				}
			}
			else
			{
				if (num>2)
				{
					std::vector<BYTE> temp(m_cbCardIndex[wChairID][14], 0x0e);
					temp.insert(temp.end(), m_cbCardIndex[wChairID][15], 0x0f);
					temp = FindCard(wChairID, temp);

					int k = 0;
					for (auto it : temp)
					{
						if (k >= HANDCARD_NUM_DD)
						{
							CString cstr = L"";
							cstr.Format(L"内存中手牌超出27张");
							CTraceService::TraceString(cstr, TraceLevel_Normal);
							return;
						}
						m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
						k++;
					}
					if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
					{
						CString cstr = L"";
						cstr.Format(L"提示手牌超出最大值");
						CTraceService::TraceString(cstr, TraceLevel_Normal);
						return;
					}
					++m_cbHintNum_Show;
				}
			}
		}
		else if (m_struOutCard.cbOutCardCount == 9)
		{
			if (num>2)
			{
				std::vector<BYTE> temp(m_cbCardIndex[wChairID][14], 0x0e);
				temp.insert(temp.end(), m_cbCardIndex[wChairID][15], 0x0f);
				temp = FindCard(wChairID, temp);

				int k = 0;
				for (auto it : temp)
				{
					if (k >= HANDCARD_NUM_DD)
					{
						CString cstr = L"";
						cstr.Format(L"内存中手牌超出27张");
						CTraceService::TraceString(cstr, TraceLevel_Normal);
						return;
					}
					m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
					k++;
				}
				if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
				{
					CString cstr = L"";
					cstr.Format(L"提示手牌超出最大值");
					CTraceService::TraceString(cstr, TraceLevel_Normal);
					return;
				}
				++m_cbHintNum_Show;
			}
		}
		else if (m_struOutCard.cbOutCardCount == 12)
		{
			if (num>3)
			{
				std::vector<BYTE> temp(m_cbCardIndex[wChairID][14], 0x0e);
				temp.insert(temp.end(), m_cbCardIndex[wChairID][15], 0x0f);
				temp = FindCard(wChairID, temp);

				int k = 0;
				for (auto it : temp)
				{
					if (k >= HANDCARD_NUM_DD)
					{
						CString cstr = L"";
						cstr.Format(L"内存中手牌超出27张");
						CTraceService::TraceString(cstr, TraceLevel_Normal);
						return;
					}
					m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
					k++;
				}
				if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
				{
					CString cstr = L"";
					cstr.Format(L"提示手牌超出最大值");
					CTraceService::TraceString(cstr, TraceLevel_Normal);
					return;
				}
				++m_cbHintNum_Show;
			}
		}
	}
	else if (m_struOutCard.cbOutCardType == CARD_TYPE_BOMBKING)
	{
		int num = m_cbCardIndex[wChairID][14] + m_cbCardIndex[wChairID][15];

		if (m_struOutCard.cbOutCardCount == 2)
		{
			if (num>m_struOutCard.cbOutCardCount)
			{
				std::vector<BYTE> temp(m_cbCardIndex[wChairID][14], 0x0e);
				temp.insert(temp.end(), m_cbCardIndex[wChairID][15], 0x0f);
				temp = FindCard(wChairID, temp);

				int k = 0;
				for (auto it : temp)
				{
					if (k >= HANDCARD_NUM_DD)
					{
						CString cstr = L"";
						cstr.Format(L"内存中手牌超出27张");
						CTraceService::TraceString(cstr, TraceLevel_Normal);
						return;
					}
					m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
					k++;
				}
				if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
				{
					CString cstr = L"";
					cstr.Format(L"提示手牌超出最大值");
					CTraceService::TraceString(cstr, TraceLevel_Normal);
					return;
				}
				++m_cbHintNum_Show;
			}
			else if (num==m_struOutCard.cbOutCardCount)
			{
				if (m_struOutCard.cbOutCardData[0] != m_struOutCard.cbOutCardData[1])
				{
					if (m_cbCardIndex[wChairID][15] == 2)
					{
						std::vector<BYTE> temp(m_cbCardIndex[wChairID][14], 0x0e);
						temp.insert(temp.end(), m_cbCardIndex[wChairID][15], 0x0f);
						temp = FindCard(wChairID, temp);

						int k = 0;
						for (auto it : temp)
						{
							if (k >= HANDCARD_NUM_DD)
							{
								CString cstr = L"";
								cstr.Format(L"内存中手牌超出27张");
								CTraceService::TraceString(cstr, TraceLevel_Normal);
								return;
							}
							m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
							k++;
						}
						if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
						{
							CString cstr = L"";
							cstr.Format(L"提示手牌超出最大值");
							CTraceService::TraceString(cstr, TraceLevel_Normal);
							return;
						}
						++m_cbHintNum_Show;
					}
				}
				else if (m_struOutCard.cbOutCardData[0] == m_struOutCard.cbOutCardData[1] && m_struOutCard.cbOutCardData[0]==0x4e)
				{
					if (m_cbCardIndex[wChairID][15] == 2 || (m_cbCardIndex[wChairID][14] == 1 && m_cbCardIndex[wChairID][15] == 1))
					{
						std::vector<BYTE> temp(m_cbCardIndex[wChairID][14], 0x0e);
						temp.insert(temp.end(), m_cbCardIndex[wChairID][15], 0x0f);
						temp = FindCard(wChairID, temp);

						int k = 0;
						for (auto it : temp)
						{
							if (k >= HANDCARD_NUM_DD)
							{
								CString cstr = L"";
								cstr.Format(L"内存中手牌超出27张");
								CTraceService::TraceString(cstr, TraceLevel_Normal);
								return;
							}
							m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
							k++;
						}
						if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
						{
							CString cstr = L"";
							cstr.Format(L"提示手牌超出最大值");
							CTraceService::TraceString(cstr, TraceLevel_Normal);
							return;
						}
						++m_cbHintNum_Show;
					}
				}
			}
		}
		else
		{
			if (num>m_struOutCard.cbOutCardCount)
			{
				std::vector<BYTE> temp(m_cbCardIndex[wChairID][14], 0x0e);
				temp.insert(temp.end(), m_cbCardIndex[wChairID][15], 0x0f);
				temp = FindCard(wChairID, temp);

				int k = 0;
				for (auto it : temp)
				{
					if (k >= HANDCARD_NUM_DD)
					{
						CString cstr = L"";
						cstr.Format(L"内存中手牌超出27张");
						CTraceService::TraceString(cstr, TraceLevel_Normal);
						return;
					}
					m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
					k++;
				}
				if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
				{
					CString cstr = L"";
					cstr.Format(L"提示手牌超出最大值");
					CTraceService::TraceString(cstr, TraceLevel_Normal);
					return;
				}
				++m_cbHintNum_Show;
			}
		}
	}
	else
	{
		if (!m_Quankai)
		{
			if (m_cbCardIndex[wChairID][14] + m_cbCardIndex[wChairID][15]>1)
			{
				std::vector<BYTE> temp(m_cbCardIndex[wChairID][14], 0x0e);
				temp.insert(temp.end(), m_cbCardIndex[wChairID][15], 0x0f);
				temp = FindCard(wChairID, temp);

				int k = 0;
				for (auto it : temp)
				{
					if (k >= HANDCARD_NUM_DD)
					{
						CString cstr = L"";
						cstr.Format(L"内存中手牌超出27张");
						CTraceService::TraceString(cstr, TraceLevel_Normal);
						return;
					}
					m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
					k++;
				}
				if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
				{
					CString cstr = L"";
					cstr.Format(L"提示手牌超出最大值");
					CTraceService::TraceString(cstr, TraceLevel_Normal);
					return;
				}
				++m_cbHintNum_Show;
			}
		}
		else
		{
			if (m_cbCardIndex[wChairID][14] + m_cbCardIndex[wChairID][15]>2)
			{
				std::vector<BYTE> temp(m_cbCardIndex[wChairID][14], 0x0e);
				temp.insert(temp.end(), m_cbCardIndex[wChairID][15], 0x0f);
				temp = FindCard(wChairID, temp);

				int k = 0;
				for (auto it : temp)
				{
					if (k >= HANDCARD_NUM_DD)
					{
						CString cstr = L"";
						cstr.Format(L"内存中手牌超出27张");
						CTraceService::TraceString(cstr, TraceLevel_Normal);
						return;
					}
					m_cbHintCard_Show[m_cbHintNum_Show][k] = it;
					k++;
				}
				if (m_cbHintNum_Show >= (MAX_HINT_NUM_Poker - 1))
				{
					CString cstr = L"";
					cstr.Format(L"提示手牌超出最大值");
					CTraceService::TraceString(cstr, TraceLevel_Normal);
					return;
				}
				++m_cbHintNum_Show;
			}
		}
		
	}
}

void CTableFrameSinkOther::Bajiang()
{
	int playnum = 0;//霸奖人数
	for (size_t i = 0; i < m_userCount; i++)
	{
		if (m_twoplay && i==1){continue;}
		for (size_t j = 1; j < 14; j++)
		{
			if (m_Quankai)
			{
				if ((TempMap[i][j].Num == 4 && (TempMap[i][j].Red == 4 || TempMap[i][j].Black == 4)) ||
					TempMap[i][j].Num > 4)
				{
					playnum++; m_bajiang[i] = 1; break;
				}
			}
			else
			{
				if ((TempMap[i][j].Num == 4 && (TempMap[i][j].Red == 4 || TempMap[i][j].Black == 4)) ||
					TempMap[i][j].Num == 5 && (TempMap[i][j].Red != 5 && TempMap[i][j].Black != 5) ||
					(TempMap[i][j].Num == 6 && (TempMap[i][j].Red != 5 && TempMap[i][j].Black != 5) && (TempMap[i][j].Red != 6 && TempMap[i][j].Black != 6)) ||
					TempMap[i][j].Num == 7 ||
					TempMap[i][j].Num == 8)
				{
					playnum++; m_bajiang[i] = 1; break;
				}
			}
		}

		if (TempMap[i][14].Num == 2 || TempMap[i][15].Num == 2 || (TempMap[i][14].Num + TempMap[i][15].Num) >2)
		{
			playnum++; m_bajiang[i] = 1; break;
		}

		int min510k = min(TempMap[i][5].Num, min(TempMap[i][10].Num, TempMap[i][13].Num));
		if (min510k>2)
		{
			playnum++; m_bajiang[i] = 1; break;
		}
	}

	if (playnum==1)
	{
		m_isbajiang = true;
	}
}

void CTableFrameSinkOther::BajiangEnd(int arr[])
{
	WORD play = 255;
	int num = 0;
	for (size_t i = 0; i < 4; i++)
	{
		if ((m_boom[i][0] + m_boom[i][2])>3 ||
			(m_boom[i][0] + m_boom[i][2]) == 3 && m_boom[i][1] > 0 ||
			m_JiangBoom[i].size()>0)
		{
			play = i;

			if (play>3)
			{
				CString cstr = L"";
				cstr.Format(L"play未能初始化，play:%d", play);
				CTraceService::TraceString(cstr, TraceLevel_Warning);
				play = 0;
			}

			m_bajiang[play] = 1;
			num++;
			m_isbajiang = true;
		}
	}

	if (!num)
	{
		m_isbajiang = false;
	}
	if (num==1)
	{
		for (size_t i = 0; i < m_userCount; i++)
		{
			if (m_twoplay && i == 1){ continue; }
			if (i == play){ continue; }

			if ((m_boom[i][0] + m_boom[i][2])>3 ||
				(m_boom[i][0] + m_boom[i][2]) == 3 && m_boom[i][1] > 0 ||
				m_JiangBoom[i].size()>0)
			{
				if (play>3)
				{
					CString cstr = L"";
					cstr.Format(L"play未能初始化，play:%d", play);
					CTraceService::TraceString(cstr, TraceLevel_Warning);
					play = 0;
				}
				m_bajiang[play] = 0;
				m_isbajiang = false;
			}
		}
	}
	else
	{
		for (size_t i = 0; i < 4; i++)
		{
			m_bajiang[i] = 0;
		}
		m_isbajiang = false;
	}

	if (m_isbajiang && IsDingJu)
	{
		for (size_t i = 0; i < 4; i++)
		{
			if (i == play) continue;
			if (arr[i]!=0)
			{
				if (play>3)
				{
					CString cstr = L"";
					cstr.Format(L"play未能初始化，play:%d", play);
					CTraceService::TraceString(cstr, TraceLevel_Warning);
					play = 0;
				}
				m_bajiang[play] = 0;
				m_isbajiang = false;
			}
		}
	}
	
}

bool CTableFrameSinkOther::FriendCard(BYTE cbCardData[], BYTE CardCount)
{
	for (size_t i = 0; i < CardCount; i++)
	{
		if (cbCardData[i] == m_friendCard)
		{
			return true;
		}
	}
	return false;
}

void CTableFrameSinkOther::Zhongma()
{
	BYTE CardData[] = {
		0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x01, 0x02, 		//黑桃
		0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x11, 0x12,		//红桃
		0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x21, 0x22,		//梅花
		0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3a, 0x3b, 0x3c, 0x3d, 0x31, 0x32,		//方块
		

		0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x01, 0x02, 		//黑桃
		0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19, 0x1a, 0x1b, 0x1c, 0x1d, 0x11, 0x12,		//红桃
		0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2a, 0x2b, 0x2c, 0x2d, 0x21, 0x22,		//梅花
		0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3a, 0x3b, 0x3c, 0x3d, 0x31, 0x32,		//方块
	};

	srand(time(nullptr));
	BYTE NewCardData[4] = { 0, 0, 0, 0 };
	for (int i = 0; i < 4; i++) 
	{
		int randomIndex = rand() % 103;  // 生成0到103的随机数
		NewCardData[i] = CardData[randomIndex];
	}

	for (size_t i = 0; i < m_ma; i++)
	{
		maCard[i] = NewCardData[i];
	}

	if (m_twoplay)
	{
		BYTE ZX = (m_wBankerUser+2)%4;//庄下
		for (size_t i = 0; i < m_ma; i++)
		{

			if ((maCard[i] & 0x0f) == 0x01 || (maCard[i] & 0x0f) == 0x05 || (maCard[i] & 0x0f) == 0x09 || (maCard[i] & 0x0f) == 0x0d)
			{
				maSoure[ZX][i] = playerbomb[ZX] - playerbomb[m_wBankerUser];

				maSoure[m_wBankerUser][i] += playerbomb[m_wBankerUser]  - playerbomb[ZX];
			}
			if ((maCard[i] & 0x0f) == 0x02 || (maCard[i] & 0x0f) == 0x06 || (maCard[i] & 0x0f) == 0x0a)
			{
				maSoure[m_wBankerUser][i] = playerbomb[ZX] - playerbomb[ZX];

				maSoure[ZX][i] = playerbomb[ZX] - playerbomb[ZX];
			}
		}
	}

	if (m_userCount == 3 && !m_twoplay)
	{
		BYTE ZX = (m_wBankerUser + 1) % 3;//庄下
		BYTE ZD = (m_wBankerUser + 2) % 3;//庄对

		for (size_t i = 0; i < m_ma; i++)
		{
			if ((maCard[i] & 0x0f) == 0x01 || (maCard[i] & 0x0f) == 0x05 || (maCard[i] & 0x0f) == 0x09 || (maCard[i] & 0x0f) == 0x0d)
			{
				maSoure[ZX][i] += playerbomb[ZX]- playerbomb[m_wBankerUser];
				
				maSoure[ZD][i] += playerbomb[ZD]- playerbomb[m_wBankerUser];

				maSoure[m_wBankerUser][i] += playerbomb[m_wBankerUser] * (m_userCount - 1) - playerbomb[ZD] - playerbomb[ZX];
			}
			if ((maCard[i] & 0x0f) == 0x02 || (maCard[i] & 0x0f) == 0x06 || (maCard[i] & 0x0f) == 0x0a)
			{
				maSoure[ZD][i] += playerbomb[ZD] - playerbomb[ZX];

				maSoure[m_wBankerUser][i] += playerbomb[ZX]*(m_userCount-1) - playerbomb[ZD] - playerbomb[ZX];
			}
			if ((maCard[i] & 0x0f) == 0x03 || (maCard[i] & 0x0f) == 0x07 || (maCard[i] & 0x0f) == 0x0b)
			{
				maSoure[ZX][i] += playerbomb[ZX] - playerbomb[ZD] ;

				maSoure[m_wBankerUser][i] += playerbomb[ZD]*(m_userCount-1) - playerbomb[ZD] - playerbomb[ZX];
			}
		}
	}

	if (m_userCount == 4)
	{
		BYTE ZX = (m_wBankerUser + 1) % 4;//庄下
		BYTE ZD = (m_wBankerUser + 2) % 4;//庄对
		BYTE ZS = (m_wBankerUser + 3) % 4;//庄上

		for (size_t i = 0; i < m_ma; i++)
		{
			if ((maCard[i] & 0x0f) == 0x01 || (maCard[i] & 0x0f) == 0x05 || (maCard[i] & 0x0f) == 0x09 || (maCard[i] & 0x0f) == 0x0d)
			{
				maSoure[ZX][i] += playerbomb[ZX] - playerbomb[m_wBankerUser];
				
				maSoure[ZD][i] += playerbomb[ZD] - playerbomb[m_wBankerUser];
				
				maSoure[ZS][i] += playerbomb[ZS] - playerbomb[m_wBankerUser];

				maSoure[m_wBankerUser][i] += playerbomb[m_wBankerUser] * (m_userCount - 1) - playerbomb[ZD] - playerbomb[ZX] - playerbomb[ZS];
			}
			if ((maCard[i] & 0x0f) == 0x02 || (maCard[i] & 0x0f) == 0x06 || (maCard[i] & 0x0f) == 0x0a)
			{
				maSoure[ZD][i] += playerbomb[ZD] - playerbomb[ZX];
				
				maSoure[ZS][i] += playerbomb[ZS] - playerbomb[ZX];
				
				maSoure[m_wBankerUser][i] += playerbomb[ZX] * (m_userCount - 1) - playerbomb[ZD] - playerbomb[ZX] - playerbomb[ZS];
			}
			if ((maCard[i] & 0x0f) == 0x03 || (maCard[i] & 0x0f) == 0x07 || (maCard[i] & 0x0f) == 0x0b)
			{
				maSoure[ZX][i] += playerbomb[ZX] - playerbomb[ZD] ;
				
				maSoure[ZS][i] += playerbomb[ZS]  - playerbomb[ZD];
			
				maSoure[m_wBankerUser][i] += playerbomb[ZD] * (m_userCount - 1) - playerbomb[ZD] - playerbomb[ZX] - playerbomb[ZS];
			}
			if ((maCard[i] & 0x0f) == 0x04 || (maCard[i] & 0x0f) == 0x08 || (maCard[i] & 0x0f) == 0x0c)
			{
				maSoure[ZX][i] += playerbomb[ZX] - playerbomb[ZS] ;

				maSoure[ZD][i] += playerbomb[ZD] - playerbomb[ZS];

				maSoure[m_wBankerUser][i] += playerbomb[ZS] * (m_userCount - 1) - playerbomb[ZD] - playerbomb[ZX] - playerbomb[ZS];
			}
		}
	}
}

bool CTableFrameSinkOther::Wuzhabuda()
{
	//所有人都没炸弹就不打
	/*for (size_t i = 0; i < m_userCount; i++)
	{
		if (m_twoplay&& i == 1){ continue; }
		for (size_t j = 1; j < 14; j++)
		{
			if (m_cbCardIndex[i][j] > 3)
				return true;
		}
		if (!m_Quankai)
		{
			if ((m_cbCardIndex[i][14] + m_cbCardIndex[i][15] > 1))
				return true;
		}
		else
		{
			if (m_cbCardIndex[i][14] + m_cbCardIndex[i][15] > 2)
				return true;
		}
	}
	return false;*/

	//有一个人没有炸弹就不打
	for (size_t i = 0; i < m_userCount; i++)
	{
		bool PlayerWuZha = true;
		if (m_twoplay&& i == 1){ continue; }
		for (size_t j = 1; j < 14; j++)
		{
			if (m_cbCardIndex[i][j] > 3)
			{
				PlayerWuZha = false;
				break;
			}
		}
		if (!PlayerWuZha)
		{
			continue;
		}

		if (!m_Quankai)
		{
			if ((m_cbCardIndex[i][14] + m_cbCardIndex[i][15] > 1))
			{
				PlayerWuZha = false;
				continue;
			}	
		}
		else
		{
			if (m_cbCardIndex[i][14] + m_cbCardIndex[i][15] > 2)
			{
				PlayerWuZha = false;
				continue;
			}
		}

		if (min(min(m_cbCardIndex[i][5], m_cbCardIndex[i][10]), m_cbCardIndex[i][13])>2)
		{
			PlayerWuZha = false;
			continue;
		}

		if (PlayerWuZha)
		{
			WuZhaPlay[i] = true;
			//return false;
		}
	}

	if ((!WuZhaPlay[0]) && (!WuZhaPlay[1]) && (!WuZhaPlay[2]) && (!WuZhaPlay[3]))
		return true;
	else
		return false;
}

void CTableFrameSinkOther::MoveTripleToFront(BYTE cbCardData[], int count)
{
	if (count < 3 || count > 27) return;

	// 统计每种点数出现的次数
	std::vector<int> cnt(16, 0);
	for (int i = 0; i < count; i++) {
		int value = cbCardData[i] & 0x0F;
		cnt[value]++;
	}

	// 找出现三次的点数
	int tripleValue = -1;
	for (int v = 0; v < 16; v++) {
		if (cnt[v] == 3) {
			tripleValue = v;
			break;
		}
	}

	if (tripleValue == -1) return;

	// 一次遍历分组
	std::vector<BYTE> tripleCards;
	std::vector<BYTE> otherCards;
	for (int i = 0; i < count; i++) {
		if ((cbCardData[i] & 0x0F) == tripleValue) {
			tripleCards.push_back(cbCardData[i]);
		}
		else {
			otherCards.push_back(cbCardData[i]);
		}
	}

	// 合并
	std::vector<BYTE> temp;
	temp.insert(temp.end(), tripleCards.begin(), tripleCards.end());
	temp.insert(temp.end(), otherCards.begin(), otherCards.end());

	// 复制回原数组
	if (temp.size()>27)
	{
		return;
	}
	std::copy(temp.begin(), temp.end(), cbCardData);
}

void CTableFrameSinkOther::MoveTripleToFrontS(BYTE cbCardData[], int count)
{
	if (count < 3 || count > 27) return;

	// 统计每种点数出现的次数
	std::vector<int> cnt(16, 0);
	for (int i = 0; i < count; i++) {
		int value = cbCardData[i] & 0x0F;
		cnt[value]++;
	}

	// 找出所有出现三次的点数
	std::vector<int> tripleValues;
	for (int v = 0; v < 16; v++) {
		if (cnt[v] >= 3) {
			tripleValues.push_back(v);
		}
	}

	if (tripleValues.empty()) return;

	// 一次遍历分组
	std::vector<BYTE> tripleCards;
	std::vector<BYTE> otherCards;

	// 先收集所有三张的点数
	for (int v : tripleValues) {
		// 收集该点数的所有牌
		for (int i = 0; i < count; i++) {
			if ((cbCardData[i] & 0x0F) == v) {
				tripleCards.push_back(cbCardData[i]);
			}
		}
	}

	// 收集其他牌（跳过已收集的三张牌）
	for (int i = 0; i < count; i++) {
		int value = cbCardData[i] & 0x0F;
		// 如果这个点数不在tripleValues中，就加入otherCards
		if (std::find(tripleValues.begin(), tripleValues.end(), value) == tripleValues.end()) {
			otherCards.push_back(cbCardData[i]);
		}
	}

	// 合并
	std::vector<BYTE> temp;
	temp.insert(temp.end(), tripleCards.begin(), tripleCards.end());
	temp.insert(temp.end(), otherCards.begin(), otherCards.end());

	// 复制回原数组
	if (temp.size()>27)
	{
		return;
	}
	std::copy(temp.begin(), temp.end(), cbCardData);
}

BYTE CTableFrameSinkOther::GetCardValue(BYTE card)
{
	return card & 0x0F;
}

bool CTableFrameSinkOther::IsOne(BYTE card)
{
	int num = 0;
	for (size_t i = 0; i < 27; i++)
	{
		if (m_cbCardData[m_wBankerUser][i] == card)
		{
			num++;
		}
	}

	if (num == 1)
	{
		return true;
	}
	else
	{
		return false;
	}
}

void CTableFrameSinkOther::JieSanSuanJiang(int JiangJS[],int IsJiang[])
{
	int Jiang[4] = { 0, 0, 0, 0 };
	JiangType(Jiang);
	CopyMemory(IsJiang, Jiang, sizeof(int) * 4);

	for (size_t i = 0; i < 4; i++)
	{
		playerbomb[i] += Jiang[i];
	}

	if (m_twoplay)
	{
		JiangJS[0] = (Jiang[0] - Jiang[2])* m_gameConfig.wDiScore;
		JiangJS[2] = (Jiang[2] - Jiang[0])* m_gameConfig.wDiScore;
	}
	if (!m_twoplay && m_userCount==3)
	{
		JiangJS[0] = (Jiang[0] * 2 - Jiang[1] - Jiang[2])* m_gameConfig.wDiScore;
		JiangJS[1] = (Jiang[1] * 2 - Jiang[0] - Jiang[2])* m_gameConfig.wDiScore;
		JiangJS[2] = (Jiang[2] * 2 - Jiang[0] - Jiang[1])* m_gameConfig.wDiScore;
	}
	if (m_userCount == 4)
	{
		JiangJS[0] = (Jiang[0] * 3 - Jiang[1] - Jiang[2] - Jiang[3])* m_gameConfig.wDiScore;
		JiangJS[1] = (Jiang[1] * 3 - Jiang[0] - Jiang[2] - Jiang[3])* m_gameConfig.wDiScore;
		JiangJS[2] = (Jiang[2] * 3 - Jiang[0] - Jiang[1] - Jiang[3])* m_gameConfig.wDiScore;
		JiangJS[3] = (Jiang[3] * 3 - Jiang[0] - Jiang[1] - Jiang[2])* m_gameConfig.wDiScore;
	}
}

void CTableFrameSinkOther::JiangType(int Jiang[])
{
	//BYTE Jiang[4] = { 0, 0, 0, 0 };

	//510k与普通炸弹对比
	int Jiang510k[4] = { 0, 0, 0, 0 };
	int Zha510k[4] = { 0, 0, 0, 0 };
	int flag[4] = { 0, 0, 0, 0 };//标定
	//每个玩家的炸弹数,0 普通炸弹  1 510k  2 王炸
	int Zhanum[4][3];
	ZeroMemory(Zhanum, sizeof(Zhanum));

	std::vector<std::vector<CardAndColor>> JSTempMap{ 4, std::vector<CardAndColor>(16) };
	Transformation(JSTempMap);
	

	//先算王炸
	for (size_t i = 0; i < m_userCount; i++)
	{
		if (m_twoplay && i == 1) continue;
		if (!m_Quankai)
		{
			if (m_cbCardIndex[i][14] + m_cbCardIndex[i][15] == 2)
			{
				if (m_cbCardIndex[i][14] == 2 || m_cbCardIndex[i][15] == 2)
				{
					Jiang[i] += 2;
					Zhanum[i][2]++;
				}
				else
				{
					Jiang[i] += 1;
					Zhanum[i][2]++;
				}
			}
			if (m_cbCardIndex[i][14] + m_cbCardIndex[i][15] == 3)
			{
				Jiang[i] += 4;
				Zhanum[i][2]++;
			}
			if (m_cbCardIndex[i][14] + m_cbCardIndex[i][15] == 4)
			{
				Jiang[i] += 8;
				Zhanum[i][2]++;
			}
		}
		else
		{
			if (m_cbCardIndex[i][14] + m_cbCardIndex[i][15] == 2 && (m_cbCardIndex[i][14] == 2 || m_cbCardIndex[i][15] == 2))
			{
				Jiang[i] += 1;
				Zhanum[i][2]++;
			}
			if (m_cbCardIndex[i][14] + m_cbCardIndex[i][15] == 3)
			{
				Jiang[i] += 3;
				Zhanum[i][2]++;
			}
			if (m_cbCardIndex[i][14] + m_cbCardIndex[i][15] == 4)
			{
				Jiang[i] += 6;
				Zhanum[i][2]++;
			}
		}
	}
	
	for (size_t i = 0; i < m_userCount; i++)
	{
		if (m_twoplay && i == 1) continue;
		
		//普通炸弹优先
		for (size_t j = 1; j < 14; j++)
		{
			if (JSTempMap[i][j].Num == 4)
			{
				if (JSTempMap[i][j].Red == 4 || JSTempMap[i][j].Black == 4)
				{
					if (j == 5 || j == 10 || j == 13)
					{
						Zha510k[i] += 1;	
						Zhanum[i][0]++;
					}
					else
					{
						Jiang[i] += 1;
						Zhanum[i][0]++;
					}
				}
				else
				{
					if (j == 5 || j == 10 || j == 13)
					{
						flag[i]++;
					}
					else
					{
						Zhanum[i][0]++;
					}
				}
			}

			if (JSTempMap[i][j].Num == 5)
			{
				if (!m_Quankai)
				{
					if (JSTempMap[i][j].Black == 3 || JSTempMap[i][j].Red == 3)
					{
						if (j == 5 || j == 10 || j == 13)
						{
							Zha510k[i] += 1;
						}
						else
						{
							Jiang[i] += 1;
						}
					}
					if (JSTempMap[i][j].Black == 4 || JSTempMap[i][j].Red == 4)
					{
						if (j == 5 || j == 10 || j == 13)
						{
							Zha510k[i] += 2;
						}
						else
						{
							Jiang[i] += 2;
						}
					}
				}
				else
				{
					if (JSTempMap[i][j].Black == 4 || JSTempMap[i][j].Red == 4)
					{
						if (j == 5 || j == 10 || j == 13)
						{
							Zha510k[i] += 2;
						}
						else
						{
							Jiang[i] += 2;
						}
					}
					else
					{
						if (j == 5 || j == 10 || j == 13)
						{
							Zha510k[i] += 1;
						}
						else
						{
							Jiang[i] += 1;
						}
					}
				}
				Zhanum[i][0]++;
			}

			if (JSTempMap[i][j].Num == 6)
			{
				if (!m_Quankai)
				{
					if (JSTempMap[i][j].Black == 3 || JSTempMap[i][j].Red == 3)
					{
						if (j == 5 || j == 10 || j == 13)
						{
							Zha510k[i] += 3;
						}
						else
						{
							Jiang[i] += 3;
						}
					}
					if (JSTempMap[i][j].Black == 4 || JSTempMap[i][j].Red == 4)
					{
						if (j == 5 || j == 10 || j == 13)
						{
							Zha510k[i] += 4;
						}
						else
						{
							Jiang[i] += 4;
						}
					}
				}
				else
				{
					if (JSTempMap[i][j].Black == 4 || JSTempMap[i][j].Red == 4)
					{
						if (j == 5 || j == 10 || j == 13)
						{
							Zha510k[i] += 3;
						}
						else
						{
							Jiang[i] += 3;
						}
					}
					else
					{
						if (j == 5 || j == 10 || j == 13)
						{
							Zha510k[i] += 2;
						}
						else
						{
							Jiang[i] += 2;
						}
					}
				}
				Zhanum[i][0]++;
			}

			if (JSTempMap[i][j].Num == 7)
			{
				if (!m_Quankai)
				{
					if (j == 5 || j == 10 || j == 13)
					{
						Zha510k[i] += 8;
					}
					else
					{
						Jiang[i] += 8;
					}
				}
				else
				{
					if (j == 5 || j == 10 || j == 13)
					{
						Zha510k[i] += 4;
					}
					else
					{
						Jiang[i] += 4;
					}
				}
				Zhanum[i][0]++;
			}

			if (JSTempMap[i][j].Num == 8)
			{
				if (!m_Quankai)
				{
					if (j == 5 || j == 10 || j == 13)
					{
						Zha510k[i] += 10;
					}
					else
					{
						Jiang[i] += 10;
					}
				}
				else
				{
					if (j == 5 || j == 10 || j == 13)
					{
						Zha510k[i] += 6;
					}
					else
					{
						Jiang[i] += 6;
					}
				}
				Zhanum[i][0]++;
			}

		}

		if (Zhanum[i][0] + Zhanum[i][2] + flag[i] >= 4)
		{
			Zhanum[i][0] += flag[i];
			flag[i] = 0;
		}	
	}
	
	for (size_t i = 0; i < m_userCount; i++)
	{
		if (m_twoplay && i == 1) continue;
		if (Zha510k[i] == 0)
		{
			if (Zhanum[i][0]>=4)
			{
				continue;
			}
			BYTE num = min(m_cbCardIndex[i][13], min(m_cbCardIndex[i][5], m_cbCardIndex[i][10]));

			if (num == 1)
			{
				Zhanum[i][1]++;
				
			}
			if (num == 2)
			{
				Zhanum[i][1] += 2;
			}

			if (num == 3)
			{
				if (!m_Quankai)
				{
					Jiang510k[i] += 4;
				}
				else
				{
					Jiang510k[i] += 3;
				}
				Zhanum[i][1]++;
			}

			if (num == 4)
			{
				if (!m_Quankai)
				{
					Jiang510k[i] += 10;
				}
				else
				{
					Jiang510k[i] += 4;
				}
				Zhanum[i][1]++;
			}

			if (num == 5)
			{
				if (!m_Quankai)
				{
					Jiang510k[i] += 15;
				}
				else
				{
					Jiang510k[i] += 5;
				}
				Zhanum[i][1]++;
			}

			if (num == 6)
			{
				if (!m_Quankai)
				{
					Jiang510k[i] += 20;
				}
				else
				{
					Jiang510k[i] += 6;
				}
				Zhanum[i][1]++;
			}

			if (num == 7)
			{
				if (!m_Quankai)
				{
					Jiang510k[i] += 25;
				}
				else
				{
					Jiang510k[i] += 7;
				}
				Zhanum[i][1]++;
			}

			if (num == 8)
			{
				if (!m_Quankai)
				{
					Jiang510k[i] += 30;
				}
				else
				{
					Jiang510k[i] += 8;
				}
				Zhanum[i][1]++;
			}
		}
	}


	//取组合最大值、算大小王
	for (size_t i = 0; i < m_userCount; i++)
	{
		if (m_twoplay && i == 1) continue;
		Jiang[i] += max(Jiang510k[i], Zha510k[i]);
	}

	for (size_t i = 0; i < m_userCount; i++)
	{
		if (i == 1 && m_twoplay) continue;
		if (m_yuanzha)
		{
			if (Zhanum[i][0] + Zhanum[i][2] + m_boom[i][0] + m_boom[i][2] > 3)
			{
				Jiang[i] += 4;
				temp_yuan[i] = 2;
			}
			else if (Zhanum[i][0] + Zhanum[i][2] + m_boom[i][0] + m_boom[i][2] == 3 && Zhanum[i][1] + m_boom[i][1] >= 1)
			{
				Jiang[i] += 2;
				temp_yuan[i] = 1;
			}
			else
			{
				temp_yuan[i] = 0;
			}
		}
	}


	for (size_t i = 0; i < m_userCount; i++)
	{
		if (i == 1 && m_twoplay) continue;
		BYTE num510kMAX = min(m_cbCardIndex[i][13], min(m_cbCardIndex[i][5], m_cbCardIndex[i][10]));
		bool Istrue = false;
		if (num510kMAX == 3 && Jiang[i]<4)
		{
			Jiang[i] = 4; Istrue = true;
		}
		if (num510kMAX == 4 && Jiang[i]<10)
		{
			Jiang[i] = 10; Istrue = true;
		}
		if (num510kMAX == 5 && Jiang[i]<15)
		{
			Jiang[i] = 15; Istrue = true;
		}
		if (num510kMAX == 6 && Jiang[i]<20)
		{
			Jiang[i] = 20; Istrue = true;
		}
		if (num510kMAX == 7 && Jiang[i]<25)
		{
			Jiang[i] = 25; Istrue = true;
		}
		if (num510kMAX == 8 && Jiang[i]<30)
		{
			Jiang[i] = 30; Istrue = true;
		}

		if (Istrue)
		{

			//重新核算原炸和小原炸
			temp_yuan[i] = 0;

			if (m_cbCardIndex[i][5] >= 4)
			{
				Zhanum[i][0]--;
			}
			if (m_cbCardIndex[i][10] >= 4)
			{
				Zhanum[i][0]--;
			}
			if (m_cbCardIndex[i][13] >= 4)
			{
				Zhanum[i][0]--;
			}
			if (Zhanum[i][1] == 0)
			{
				Zhanum[i][1]++;
			}


			for (size_t j = 0; j < m_userCount; j++)
			{
				if (j == 1 && m_twoplay) continue;
				if (m_yuanzha)
				{
					if (Zhanum[j][0] + Zhanum[j][2] + m_boom[j][0] + m_boom[j][2] > 3)
					{
						Jiang[j] += 4;
						temp_yuan[j] = 2;
					}
					else if (Zhanum[j][0] + Zhanum[j][2] + m_boom[j][0] + m_boom[j][2] == 3 && Zhanum[j][1] + m_boom[j][1] >= 1)
					{
						Jiang[j] += 2;
						temp_yuan[j] = 1;
					}
					else
					{
						temp_yuan[j] = 0;
					}
				}
			}
		}
		

	}
}

bool CTableFrameSinkOther::Find510k(WORD i, std::vector<BYTE>& Value,int min)
{
	std::vector<BYTE> tempCard{ 0x05, 0x0a, 0x0d };
	tempCard = FindCard_All(i, tempCard);

	if (!Value.empty())
	{
		tempCard.erase(
			std::remove_if(tempCard.begin(), tempCard.end(),
			[&Value](BYTE values) {
			return std::find(Value.begin(), Value.end(), values) != Value.end();
		}),
			tempCard.end()
			);
	}
	
	std::unordered_map < BYTE, std::vector<BYTE> > tempMap{};
	for (const auto& it : tempCard)
	{
		tempMap[it & 0x0f].push_back(it);
	}

	//找到最少的那张牌
	BYTE FlagCard = 0x00;
	BYTE FlagColos = 0x00;

	BYTE Card = 0x00;
	for (const auto& it : tempMap)
	{
		if (it.second.empty())
		{
			return false;
		}
	}

	for (auto& it : tempMap)
	{
		if (it.second.size() == min)
		{
			FlagCard = (it.second[0] & 0x0f);
			FlagColos = (it.second[0] & 0xf0);
			Card = it.second[0];
			Value.push_back(Card);
			break;
		}
	}

	int flag = 0;
	for (auto& it : tempMap)
	{
		if (it.first == FlagCard) continue;
		for (auto& itt:it.second)
		{
			if ((itt & 0xf0) == FlagColos)
			{
				flag++;
				Value.push_back(itt);
				break;
			}
		}
	}

	if (flag == 2)
	{
		return true;
	}
	else
	{
		Value.clear();
		Value.push_back(Card);
		return false;
	}
}
