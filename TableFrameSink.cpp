#include "StdAfx.h"
#include "TableFrameSink.h"


//构造函数
CTableFrameSink::CTableFrameSink():m_GameLogic(this)
{
	//游戏变量
	m_FZ = 1;

	bIsTwoPlayer = false;
	bGameType = 0;
	m_lSiceCount = 0;
	m_lSiceCount1 = 0;
	m_aJingCardData = 0;
	m_bJingCardData = 0;
	m_wBankerUser = INVALID_CHAIR;
	m_wCardUser = INVALID_CHAIR;

	m_bIsTianDiHu = 0;
	m_bIsZhuangjiaFanbei =0;
	m_bIsPPDdanDiao =0;
	m_bIsGuoQuan = 0;
	m_bIsDianPao =0;
	m_bIsZiKeChengShun = 0;

	m_ShaoZhuang = 0;
	m_HuPaiMaiMa = 0;
	m_ZhuangJia = 0;
	m_bIsDianPao = 0;

	ZeroMemory(m_cbCardIndex, sizeof(m_cbCardIndex));
	ZeroMemory(m_bTrustee, sizeof(m_bTrustee));
	ZeroMemory(m_bPlayStatus, sizeof(m_bPlayStatus));
	ZeroMemory(m_GangScore, sizeof(m_GangScore));
	ZeroMemory(m_GameScore, sizeof(m_GameScore));
	ZeroMemory(m_ZGameScore, sizeof(m_ZGameScore));
	ZeroMemory(m_lGameScore, sizeof(m_lGameScore));
	ZeroMemory(m_lGameTatolScore, sizeof(m_lGameTatolScore));
	ZeroMemory(m_ZhuoMianScore, sizeof(m_ZhuoMianScore));
	ZeroMemory(m_lGameTatolScoreSave, sizeof(m_lGameTatolScoreSave));
	ZeroMemory(m_HuPai, sizeof(m_HuPai));
	ZeroMemory(b_HuPai, sizeof(b_HuPai));
	ZeroMemory(m_HuPaiPaiXing, sizeof(m_HuPaiPaiXing));
	Chao = true;
	ZeroMemory(ChaoZhuangScore, sizeof(ChaoZhuangScore));
	ZeroMemory(HuangZhuangScore, sizeof(HuangZhuangScore));
	ZeroMemory(m_MaCard, sizeof(m_MaCard));
	ZeroMemory(m_HuP, sizeof(m_HuP));
	m_GangKai = 0;
	m_JingDiao = false;
	m_ShuangGangDiao = 0;
	m_IsShuangGangDiao = false;
	m_IsDuoXiang = false;
	m_QiangGangHu = false;
	//ZeroMemory(m_BaoTing, sizeof(m_BaoTing));
	ZeroMemory(m_GuoGang, sizeof(m_GuoGang));
	ZeroMemory(m_GuoGangCount, sizeof(m_GuoGangCount));
	ZeroMemory(m_GuoHu, sizeof(m_GuoHu));
	ZeroMemory(m_GuoHuCount, sizeof(m_GuoHuCount));
	ZeroMemory(m_isDianguo, sizeof(m_isDianguo));
	ZeroMemory(m_TingPaiNum, sizeof(m_TingPaiNum));
	ZeroMemory(m_TingPaiNum_Send, sizeof(m_TingPaiNum_Send));
	

	ZeroMemory(m_TabbOutCardCout, sizeof(m_TabbOutCardCout));		//可以打出的牌就听牌的个数
	ZeroMemory(m_TabbOutCardData, sizeof(m_TabbOutCardData));		//具体打哪几张牌
	ZeroMemory(m_TabbTingCardCount, sizeof(m_TabbTingCardCount));	//相对应打出牌可听牌个数，索引表示第几张，值是对应对应的听牌个数
	ZeroMemory(m_TabbTingCardData, sizeof(m_TabbTingCardData));		//具体听牌数据，一维索引表示打出牌的第几个，二维索引表示听牌的第几个，值表示牌数据

	ZeroMemory(m_TabbOutCardCout_Send, sizeof(m_TabbOutCardCout_Send));		//可以打出的牌就听牌的个数
	ZeroMemory(m_TabbOutCardData_Send, sizeof(m_TabbOutCardData_Send));		//具体打哪几张牌
	ZeroMemory(m_TabbTingCardCount_Send, sizeof(m_TabbTingCardCount_Send));	//相对应打出牌可听牌个数，索引表示第几张，值是对应对应的听牌个数
	ZeroMemory(m_TabbTingCardData_Send, sizeof(m_TabbTingCardData_Send));		//具体听牌数据，一维索引表示打出牌的第几个，二维索引表示听牌的第几个，值表示牌数据

	ZeroMemory(m_cbMingGang, sizeof(m_cbMingGang));				//明杠次数
	ZeroMemory(m_cbAnGang, sizeof(m_cbAnGang));					//暗杠次数

	ZeroMemory(m_TempJingScore, sizeof(m_TempJingScore));
	ZeroMemory(m_JingScore, sizeof(m_JingScore));
	ZeroMemory(mH_TempJingScore, sizeof(mH_TempJingScore));
	ZeroMemory(m_HTScoreS, sizeof(m_HTScoreS));
	ZeroMemory(m_CPG, sizeof(m_CPG));
	ZeroMemory(m_IsGH, sizeof(m_IsGH));
	TianHu = 0;
	ZeroMemory(DiHu, sizeof(DiHu));

	//出牌信息
	m_cbOutCardData = 0;
	m_cbOutCardCount = 0;
	m_wOutCardUser = INVALID_CHAIR;
	ZeroMemory(m_cbDiscardCard, sizeof(m_cbDiscardCard));
	ZeroMemory(m_cbDiscardCount, sizeof(m_cbDiscardCount));
	ZeroMemory(m_cbLastDisCardData, sizeof(m_cbLastDisCardData));
	ZeroMemory(m_cbLastDisCount, sizeof(m_cbLastDisCount));

	//发牌信息
	m_cbSendCardData = 0;
	m_cbSendCardCount = 0;
	m_cbLeftCardCount = 0;
	ZeroMemory(m_cbRepertoryCard, sizeof(m_cbRepertoryCard));

	//运行变量
	m_cbProvideCard = 0;
	m_wResumeUser = INVALID_CHAIR;
	m_wCurrentUser = INVALID_CHAIR;
	m_wProvideUser = INVALID_CHAIR;

	//状态变量
	m_bSendStatus = false;
	m_bGangOutStatus = false;
	//用户状态
	ZeroMemory(m_bResponse, sizeof(m_bResponse));
	ZeroMemory(m_cbUserAction, sizeof(m_cbUserAction));
	ZeroMemory(m_cbOperateCard, sizeof(m_cbOperateCard));
	ZeroMemory(m_cbPerformAction, sizeof(m_cbPerformAction));

	//组合扑克
	ZeroMemory(m_WeaveItemArray, sizeof(m_WeaveItemArray));
	ZeroMemory(m_cbWeaveItemCount, sizeof(m_cbWeaveItemCount));

	//结束信息
	ZeroMemory(m_HuPai, sizeof(m_HuPai));
	ZeroMemory(m_HuPaiLiuShui, sizeof(m_HuPaiLiuShui));

	//组件变量
	m_pITableFrame = NULL;
	m_pGameServiceOption = NULL;

	for (int i = 0; i < GAME_PLAYER; ++i)
	{
		BaoTing[i] = false;
		m_lUserTmpScore[i] = TEMP_MAX_SCORE;	//用户临时积分
	}
	bIsHuang = false;
	CardTool::OnParseConfig(L"cfg.ini");
	return;
}

//析构函数
CTableFrameSink::~CTableFrameSink(void)
{
	//组件变量
	m_pITableFrame = NULL;
	m_pGameServiceOption = NULL;
}

//接口查询
void * CTableFrameSink::QueryInterface(const IID & Guid, DWORD dwQueryVer)
{
	//QUERYINTERFACE(ITableFrameSink,Guid,dwQueryVer);
	//QUERYINTERFACE(ITableUserAction,Guid,dwQueryVer);
	//QUERYINTERFACE_IUNKNOWNEX(ITableFrameSink,Guid,dwQueryVer);

	if ((Guid == IID_ITableFrameSink) && (InterfaceVersionCompare(dwQueryVer, VER_ITableFrameSinkCxz)))
		return static_cast<ITableFrameSink *>(this);
	QUERYINTERFACE(ITableUserAction, Guid, dwQueryVer);
	if ((Guid == IID_IUnknownEx) && (InterfaceVersionCompare(dwQueryVer, VER_IUnknownEx)))
		return static_cast<IUnknownEx *>(static_cast<ITableFrameSink *>(this));
	return NULL;
}

//初始化
bool CTableFrameSink::Initialization(IUnknownEx * pIUnknownEx)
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
VOID CTableFrameSink::RepositionSink()
{
	//游戏变量
	m_lSiceCount = 0;
	m_lSiceCount1 = 0;
	ZeroMemory(m_cbCardIndex, sizeof(m_cbCardIndex));
	ZeroMemory(m_bTrustee, sizeof(m_bTrustee));
	ZeroMemory(m_GangScore, sizeof(m_GangScore));
	ZeroMemory(m_GameScore, sizeof(m_GameScore));
	ZeroMemory(m_ZGameScore, sizeof(m_ZGameScore));
	ZeroMemory(m_lGameScore, sizeof(m_lGameScore));
	Chao = true;
	ZeroMemory(ChaoZhuangScore, sizeof(ChaoZhuangScore));
	ZeroMemory(HuangZhuangScore, sizeof(HuangZhuangScore));
	ZeroMemory(m_MaCard, sizeof(m_MaCard));
	ZeroMemory(m_HuP, sizeof(m_HuP));
	CopyMemory(m_lGameTatolScoreSave, m_lGameTatolScore, sizeof(m_lGameTatolScore));
	ZeroMemory(m_bPlayStatus, sizeof(m_bPlayStatus));
	ZeroMemory(b_HuPai, sizeof(b_HuPai));
	ZeroMemory(m_HuPaiPaiXing, sizeof(m_HuPaiPaiXing));
	m_GangKai = 0;
	m_JingDiao = false;
	m_ShuangGangDiao = 0;
	m_IsShuangGangDiao = false;
	//ZeroMemory(m_BaoTing, sizeof(m_BaoTing));
	ZeroMemory(m_GuoGang, sizeof(m_GuoGang));
	ZeroMemory(m_GuoGangCount, sizeof(m_GuoGangCount));
	ZeroMemory(m_GuoHu, sizeof(m_GuoHu));
	ZeroMemory(m_GuoHuCount, sizeof(m_GuoHuCount));
	ZeroMemory(m_isDianguo, sizeof(m_isDianguo));
	ZeroMemory(m_TingPaiNum, sizeof(m_TingPaiNum));
	ZeroMemory(m_TingPaiNum_Send, sizeof(m_TingPaiNum_Send));
	
	for (BYTE i = 0; i < GAME_PLAYER; i++)
	{
		BaoTing[i] = false;
	}

	ZeroMemory(m_TabbOutCardCout, sizeof(m_TabbOutCardCout));		//可以打出的牌就听牌的个数
	ZeroMemory(m_TabbOutCardData, sizeof(m_TabbOutCardData));		//具体打哪几张牌
	ZeroMemory(m_TabbTingCardCount, sizeof(m_TabbTingCardCount));	//相对应打出牌可听牌个数，索引表示第几张，值是对应对应的听牌个数
	ZeroMemory(m_TabbTingCardData, sizeof(m_TabbTingCardData));		//具体听牌数据，一维索引表示打出牌的第几个，二维索引表示听牌的第几个，值表示牌数据

	ZeroMemory(m_TabbOutCardCout_Send, sizeof(m_TabbOutCardCout_Send));		//可以打出的牌就听牌的个数
	ZeroMemory(m_TabbOutCardData_Send, sizeof(m_TabbOutCardData_Send));		//具体打哪几张牌
	ZeroMemory(m_TabbTingCardCount_Send, sizeof(m_TabbTingCardCount_Send));	//相对应打出牌可听牌个数，索引表示第几张，值是对应对应的听牌个数
	ZeroMemory(m_TabbTingCardData_Send, sizeof(m_TabbTingCardData_Send));		//具体听牌数据，一维索引表示打出牌的第几个，二维索引表示听牌的第几个，值表示牌数据
	//出牌信息
	m_cbOutCardData = 0;
	m_cbOutCardCount = 0;
	m_wOutCardUser = INVALID_CHAIR;
	ZeroMemory(m_cbDiscardCard, sizeof(m_cbDiscardCard));
	ZeroMemory(m_cbDiscardCount, sizeof(m_cbDiscardCount));
	ZeroMemory(m_cbLastDisCardData, sizeof(m_cbLastDisCardData));
	ZeroMemory(m_cbLastDisCount, sizeof(m_cbLastDisCount));

	ZeroMemory(m_cbMingGang, sizeof(m_cbMingGang));			//明杠次数
	ZeroMemory(m_cbAnGang, sizeof(m_cbAnGang));				//暗杠次数

	ZeroMemory(m_TempJingScore, sizeof(m_TempJingScore));
	ZeroMemory(m_JingScore, sizeof(m_JingScore));
	ZeroMemory(mH_TempJingScore, sizeof(mH_TempJingScore));
	ZeroMemory(m_HTScoreS, sizeof(m_HTScoreS));
	ZeroMemory(m_CPG, sizeof(m_CPG));
	ZeroMemory(m_IsGH, sizeof(m_IsGH));
	TianHu = 0;
	ZeroMemory(DiHu, sizeof(DiHu));

	//发牌信息
	m_cbSendCardData = 0;
	m_cbSendCardCount = 0;
	m_cbLeftCardCount = 0;
	ZeroMemory(m_cbRepertoryCard, sizeof(m_cbRepertoryCard));

	//运行变量
	mH_aJingCardData = m_aJingCardData;
	mH_bJingCardData = m_bJingCardData;
	m_aJingCardData = 0;
	m_bJingCardData = 0;
	m_cbProvideCard = 0;
	m_wResumeUser = INVALID_CHAIR;
	m_wCurrentUser = INVALID_CHAIR;
	m_wProvideUser = INVALID_CHAIR;
	m_wBankerUser = INVALID_CHAIR;
	m_wBankerUser = INVALID_CHAIR;

	//状态变量
	m_bSendStatus = false;
	m_bGangOutStatus = false;

	//用户状态
	ZeroMemory(m_bResponse, sizeof(m_bResponse));
	ZeroMemory(m_cbUserAction, sizeof(m_cbUserAction));
	ZeroMemory(m_cbOperateCard, sizeof(m_cbOperateCard));
	ZeroMemory(m_cbPerformAction, sizeof(m_cbPerformAction));

	//组合扑克
	ZeroMemory(m_WeaveItemArray, sizeof(m_WeaveItemArray));
	ZeroMemory(m_cbWeaveItemCount, sizeof(m_cbWeaveItemCount));
	m_IsDuoXiang = false;
	m_QiangGangHu = false;
	//结束信息
	bIsHuang = false;
	return;
}


bool CTableFrameSink::RepayRecordStart()
{
	m_bReplayRecordStart = true;
	for (GameRecordPacket grp : m_UserReplayRecord)
	{
		SafeDeleteArray(grp.pData);
	}
	m_UserReplayRecord.clear();//不会释放内存
	m_UserReplayRecord.shrink_to_fit();//释放内存
	return true;
}

bool CTableFrameSink::RepayRecordEnd()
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

	for (int j = 0; j < GAME_PLAYER; ++j)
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


	for (GameRecordPacket grp : m_UserReplayRecord)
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

bool CTableFrameSink::RepayRecord(WORD wChairID, WORD wSubCmdId, void* pData, WORD wSize)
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
bool CTableFrameSink::OnEventGameStart()
{
	//椅子数量
	WORD wChairCount = m_pITableFrame->GetChairCount();

	//开始记录回放数据
	RepayRecordStart();
	//重置发牌状态
	m_isCanOutCard = false;
	//重置掉线玩家列表
	m_offlineUsers.clear();
	//设置状态
	m_pITableFrame->SetGameStatus(GS_MJ_PLAY);
	m_gameConfig.wHadPlayCount++;

	//构造数据
	CMD_S_GameStart GameStart;
	memset(&GameStart, 0, sizeof(GameStart));

	//确定庄家
	/*if (1 == m_gameConfig.wHadPlayCount || m_wNextBankerUser == INVALID_CHAIR)
	{
		m_wBankerUser = 0;
	}
	else
	{
		m_wBankerUser = m_wNextBankerUser;
	}*/

	if (1 == m_gameConfig.wHadPlayCount || m_wNextBankerUser == INVALID_CHAIR)
	{
		//确定庄家
		m_lSiceCount = MAKELONG(MAKEWORD(rand() % 6 + 1, rand() % 6 + 1), MAKEWORD(rand() % 6 + 1, rand() % 6 + 1));
		if (m_FZ == 0)
		{
			m_lSiceCount1 = MAKELONG(MAKEWORD(rand() % 6 + 1, rand() % 6 + 1), MAKEWORD(rand() % 6 + 1, rand() % 6 + 1));
			WORD wSice1 = WORD(m_lSiceCount1 & 0xffff);
			GameStart.cbaJingSliceNum = HIBYTE(wSice1);
			GameStart.cbbJingSliceNum = LOBYTE(wSice1);
		}
		WORD wSice = WORD(m_lSiceCount & 0xffff);
		m_wBankerUser = 0;
	}
	else
	{
		//确定庄家
		m_wBankerUser = m_wNextBankerUser;
		//确定精牌
		if (m_FZ == 0)
		{
			m_lSiceCount1 = MAKELONG(MAKEWORD(rand() % 6 + 1, rand() % 6 + 1), MAKEWORD(rand() % 6 + 1, rand() % 6 + 1));
			WORD wSice1 = WORD(m_lSiceCount1 & 0xffff);
			GameStart.cbaJingSliceNum = HIBYTE(wSice1);
			GameStart.cbbJingSliceNum = LOBYTE(wSice1);
		}
	}

	m_wNextBankerUser = INVALID_CHAIR;

	//混乱扑克
	m_cbLeftCardCount = m_GameLogic.RandCardData(m_cbRepertoryCard, MAX_REPERTORY_MJ, m_gameConfig.RoomId);
	CardTool::OnWritePaiCardData(m_gameConfig.sPrivateTableID, m_gameConfig.wHadPlayCount, m_cbRepertoryCard, (int)MAX_REPERTORY_MJ);
	CardTool::OnReadGameData(L"Table138.dat", (void*)m_cbRepertoryCard, (int)MAX_REPERTORY_MJ);


	//分发扑克
	for (WORD i = 0; i < m_userCount; i++)
	{
		if (bIsTwoPlayer && i == 1)continue;
		m_cbLeftCardCount -= (MAX_COUNT - 1);//每一个玩家都发出去13张牌，还剩多少
		m_GameLogic.SwitchToCardIndex(&m_cbRepertoryCard[m_cbLeftCardCount], MAX_COUNT - 1, m_cbCardIndex[i]);
	}

	if (m_FZ == 1 && m_gameConfig.fengding)			//点炮玩法 买马
	{
		if (m_bIsMaPai)    
		{
			int num = 0;
			for (size_t i = 0; i < m_gameConfig.fengding; i++)				//另一幅牌开马
			{
				m_MaCard[0][i] = m_cbRepertoryCard[--m_cbLeftCardCount];
				num++;
			}
			m_cbLeftCardCount += num;
		}
		else
		{
			for (size_t i = 0; i < m_gameConfig.fengding; i++)				//减少的马牌
			{
				m_MaCard[0][i] = m_cbRepertoryCard[--m_cbLeftCardCount];
			}
		}
		
	}

	//同步一下各个玩家的马牌
	for (size_t i = 1; i < 4; i++)
	{
		for (size_t j = 0; j < 16; j++)
		{
			m_MaCard[i][j] = m_MaCard[0][j];
		}
	}
	
	//发送扑克,庄家摸牌
	m_cbSendCardCount++;
	m_cbSendCardData = m_cbRepertoryCard[--m_cbLeftCardCount];
	m_cbCardIndex[m_wBankerUser][m_GameLogic.SwitchToCardIndex(m_cbSendCardData)]++;
	if (m_FZ == 0)
	{
		Position =(GameStart.cbaJingSliceNum + GameStart.cbbJingSliceNum) * 2 - 1;	//正精所在位置(倒数第几张)，这张正精不参与游戏
		//m_aJingCardData = m_cbRepertoryCard[GameStart.cbaJingSliceNum + GameStart.cbbJingSliceNum];
		m_aJingCardData = m_cbRepertoryCard[Position];
		m_bJingCardData = GetNextJingCardData(m_aJingCardData);
		//测试用
		/*m_aJingCardData = 0x08;
		m_bJingCardData = 0x09;*/

		GameStart.cbLaiZiCard = m_aJingCardData;
		GameStart.cbPiZiCard = m_bJingCardData;
	}

	

	//设置变量
	m_cbProvideCard = 0;
	m_wProvideUser = m_wBankerUser;
	m_wCurrentUser = m_wBankerUser;

	//杠牌判断
	tagGangCardResult GangCardResult;
	BYTE ActionCard[3] = { 0 };//杠哪个牌
	m_cbUserAction[m_wBankerUser] |= m_GameLogic.AnalyseGangCard(m_cbCardIndex[m_wBankerUser], NULL, 0, GangCardResult, 0, m_GuoGang[m_wBankerUser]);
	for (BYTE i = 0; i < GangCardResult.cbCardCount; i++)
	{
		ActionCard[i] = GangCardResult.cbCardData[i];
	}
	////胡牌判断

	bool TingNum = false;
	if (m_TabbTingCardCount[m_wBankerUser][m_TabbOutCardCout[m_wBankerUser]] == 255)
	{
		TingNum = true;
	}

	int chr=0;
	if (m_FZ == 0)
		m_cbUserAction[m_wBankerUser] |= m_GameLogic.AnalyseChiHuCard(m_cbCardIndex[m_wBankerUser], NULL, 0, 0, chr, m_aJingCardData, m_bJingCardData, m_JingDiao, true, TingNum);
	else
		m_cbUserAction[m_wBankerUser] |= m_GameLogic.AnalyseDianPaoChiHuCard(m_bIsZiKeChengShun, m_cbCardIndex[m_wBankerUser], NULL, 0, 0, chr);

	if (chr != 0 && m_bIsTianDiHu)
	{
		TianHu = 1;
	}

	m_cbProvideCard = m_cbSendCardData;
	m_wResumeUser = m_wCurrentUser;

	//听牌
	TingCard(m_wBankerUser,true);

	GameStart.wBankerUser = m_wBankerUser;
	GameStart.wCurrentUser = m_wCurrentUser;
	GameStart.cbLeftCardCount = m_cbLeftCardCount;
	WORD wSice = WORD(m_lSiceCount & 0xffff);
	GameStart.cbFirstSaizi = HIBYTE(wSice);
	GameStart.cbSecondSaizi = LOBYTE(wSice);
	GameStart.cbTotalCardCount = MAX_REPERTORY_MJ - m_gameConfig.fengding;
	GameStart.cbCurrPlay = m_gameConfig.wHadPlayCount;
	GameStart.cbOptTime = GAME_TIMEOUT;
	GameStart.cbFixCardNum = m_gameConfig.fengding;
	if (m_bIsMaPai)
	{
		GameStart.cbFixCardNum = 0;
		GameStart.cbTotalCardCount = MAX_REPERTORY_MJ;
	}
	//发送数据
	for (WORD i = 0; i < wChairCount; i++)
	{
		if (bIsTwoPlayer && i == 1)continue;
		//设置变量
		GameStart.wCurrentUser = i;
		GameStart.cbUserAction = m_cbUserAction[i];
		ZeroMemory(GameStart.ActionCard, sizeof(GameStart.ActionCard));
		if (i == m_wCurrentUser)
		{
			if (m_cbCardIndex[m_wBankerUser][m_GameLogic.SwitchToCardIndex(m_cbSendCardData)] > 0 && m_wBankerUser == i)
			{
				m_cbCardIndex[m_wBankerUser][m_GameLogic.SwitchToCardIndex(m_cbSendCardData)]--;//从手上去掉抓的牌
			}
			else
			{
				return false;
			}
		}
		ZeroMemory(GameStart.cbCardData, sizeof(GameStart.cbCardData));
		m_GameLogic.SwitchToCardData(m_cbCardIndex[i], &GameStart.cbCardData[MAX_COUNT*i]);
		if (i == m_wCurrentUser)
		{
			CopyMemory(GameStart.ActionCard, ActionCard, sizeof(ActionCard));
			GameStart.cbCardData[i * 14 + 13] = m_cbSendCardData;//把去掉的牌加到数组末尾，
			m_cbCardIndex[m_wBankerUser][m_GameLogic.SwitchToCardIndex(m_cbSendCardData)]++;//把去掉的加进来
		}
		//发送数据
		m_pITableFrame->SendTableData(i, SUB_S_GAME_START, &GameStart, sizeof(GameStart));
	}

	//听有数据发送听牌协议
	if (m_TabbOutCardCout[m_wBankerUser] > 0)
	{
		HttpTingCard(m_wBankerUser);
	}


	//用户回放
	ZeroMemory(GameStart.cbCardData, sizeof(GameStart.cbCardData));
	//清手牌 旁观只能发一次
	m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_GAME_START, &GameStart, sizeof(GameStart));
	for (WORD i = 0; i < wChairCount; i++)
	{
		if (bIsTwoPlayer && i == 1)continue;
		m_GameLogic.SwitchToCardData(m_cbCardIndex[i], &GameStart.cbCardData[MAX_COUNT*i]);
	}
	RepayRecord(INVALID_CHAIR, SUB_S_GAME_START, &GameStart, sizeof(GameStart));

	return true;
}

void CTableFrameSink::DeletePrivateTable(bool bSendState)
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
		ScoreInfoArray[i].lScore = m_lUserTmpScore[i] - TEMP_MAX_SCORE;			//记录临时分
	}
	m_pITableFrame->WriteTableScore(ScoreInfoArray, CountArray(ScoreInfoArray));

	ConcludeGame(GAME_STATUS_DELETE, bSendState);
	m_pITableFrame->DeletePrivateTableNow();
	
}

//游戏结束
bool CTableFrameSink::OnEventGameConclude(WORD wChairID, IServerUserItem * pIServerUserItem, BYTE cbReason, bool bSendState)
{
	bool bFinish = (m_gameConfig.wHadPlayCount >= m_gameConfig.wPlayCountRule) ? 1 : 0;
	bool bDelete = false;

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
	case GER_NORMAL:		//常规结束
	{
		if (bSendState && cbReason == GER_NORMAL)
		{
			bSendState = true;
		}
		//变量定义
		CMD_S_GameEnd GameEnd; 
		ZeroMemory(&GameEnd, sizeof(GameEnd));

		GameEnd.bFinish = bFinish;//1……
		if (m_cbLeftCardCount <= 0 || bDelete)
		{
			if (!bDelete) GameEnd.bOptType = (bIsHuang == true ? 2 : 1);//庄荒了，需要返回信息
			else GameEnd.bOptType = 3;

			if (GameEnd.bOptType == 1)
			{
				GameEnd.bOptType = 1;
				GameEnd.HuPaiCard = m_cbProvideCard;
				GameEnd.wDianpao = m_wProvideUser;
				//统计积分,胡牌得分,玩家牌值
				for (WORD i = 0; i < GAME_PLAYER; i++)
				{
					if (bIsTwoPlayer && i == 1)continue;

					int OtherGang = m_lGameScore[i]- m_GangScore[i]*2 -m_ZGameScore[i]-ChaoZhuangScore[i]-m_HTScoreS[i];//胡杠抄分在胡杠的时候就已经结算了
					
					//m_lGameTatolScore[i] += m_lGameScore[i];

					//m_lGameTatolScore[i] += OtherGang;
					
					GameEnd.cbWanJiaScore[i] = m_lGameTatolScore[i];
					
					if (i == wChairID && (i == m_wProvideUser))continue;
					m_GameLogic.SwitchToCardData(m_cbCardIndex[i], GameEnd.cbCardData[i]);
					if (b_HuPai[i])
					{
						//INT huType = m_HuPaiPaiXing[i] & HU_TYPE_MASK;				//胡牌牌型
						//INT multiplierType = m_HuPaiPaiXing[i] & MULTIPLIER_MASK;	//翻倍类型

						GameEnd.wHuPaiPaiXing[i] = m_HuPaiPaiXing[i];
						//GameEnd.wHuPaiPaiXing[i]=huType;			
						//GameEnd.wFanBeiLeiXing[i] =multiplierType;
					}
				}
				if ((wChairID == m_wProvideUser) && m_cbCardIndex[wChairID][m_GameLogic.SwitchToCardIndex(m_cbProvideCard)]--)
				{
					m_GameLogic.SwitchToCardData(m_cbCardIndex[wChairID], GameEnd.cbCardData[wChairID]);
					BYTE TempWanJiaCardCount = m_GameLogic.GetCardCount(m_cbCardIndex[wChairID]);
					GameEnd.cbCardData[wChairID][TempWanJiaCardCount] = m_cbProvideCard;//手牌数据4……
					m_cbCardIndex[wChairID][m_GameLogic.SwitchToCardIndex(m_cbProvideCard)]++;
				}
				CopyMemory(GameEnd.HuScore, m_GameScore, sizeof(m_GameScore)); 
				//CopyMemory(GameEnd.HuScore, m_HuP, sizeof(m_HuP));
				CopyMemory(GameEnd.GangScore, m_GangScore, sizeof(m_GangScore));
				CopyMemory(GameEnd.wHuPaiPaiXing, m_HuPaiPaiXing, sizeof(m_HuPaiPaiXing));
				CopyMemory(GameEnd.JingFen, m_JingScore, sizeof(m_JingScore));
				CopyMemory(GameEnd.HuiTouYiXiaoScore, m_HTScoreS, sizeof(m_HTScoreS));
				CopyMemory(GameEnd.GameScore, m_lGameScore, sizeof(m_lGameScore));
				CopyMemory(GameEnd.ChaoZhuangSoure, ChaoZhuangScore, sizeof(ChaoZhuangScore));			//抄庄得分
				CopyMemory(GameEnd.HuangZhuangSoure, HuangZhuangScore, sizeof(HuangZhuangScore));			//荒庄得分

				ZeroMemory(GameEnd.cbMa, sizeof(GameEnd.cbMa));
				CopyMemory(GameEnd.cbMa, m_MaCard, sizeof(m_MaCard));		//马牌
			}
			else//荒庄了
			{
				/*if (m_wBankerUser == 0 && bIsTwoPlayer) m_wNextBankerUser = 2;
				else
					m_wNextBankerUser = (m_wBankerUser + 0) % GAME_PLAYER;*/

				//荒庄分  乐安叫后烧
				if (m_ShaoZhuang && m_userCount == 4)
				{
					for (size_t i = 0; i < m_userCount; i++)
					{
						if (i == m_wBankerUser)
						{
							HuangZhuangScore[i] +=3;
						}
						else
						{
							HuangZhuangScore[i] -=1;
						}
						m_lGameScore[i] += HuangZhuangScore[i];
					}
				}
				
				
				m_wNextBankerUser = LastUser;
				//黄庄了
				//统计玩家积分,牌值
				CMD_S_GangScore gs;
				ZeroMemory(&gs, sizeof(gs));
				gs.wChairId = INVALID_CHAIR;
				gs.cbOperateCode = WIK_NULL;

				for (WORD i = 0; i < GAME_PLAYER; i++)
				{
					if (bIsTwoPlayer && i == 1)continue;
					m_lGameTatolScore[i] += m_lGameScore[i];

					//正常荒庄不算杠分，之前加的杠分需要回退,杠分设置为0  (当前荒庄算杠分)
					//m_lGameTatolScore[i] -= m_GangScore[i];
					//m_GangScore[i] = 0;

					GameEnd.cbWanJiaScore[i] = m_lGameTatolScore[i];//各玩家积分4…………
					////黄庄分数回退
					//if (GameEnd.bOptType == 2)
					//{
					//	//m_lGameScore[i] = 0; ？
					//	gs.cbWanJiaScore[i] = GameEnd.cbWanJiaScore[i] = m_lGameTatolScore[i] = m_lGameTatolScoreSave[i];
					//}
					//else
					//{
					//	gs.cbWanJiaScore[i] = GameEnd.cbWanJiaScore[i] = m_lGameTatolScore[i];
					//}
					m_GameLogic.SwitchToCardData(m_cbCardIndex[i], GameEnd.cbCardData[i]);
				}

				CopyMemory(GameEnd.HuScore, m_GameScore, sizeof(m_GameScore));
				CopyMemory(GameEnd.GangScore, m_GangScore, sizeof(m_GangScore));
				CopyMemory(GameEnd.wHuPaiPaiXing, m_HuPaiPaiXing, sizeof(m_HuPaiPaiXing));
				CopyMemory(GameEnd.JingFen, m_JingScore, sizeof(m_JingScore));
				CopyMemory(GameEnd.HuiTouYiXiaoScore, m_HTScoreS, sizeof(m_HTScoreS));
				CopyMemory(GameEnd.GameScore, m_lGameScore, sizeof(m_lGameScore));
				CopyMemory(GameEnd.ChaoZhuangSoure, ChaoZhuangScore, sizeof(ChaoZhuangScore));			//抄庄得分
				CopyMemory(GameEnd.HuangZhuangSoure, HuangZhuangScore, sizeof(HuangZhuangScore));			//荒庄得分
				//m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_GANG_SCORE, &gs, sizeof(gs));
				//m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_GANG_SCORE, &gs, sizeof(gs));

				ZeroMemory(GameEnd.cbMa, sizeof(GameEnd.cbMa));
				CopyMemory(GameEnd.cbMa, m_MaCard, sizeof(m_MaCard));		//马牌
			}
		}
		else
		{
			GameEnd.HuPaiCard = m_cbProvideCard;
			GameEnd.wDianpao = m_wProvideUser;
			GameEnd.bOptType = 1;
			BYTE TempWanJiaCardCount = 0;
			m_wNextBankerUser = wChairID;
			//统计积分,胡牌得分,玩家牌值
			for (WORD i = 0; i < GAME_PLAYER; i++)
			{
				if (bIsTwoPlayer && i == 1)continue;

				int OtherGang = m_lGameScore[i] - m_GangScore[i] * 2 - m_ZGameScore[i] - ChaoZhuangScore[i] - m_HTScoreS[i];;//胡杠抄分在胡杠的时候就已经结算了
				

				//m_lGameTatolScore[i] += m_lGameScore[i];
				//m_lGameTatolScore[i] += OtherGang;
				GameEnd.cbWanJiaScore[i] = m_lGameTatolScore[i];//各玩家积分3…………
				if (i == wChairID && (m_wProvideUser == wChairID))continue;
				m_GameLogic.SwitchToCardData(m_cbCardIndex[i], GameEnd.cbCardData[i]);
				if (b_HuPai[i])
				{
					//INT huType = m_HuPaiPaiXing[i] & HU_TYPE_MASK;				//胡牌牌型
					//INT multiplierType = m_HuPaiPaiXing[i] & MULTIPLIER_MASK;	//翻倍类型

					GameEnd.wHuPaiPaiXing[i] = m_HuPaiPaiXing[i];
					//GameEnd.wHuPaiPaiXing[i]=huType;			
					//GameEnd.wFanBeiLeiXing[i] =multiplierType;
				}
			}

			if (m_QiangGangHu)
			{
				m_cbCardIndex[wChairID][m_GameLogic.SwitchToCardIndex(m_cbProvideCard)]++;
			}

			if ((m_wProvideUser == wChairID) && m_cbCardIndex[wChairID][m_GameLogic.SwitchToCardIndex(m_cbProvideCard)]--)
			{
				m_GameLogic.SwitchToCardData(m_cbCardIndex[wChairID], GameEnd.cbCardData[wChairID]);
				TempWanJiaCardCount = m_GameLogic.GetCardCount(m_cbCardIndex[wChairID]);
				GameEnd.cbCardData[wChairID][TempWanJiaCardCount] = m_cbProvideCard;//手牌数据4……
				m_cbCardIndex[wChairID][m_GameLogic.SwitchToCardIndex(m_cbProvideCard)]++;
			}
			

			//m_wNextBankerUser = m_wProvideUser;

		}
		//是否有人触发了封顶
		if (m_HTScoreS[0]==1)
		{
			ZeroMemory(m_HTScoreS, sizeof(m_HTScoreS));
			for (size_t i = 0; i < 4; i++)
			{
				if (b_HuPai[i])
				{
					m_HTScoreS[i] = 1;
				}
			}
		}


		GameEnd.bLeftCardCount = m_cbLeftCardCount;//剩余牌输量6…………
		CopyMemory(GameEnd.bLeftCardDada, m_cbRepertoryCard, m_cbLeftCardCount);//剩余牌值7………………
		CopyMemory(GameEnd.bZimo, m_HuPai, sizeof(m_HuPai));//玩家胡牌次数8…………
		CopyMemory(GameEnd.HuScore, m_GameScore, sizeof(m_GameScore));
		CopyMemory(GameEnd.wHuPaiPaiXing, m_HuPaiPaiXing, sizeof(m_HuPaiPaiXing));
		CopyMemory(GameEnd.GangScore, m_GangScore, sizeof(m_GangScore));
		CopyMemory(GameEnd.JingFen, m_JingScore, sizeof(m_JingScore));
		CopyMemory(GameEnd.HuiTouYiXiaoScore, m_HTScoreS, sizeof(m_HTScoreS));
		CopyMemory(GameEnd.GameScore, m_lGameScore, sizeof(m_lGameScore)); 
		CopyMemory(GameEnd.ChaoZhuangSoure, ChaoZhuangScore, sizeof(ChaoZhuangScore));			//抄庄得分
		ZeroMemory(GameEnd.cbMa, sizeof(GameEnd.cbMa));
		CopyMemory(GameEnd.cbMa, m_MaCard, sizeof(m_MaCard));		//马牌
		GameEnd.playGameNum = m_gameConfig.wHadPlayCount;//得到第几局了，10…………
		for (BYTE i = 0; i < GAME_PLAYER; i++)
		{
			if (i < GAME_PLAYER)
				m_HuPaiLiuShui[(m_gameConfig.wHadPlayCount - 1) * 4 + i] = m_lGameScore[i];
			else
				m_HuPaiLiuShui[(m_gameConfig.wHadPlayCount - 1) * 4 + i] = 0;
		}
		CopyMemory(GameEnd.lGameScoreDetail, m_HuPaiLiuShui, sizeof(m_HuPaiLiuShui));//游戏流水，10…………

		//m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_GAME_END, &GameEnd, sizeof(GameEnd));
		//m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_GAME_END, &GameEnd, sizeof(GameEnd));


		//数据处理
		int iSendLen = 0;
		CMD_S_GameEnd GameEndBuffer;
		BYTE *pOutData = (BYTE *)&GameEndBuffer;
		BYTE *pInData = (BYTE *)&GameEnd;
		ZeroMemory(&GameEndBuffer, sizeof(GameEndBuffer));
		/*CopyMemory(pOutData, &GameEnd, 186);
		iSendLen = iSendLen + 186;
		pInData = pInData + 186;
		pOutData = pOutData + 186;*/
		
		CopyMemory(pOutData, &GameEnd, 282);
		iSendLen = iSendLen + 282;
		pInData = pInData + 282;
		pOutData = pOutData + 282;

		BYTE *pData = (BYTE *)&GameEnd;
		BYTE bNum = GameEnd.bLeftCardCount;

		CopyMemory(pOutData, pInData, bNum);
		iSendLen = iSendLen + bNum;
		pOutData = pOutData + bNum;
		pInData = pInData + CountArray(GameEnd.bLeftCardDada);
		bNum = GameEnd.playGameNum;
		pOutData[0] = bNum;
		pInData++;
		pOutData++;
		iSendLen = iSendLen + bNum * 4 * GAME_PLAYER + 1;

		CopyMemory(pOutData, pInData, bNum * 4 * GAME_PLAYER);


		//结束协议闷三张数据
		pOutData = pOutData + bNum * 4 * GAME_PLAYER;
		BYTE  BuChongData[12] = { 0 };
		CopyMemory(pOutData, BuChongData, sizeof(BuChongData));
		iSendLen = iSendLen + sizeof(BuChongData);

		//iSendLen = iSendLen + bNum;
		pOutData = NULL;
		pInData = NULL;

		RepayRecord(INVALID_CHAIR, SUB_S_GAME_END, &GameEndBuffer, iSendLen);

		//发送结束信息
		m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_GAME_END, &GameEndBuffer, iSendLen);
		m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_GAME_END, &GameEndBuffer, iSendLen);

		tagScoreInfo ScoreInfoArray[GAME_PLAYER];
		ZeroMemory(&ScoreInfoArray, sizeof(ScoreInfoArray));
		for (WORD i = 0; i < GAME_PLAYER; i++)
		{
			if (bIsTwoPlayer && i == 1)continue;
			IServerUserItem *pUserItem = m_pITableFrame->GetTableUserItem(i);
			if (NULL == pUserItem) continue;

			BYTE ScoreKind;
			if (m_lGameScore[i] > 0L) ScoreKind = SCORE_TYPE_WIN;
			else if (m_lGameScore[i] < 0L) ScoreKind = SCORE_TYPE_LOSE;
			else ScoreKind = SCORE_TYPE_DRAW;

			ScoreInfoArray[i].lScore = m_lGameScore[i];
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
		//变量定义
		CMD_S_GameEnd GameEnd;
		ZeroMemory(&GameEnd, sizeof(GameEnd));
		GameEnd.bFinish = 1;
		GameEnd.bOptType = 3;
		CopyMemory(GameEnd.bZimo, m_HuPai, sizeof(m_HuPai));
		CopyMemory(GameEnd.cbWanJiaScore, m_lGameTatolScore, sizeof(m_lGameTatolScore));
		GameEnd.playGameNum = m_gameConfig.wHadPlayCount;
		CopyMemory(GameEnd.lGameScoreDetail, m_HuPaiLiuShui, sizeof(m_HuPaiLiuShui));
		GameEnd.bLeftCardCount = m_cbLeftCardCount;//剩余牌输量6…………
		CopyMemory(GameEnd.bLeftCardDada, m_cbRepertoryCard, m_cbLeftCardCount);//剩余牌值7………………
		//拷贝扑克
		for (WORD i = 0; i < GAME_PLAYER; i++)
		{
			m_GameLogic.SwitchToCardData(m_cbCardIndex[i], GameEnd.cbCardData[i]);
		}
		CopyMemory(GameEnd.HuScore, m_GameScore, sizeof(m_GameScore));
		CopyMemory(GameEnd.HuScore, m_GameScore, sizeof(m_GameScore));
		CopyMemory(GameEnd.GangScore, m_GangScore, sizeof(m_GangScore));
		//数据处理
		int iSendLen = 0;
		CMD_S_GameEnd GameEndBuffer;
		BYTE *pOutData = (BYTE *)&GameEndBuffer;
		BYTE *pInData = (BYTE *)&GameEnd;
		ZeroMemory(&GameEndBuffer, sizeof(GameEndBuffer));
		CopyMemory(pOutData, &GameEnd, 282);
		iSendLen = iSendLen + 282;
		pInData = pInData + 282;
		pOutData = pOutData + 282;
		BYTE *pData = (BYTE *)&GameEnd;
		BYTE bNum = GameEnd.bLeftCardCount;
		CopyMemory(pOutData, pInData, bNum);
		iSendLen = iSendLen + bNum;
		pOutData = pOutData + bNum;
		pInData = pInData + CountArray(GameEnd.bLeftCardDada);
		bNum = GameEnd.playGameNum;
		pOutData[0] = bNum;
		pInData++;
		pOutData++;
		iSendLen = iSendLen + bNum * 4 * GAME_PLAYER + 1;
		CopyMemory(pOutData, pInData, bNum * 4 * GAME_PLAYER);
		//结束协议闷三张数据
		pOutData = pOutData + bNum * 4 * GAME_PLAYER;
		BYTE  BuChongData[12] = { 0 };
		CopyMemory(pOutData, BuChongData, sizeof(BuChongData));
		iSendLen = iSendLen + sizeof(BuChongData);
		pOutData = NULL;
		pInData = NULL;
		RepayRecord(INVALID_CHAIR, SUB_S_GAME_END, &GameEndBuffer, iSendLen);

		//发送结束信息
		m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_GAME_END, &GameEndBuffer, iSendLen);
		m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_GAME_END, &GameEndBuffer, iSendLen);
		if (m_pITableFrame->GetGameStatus() == GS_MJ_FREE)
		{
			DeletePrivateTable(true);
			return true;
		}
		tagScoreInfo ScoreInfoArray[GAME_PLAYER];
		ZeroMemory(&ScoreInfoArray, sizeof(ScoreInfoArray));
		for (WORD i = 0; i < GAME_PLAYER; i++)
		{
			if (bIsTwoPlayer && i == 1)continue;
			IServerUserItem *pUserItem = m_pITableFrame->GetTableUserItem(i);
			if (NULL == pUserItem) continue;

			BYTE ScoreKind;
			if (m_lGameScore[i] > 0L) ScoreKind = SCORE_TYPE_WIN;
			else if (m_lGameScore[i] < 0L) ScoreKind = SCORE_TYPE_LOSE;
			else ScoreKind = SCORE_TYPE_DRAW;

			ScoreInfoArray[i].lScore = m_lGameScore[i];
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
bool CTableFrameSink::OnEventSendGameScene(WORD wChiarID, IServerUserItem * pIServerUserItem, BYTE cbGameStatus, bool bSendSecret)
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

	switch (cbGameStatus)
	{
	case GS_MJ_FREE:	//空闲状态
	{
		//变量定义
		CMD_S_StatusFree StatusFree;
		memset(&StatusFree, 0, sizeof(StatusFree));

		//游戏房主基础配置
		CopyMemory(&StatusFree.gameConfig, &m_gameConfig, sizeof(CMD_S_GameConfig));

		for (int i = 0; i < GAME_PLAYER; i++)
		{
			if (bIsTwoPlayer && i == 1)continue;
			StatusFree.lUserTmpScore[i] = (INT)m_lGameTatolScore[i];
		}

		StatusFree.gameConfig.IsOwner = m_pITableFrame->GetPrivateTableOwnerID() == pIServerUserItem->GetUserID() ? 1 : 0;
		//构造数据
		StatusFree.UserStat = pIServerUserItem->GetUserInfo()->cbUserStatus;

		//发送场景
		return m_pITableFrame->SendGameScene(pIServerUserItem, &StatusFree, sizeof(StatusFree));
	}
	case GS_MJ_PLAY:	//游戏状态
	{
		//变量定义
		CMD_S_StatusPlay StatusPlay;
		memset(&StatusPlay, 0, sizeof(StatusPlay));

		//游戏房主基础配置
		CopyMemory(&StatusPlay.gameConfig, &m_gameConfig, sizeof(CMD_S_GameConfig));
		CopyMemory(StatusPlay.lUserTmpScore, m_lGameTatolScore, sizeof(m_lGameTatolScore));

		StatusPlay.cbTotalCardCount = MAX_REPERTORY_MJ;
		StatusPlay.cbLeftCardCount = m_cbLeftCardCount;
		StatusPlay.gameConfig.IsOwner = m_pITableFrame->GetPrivateTableOwnerID() == pIServerUserItem->GetUserID() ? 1 : 0;
		StatusPlay.cbFixCard = m_gameConfig.fengding;
		if (m_bIsMaPai)
		{
			StatusPlay.cbFixCard = 0;
			StatusPlay.cbTotalCardCount = MAX_REPERTORY_MJ;
		}
		//游戏变量
		StatusPlay.wBankerUser = m_wBankerUser;
		WORD wSice1 = WORD(m_lSiceCount1 & 0xffff);
		StatusPlay.lSiZi[0] = HIBYTE(wSice1);
		StatusPlay.lSiZi[1] = LOBYTE(wSice1);

		WORD wSice = WORD(m_lSiceCount & 0xffff);
		StatusPlay.lSiZi[2] = m_bJingCardData;//HIBYTE(wSice);
		StatusPlay.lSiZi[3] = m_aJingCardData;//LOBYTE(wSice);

		//筛子
		StatusPlay.aJingSliceNum = m_lSiceCount;
		StatusPlay.bJingSliceNum = m_lSiceCount1;

		CopyMemory(StatusPlay.cbDiscardCard, m_cbDiscardCard, sizeof(m_cbDiscardCard));
		CopyMemory(StatusPlay.cbDiscardCount, m_cbDiscardCount, sizeof(m_cbDiscardCount));

		for (BYTE i = 0; i < GAME_PLAYER; i++)
		{
			if (bIsTwoPlayer && i == 1)continue;
			StatusPlay.cbCardCount[i] = m_GameLogic.GetCardCount(m_cbCardIndex[i]);
		}
		m_GameLogic.SwitchToCardData(m_cbCardIndex[wChiarID], StatusPlay.cbCardData);//玩家手牌
		StatusPlay.cbActionMask = m_cbUserAction[wChiarID];//玩家现有动作
		StatusPlay.totalOptTime = 10;
		StatusPlay.leftOptTime = 0;
		//当前到谁家
		StatusPlay.wCurrentUser = (m_wCurrentUser == INVALID_CHAIR ? m_wProvideUser : m_wCurrentUser);
		BYTE OldUser = 0;//定义一个最后出牌用户
		if (m_wProvideUser == m_wCurrentUser&&m_wOutCardUser == INVALID_CHAIR)//牌权是摸牌得且没出牌
		{
			if (m_wProvideUser == 0)
			{
				OldUser = 2;
			}
			else
				OldUser = m_wProvideUser - 1;
			BYTE TempIndex = 0;
			for (BYTE i = 0; i < 40; i++)
			{
				if (m_cbDiscardCard[OldUser][i] == 0)
				{
					if (i>0)
						TempIndex = i - 1;
					else
						TempIndex = 0;
					break;
				}
			}
			StatusPlay.bPutCardData[OldUser] = m_cbDiscardCard[OldUser][TempIndex];
		}
		if (m_wProvideUser == m_wOutCardUser&& m_wCurrentUser == INVALID_CHAIR)//当有人可以碰且没有碰时候
		{
			OldUser = m_wProvideUser;
			StatusPlay.bPutCardData[OldUser] = m_cbProvideCard;
			StatusPlay.cbDiscardCard[OldUser][StatusPlay.cbDiscardCount[OldUser]++] = m_cbProvideCard;
		}

		if (wChiarID == StatusPlay.wCurrentUser&&m_wCurrentUser != INVALID_CHAIR&&m_wCurrentUser != m_wProvideUser)////表示当前牌权就在断线玩家手里，且是轮到他出牌（牌权碰来得）
		{
			ZeroMemory(StatusPlay.cbCardData, sizeof(StatusPlay.cbCardData));
			if (m_cbUserAction[wChiarID] & (WIK_AN_GANG | WIK_BU_GANG))
			{
				tagGangCardResult GangCardResult;
				m_GameLogic.AnalyseGangCard(m_cbCardIndex[wChiarID], m_WeaveItemArray[wChiarID], m_cbWeaveItemCount[wChiarID], GangCardResult, 0, m_GuoGang[wChiarID]);
				for (BYTE i = 0; i < GangCardResult.cbCardCount; i++)
				{
					StatusPlay.gangCards[i] = GangCardResult.cbCardData[i];
				}
			}
			BYTE TempCardIndex[MAX_INDEX];
			CopyMemory(TempCardIndex, m_cbCardIndex[wChiarID], sizeof(TempCardIndex));
			BYTE TempCardData = m_GameLogic.GetEndCard(m_cbCardIndex[wChiarID]);
			TempCardIndex[m_GameLogic.SwitchToCardIndex(TempCardData)]--;
			m_GameLogic.SwitchToCardData(TempCardIndex, StatusPlay.cbCardData);
			BYTE cardNum = m_GameLogic.GetCardCount(TempCardIndex);
			StatusPlay.cbCardData[cardNum] = TempCardData;//处理得到最后一张牌数据放最后
		}
		if (wChiarID == StatusPlay.wCurrentUser&&m_wCurrentUser != INVALID_CHAIR&&m_wCurrentUser == m_wProvideUser)//牌权是轮到他抓牌，未打出
		{
			ZeroMemory(StatusPlay.cbCardData, sizeof(StatusPlay.cbCardData));
			if (m_cbUserAction[wChiarID] & (WIK_AN_GANG | WIK_BU_GANG))
			{
				tagGangCardResult GangCardResult;
				m_GameLogic.AnalyseGangCard(m_cbCardIndex[wChiarID], m_WeaveItemArray[wChiarID], m_cbWeaveItemCount[wChiarID], GangCardResult, 0, m_GuoGang[wChiarID]);
				for (BYTE i = 0; i < GangCardResult.cbCardCount; i++)
				{
					StatusPlay.gangCards[i] = GangCardResult.cbCardData[i];
				}
			}
			BYTE TempCardIndex[MAX_INDEX];
			CopyMemory(TempCardIndex, m_cbCardIndex[wChiarID], sizeof(TempCardIndex));
			BYTE TempIndex = m_GameLogic.SwitchToCardIndex(m_cbProvideCard);
			if (m_cbCardIndex[wChiarID][TempIndex] == 0)
			{
				ASSERT(false); return false;
			}
			TempCardIndex[TempIndex]--;
			m_GameLogic.SwitchToCardData(TempCardIndex, StatusPlay.cbCardData);
			BYTE cardNum = m_GameLogic.GetCardCount(TempCardIndex);
			StatusPlay.cbCardData[cardNum] = m_cbProvideCard;//处理得到最后一张牌数据放最后
		}
		//组合扑克
		CopyMemory(StatusPlay.WeaveItemArray, m_WeaveItemArray, sizeof(m_WeaveItemArray));
		CopyMemory(StatusPlay.cbWeaveCount, m_cbWeaveItemCount, sizeof(m_cbWeaveItemCount));

		//发送场景
		return m_pITableFrame->SendGameScene(pIServerUserItem, &StatusPlay, sizeof(StatusPlay));
	}
	}
	return false;
}

//定时器事件
bool CTableFrameSink::OnTimerMessage(DWORD wTimerID, WPARAM wBindParam)
{
	switch (wTimerID)
	{
	case 1:
	{
		m_pITableFrame->KillGameTimer(1);
		WORD user = wBindParam >> 8;
		BYTE card = wBindParam & 0xFF;
		OnUserOutCard(user, card);
		break;
	}
	default:
		break;
	}
	return false;
}

//游戏消息处理,
void CTableFrameSink::SetGameConfig(VOID * pDataBuffer, WORD wDataSize, std::wstring sPrivateRoomId)
{
	tagGameConfig* ppConfig = (tagGameConfig*)pDataBuffer;
	m_gameConfig.wSubGameID = ppConfig->wSubGameID;
	m_gameConfig.wDiScore = ppConfig->wPlayRule;
	m_gameConfig.wFanFei = ppConfig->wMaxFanRule;
	m_gameConfig.wIpLimit = ppConfig->wMaxScore;
	m_gameConfig.wPlayCountRule = ppConfig->wPlayCountRule;
	m_gameConfig.RoomId = ppConfig->wHadPlayCount;
	m_gameConfig.wHadPlayCount = 0;
	lstrcpy(m_gameConfig.sPrivateTableID, sPrivateRoomId.c_str());
	m_gameConfig.winChoice = ppConfig->bDuoLai; // 抚州 封顶值  0不封顶 
	m_gameConfig.playWay = ppConfig->wFengDing;  //抚州 2进制位顺序表示勾选的规则 倒数 1-6 位表示可选 天地胡 庄家翻倍 碰碰胡单吊翻倍 过圈不可杠 是否可以点炮 字可成顺
	m_gameConfig.playNum = ppConfig->tmp1;
	m_gameConfig.fengding = ppConfig->tmp2;

	//抚州
	m_bIsTianDiHu = (m_gameConfig.playWay >> 0) & 1;
	m_bIsZhuangjiaFanbei = (m_gameConfig.playWay >> 1) & 1;
	m_bIsPPDdanDiao = (m_gameConfig.playWay >> 2) & 1;
	m_bIsGuoQuan = (m_gameConfig.playWay >> 3) & 1;
	m_bIsDianPao = (m_gameConfig.playWay >> 4) & 1;
	m_bIsZiKeChengShun = (m_gameConfig.playWay >> 5) & 1;
	m_bIsMaPai = (m_gameConfig.playWay >> 6) & 1;

	//乐安
	m_bIsTianDiHu = 0;
	m_bIsZhuangjiaFanbei = 0;
	m_bIsPPDdanDiao = 0;
	m_bIsGuoQuan = 0;
	m_bIsZiKeChengShun = 0;	//0表示字可成顺
	m_bIsMaPai = 0;

	m_ShaoZhuang = (m_gameConfig.playWay >> 0) & 1;
	m_HuPaiMaiMa = (m_gameConfig.playWay >> 1) & 1;
	m_ZhuangJia = (m_gameConfig.playWay >> 2) & 1;
	m_bIsDianPao = (m_gameConfig.playWay >> 3) & 1;
	


	if (m_gameConfig.playNum == 2)
	{
		m_userCount = GAME_PLAYER_3;
		m_pITableFrame->SetStartMode(START_MODE_ALL_READY);
		m_pITableFrame->SetChairCount(GAME_PLAYER_3);
		bIsTwoPlayer = true;
	}
	else
	{
		m_userCount = m_gameConfig.playNum;
		m_pITableFrame->SetChairCount(m_userCount);
	}
}

//游戏消息处理
bool CTableFrameSink::OnGameMessage(WORD wSubCmdID, VOID* pDataBuffer, WORD wDataSize, IServerUserItem * pIServerUserItem)
{
	switch (wSubCmdID)
	{
	case SUB_C_OUT_CARD:		//出牌消息
	{
		//效验消息
		ASSERT(wDataSize == sizeof(CMD_C_OutCard));
		if (wDataSize != sizeof(CMD_C_OutCard)) return false;

		//用户效验
		if (pIServerUserItem->GetUserStatus() != US_PLAYING) return true;

		//消息处理
		CMD_C_OutCard * pOutCard = (CMD_C_OutCard *)pDataBuffer;
		return OnUserOutCard(pIServerUserItem->GetChairID(), pOutCard->cbCardData);
	}
	case SUB_C_OPERATE_CARD:	//操作消息
	{
		//效验消息
		ASSERT(wDataSize == sizeof(CMD_C_OperateCard));
		if (wDataSize != sizeof(CMD_C_OperateCard)) return false;

		//用户效验
		if (pIServerUserItem->GetUserStatus() != US_PLAYING) return true;

		//消息处理
		CMD_C_OperateCard * pOperateCard = (CMD_C_OperateCard *)pDataBuffer;
		return OnUserOperateCard(pIServerUserItem->GetChairID(), pOperateCard->cbOperateCode, pOperateCard->cbOperateCard);
	}
	case SUB_C_TRUSTEE:
	{
		CMD_C_Trustee *pTrustee = (CMD_C_Trustee *)pDataBuffer;
		if (wDataSize != sizeof(CMD_C_Trustee)) return false;


		m_bTrustee[pIServerUserItem->GetChairID()] = pTrustee->bTrustee;
		CMD_S_Trustee Trustee;
		Trustee.bTrustee = pTrustee->bTrustee;
		Trustee.wChairID = pIServerUserItem->GetChairID();

		RepayRecord(INVALID_CHAIR, SUB_S_TRUSTEE, &Trustee, sizeof(Trustee));
		m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_TRUSTEE, &Trustee, sizeof(Trustee));
		m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_TRUSTEE, &Trustee, sizeof(Trustee));

		return true;
	}
	case SUB_C_SWAP_MJ_VALUE:
	{
		CMD_C_SWAP_MJ *pIndex = (CMD_C_SWAP_MJ *)pDataBuffer;
		if (wDataSize != sizeof(CMD_C_SWAP_MJ)) return false;
		BYTE Reslute = 0;
		BYTE TempData = m_cbRepertoryCard[m_cbLeftCardCount - 1 - pIndex->IndexX];
		m_cbRepertoryCard[m_cbLeftCardCount - 1 - pIndex->IndexX] = m_cbRepertoryCard[m_cbLeftCardCount - 1 - pIndex->IndexY];
		m_cbRepertoryCard[m_cbLeftCardCount - 1 - pIndex->IndexY] = TempData;
		m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_SWAP_MJ_VALUE, &Reslute, sizeof(Reslute));
		m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_SWAP_MJ_VALUE, &Reslute, sizeof(Reslute));
		return true;
	}
	case SUB_C_HUOQU_PAIQIANG:
	{
		CMD_S_PAIQIANG PaiQiang = { 0 };
		PaiQiang.leftCard = m_cbLeftCardCount;
		for (BYTE i = 0; i < m_cbLeftCardCount; i++)
		{
			PaiQiang.leftCardVals[i] = m_cbRepertoryCard[m_cbLeftCardCount - 1 - i];
		}
		//CopyMemory(PaiQiang.leftCardVals, m_cbRepertoryCard, MAX_REPERTORY_MJ);
		m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_GET_MAHJONG_VALUE, &PaiQiang, m_cbLeftCardCount + 1);
		m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_GET_MAHJONG_VALUE, &PaiQiang, m_cbLeftCardCount + 1);
		return true;
	}
	default:
		return false;
	}

	return false;
}
//框架消息处理
bool CTableFrameSink::OnFrameMessage(WORD wSubCmdID, VOID * pDataBuffer, WORD wDataSize, IServerUserItem * pIServerUserItem)
{
	return false;
}

//用户断线重连
bool CTableFrameSink::OnActionUserConnect(WORD wChairID, IServerUserItem * pIServerUserItem)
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
	if (m_TabbTingCardCount[wChairID][0] > 0)
	{
		HttpTingCard(wChairID);
	}
	return true;
}

//用户坐下
bool CTableFrameSink::OnActionUserSitDown(WORD wChairID, IServerUserItem * pIServerUserItem, bool bLookonUser)
{
	return true;
}

//游戏中途旁观进入
bool CTableFrameSink::PerformLookonLogin(IServerUserItem * pIServerUserItem)
{
	CMD_S_PangGuan StatusPlay;
	memset(&StatusPlay, 0, sizeof(StatusPlay));

	//游戏房主基础配置
	CopyMemory(&StatusPlay.gameConfig, &m_gameConfig, sizeof(CMD_S_GameConfig));
	CopyMemory(StatusPlay.lUserTmpScore, m_lGameTatolScore, sizeof(m_lGameTatolScore));
	StatusPlay.cbTotalCardCount = MAX_REPERTORY_MJ;
	StatusPlay.cbLeftCardCount = m_cbLeftCardCount;
	StatusPlay.gameConfig.IsOwner = m_pITableFrame->GetPrivateTableOwnerID() == pIServerUserItem->GetUserID() ? 1 : 0;
	StatusPlay.GameStatus = m_pITableFrame->IsDrawStarted();

	if (StatusPlay.GameStatus)
	{
		//游戏变量
		StatusPlay.wBankerUser = m_wBankerUser;
		WORD wSice1 = WORD(m_lSiceCount1 & 0xffff);
		StatusPlay.lSiZi[0] = HIBYTE(wSice1);
		StatusPlay.lSiZi[1] = LOBYTE(wSice1);

		//筛子
		StatusPlay.aJingSliceNum = m_lSiceCount;
		StatusPlay.bJingSliceNum = m_lSiceCount1;

		WORD wSice = WORD(m_lSiceCount & 0xffff);
		StatusPlay.lSiZi[2] = m_bJingCardData;//HIBYTE(wSice);
		StatusPlay.lSiZi[3] = m_aJingCardData;//LOBYTE(wSice);

		CopyMemory(StatusPlay.cbDiscardCard, m_cbDiscardCard, sizeof(StatusPlay.cbDiscardCard));
		CopyMemory(StatusPlay.cbDiscardCount, m_cbDiscardCount, sizeof(StatusPlay.cbDiscardCount));
		StatusPlay.totalOptTime = 10;
		StatusPlay.leftOptTime = 0;
		//当前到谁家
		StatusPlay.wCurrentUser = (m_wCurrentUser == INVALID_CHAIR ? m_wProvideUser : m_wCurrentUser);
		WORD OldUser = 0;//定义一个最后出牌用户

		if (m_wProvideUser == m_wCurrentUser&&m_wOutCardUser == INVALID_CHAIR)//牌权是摸牌得且没出牌
		{
			if (m_wProvideUser == 0)
			{
				OldUser = 2;
			}
			else
				OldUser = m_wProvideUser - 1;
			BYTE TempIndex = 0;
			for (BYTE i = 0; i < 40; i++)
			{
				if (m_cbDiscardCard[OldUser][i] == 0)
				{
					if (i>0)
						TempIndex = i - 1;
					else      
						TempIndex = 0;
					break;
				}
			}
			StatusPlay.bPutCardData[OldUser] = m_cbDiscardCard[OldUser][TempIndex];
		}
		if (m_wProvideUser == m_wOutCardUser&& m_wCurrentUser == INVALID_CHAIR)//当有人可以碰且没有碰时候
		{
			OldUser = m_wProvideUser;
			StatusPlay.bPutCardData[OldUser] = m_cbProvideCard;
			StatusPlay.cbDiscardCard[OldUser][StatusPlay.cbDiscardCount[OldUser]++] = m_cbProvideCard;
		}

		for (BYTE i = 0; i < GAME_PLAYER; i++)
		{
			if (bIsTwoPlayer && i == 1)continue;
			StatusPlay.cbCardCount[i] = m_GameLogic.GetCardCount(m_cbCardIndex[i]);
		}
		//组合扑克
		CopyMemory(StatusPlay.WeaveItemArray, m_WeaveItemArray, sizeof(m_WeaveItemArray));
		CopyMemory(StatusPlay.cbWeaveCount, m_cbWeaveItemCount, sizeof(m_cbWeaveItemCount));
	}
	return m_pITableFrame->SendUserItemData(pIServerUserItem, SUB_S_PANGGUAN, &StatusPlay, sizeof(StatusPlay));
}

//用户起来
bool CTableFrameSink::OnActionUserStandUp(WORD wChairID, IServerUserItem * pIServerUserItem, bool bLookonUser)
{
	//庄家设置
	if (bLookonUser == false && !QueryUseTemporaryScore())
	{
		m_bTrustee[wChairID] = false;
		CMD_S_Trustee Trustee;
		Trustee.bTrustee = false;
		Trustee.wChairID = wChairID;

		RepayRecord(INVALID_CHAIR, SUB_S_TRUSTEE, &Trustee, sizeof(Trustee));
		m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_TRUSTEE, &Trustee, sizeof(Trustee));
		m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_TRUSTEE, &Trustee, sizeof(Trustee));
	}

	return true;
}

//用户出牌
bool CTableFrameSink::OnUserOutCard(WORD wChairID, BYTE	cbCardData, bool isTing)
{
	//效验状态
	ASSERT(m_pITableFrame->GetGameStatus() == GS_MJ_PLAY);
	if (m_pITableFrame->GetGameStatus() != GS_MJ_PLAY) return true;

	//错误断言
	ASSERT(wChairID == m_wCurrentUser);
	ASSERT(m_GameLogic.IsValidCard(cbCardData) == true);

	//效验参数
	if (bIsTwoPlayer && wChairID == 1)return false;
	if (wChairID != m_wCurrentUser) return false;
	if (m_GameLogic.IsValidCard(cbCardData) == false) return false;
	if ((m_GameLogic.GetCardCount(m_cbCardIndex[wChairID]) - 2) % 3 != 0)
	{
		return false;
	}
	//删除扑克
	if (m_GameLogic.RemoveCard(m_cbCardIndex[wChairID], cbCardData) == false)
	{
		ASSERT(FALSE);
		return false;
	}
	//是否打出的是精牌
	if (cbCardData==m_aJingCardData)
	{
		m_TempJingScore[wChairID] += 2;
	}
	if (cbCardData==m_bJingCardData)
	{
		m_TempJingScore[wChairID] ++;
	}
	
	//清空过胡记录
	ZeroMemory(&m_GuoHu[wChairID], sizeof(m_GuoHu[wChairID]));
	m_GuoHuCount[wChairID] = 0;
	m_IsGH[wChairID] = false;

	//清空本人记忆库数据
	ZeroMemory(&m_cbLastDisCardData[wChairID], sizeof(m_cbLastDisCardData[wChairID]));
	m_cbLastDisCount[wChairID] = 0;

	//设置变量
	m_bGangOutStatus = false;
	m_bSendStatus = true;
	m_cbUserAction[wChairID] = WIK_NULL;
	m_cbPerformAction[wChairID] = WIK_NULL;

	//出牌记录
	m_cbOutCardCount++;

	m_wOutCardUser = wChairID;		//记录出牌人
	m_cbOutCardData = cbCardData;		//记录出牌数据

	//听牌不能计算过胡
	if (!isTing)
	{
		if (m_GuoHuCount[wChairID] > 13)
		{
			CString cstr = L"";
			cstr.Format(L"麻将过胡数据出问题了");
			CTraceService::TraceString(cstr, TraceLevel_Normal);
			m_GuoHuCount[wChairID] = 0;
		}
		m_GuoHu[wChairID][m_GuoHuCount[wChairID]++] = cbCardData; //不能胡的牌
	}

	//构造数据
	CMD_S_OutCard OutCard;
	OutCard.wOutCardUser = wChairID;
	OutCard.cbOutCardData = cbCardData;
	OutCard.bOptType = 0;

	//听牌
	OutTingCard(wChairID, m_GameLogic.SwitchToCardIndex(m_cbOutCardData),false);
	if (m_TabbTingCardData[wChairID][0][0] > 0)
		BaoTing[wChairID] = true;
	else
		BaoTing[wChairID] = false;

	RepayRecord(INVALID_CHAIR, SUB_S_OUT_CARD, &OutCard, sizeof(OutCard));

	//发送消息

	m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_OUT_CARD, &OutCard, sizeof(OutCard));
	m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_OUT_CARD, &OutCard, sizeof(OutCard));

	m_wProvideUser = wChairID;
	m_cbProvideCard = cbCardData;

	//用户切换
	//m_wCurrentUser = (wChairID + 1) % GAME_PLAYER;
	//if (bIsTwoPlayer && m_wCurrentUser == 1)m_wCurrentUser++;
	m_wCurrentUser = (wChairID + 1) % m_userCount;
	if (bIsTwoPlayer && m_wCurrentUser == 1)m_wCurrentUser++;

	//响应判断
	bool bAroseAction = false;

	bAroseAction = EstimateUserRespond(wChairID, cbCardData, EstimatKind_OutCard);

	//派发扑克
	if (bAroseAction == false)
		DispatchCardData(m_wCurrentUser);
	return true;

}

//用户操作
bool CTableFrameSink::OnUserOperateCard(WORD wChairID, int cbOperateCode, BYTE cbOperateCard)
{
	//效验状态
	ASSERT(m_pITableFrame->GetGameStatus() == GS_MJ_PLAY);
	if (m_pITableFrame->GetGameStatus() != GS_MJ_PLAY)
		return true;
	//效验用户
	if ((wChairID != m_wCurrentUser) && (m_wCurrentUser != INVALID_CHAIR))
		return true;

	int FanKuiAction = WIK_NULL;


	//如果是抢杠胡就把吃胡改成自摸
	WORD TempProvideUser = m_wProvideUser;
	if (m_QiangGangHu)
	{
		m_wProvideUser = wChairID;
		m_wCurrentUser = wChairID;
	}

	//被动动作
	if (m_wCurrentUser == INVALID_CHAIR&&wChairID != m_wProvideUser)//表示有人出牌后，下一个人还未摸牌这段时间内，有人对上一张出牌有吃胡、杠、碰等操作
	{
		//效验状态
		if (m_bResponse[wChairID] == true)
			return true;
		if ((cbOperateCode != WIK_NULL) && ((m_cbUserAction[wChairID] & cbOperateCode) == 0))
			return true;
		//变量定义
		WORD wTargetUser = wChairID;
		int cbTargetAction = cbOperateCode;

		if (cbOperateCode == WIK_NULL)
		{
			m_cbLastDisCardData[wChairID][m_cbLastDisCount[wChairID]++] = m_cbProvideCard;
			//过胡数据增加
			if (m_cbUserAction[wChairID] & WIK_CHI_HU)
			{
				m_isDianguo[wChairID] = true;
				if (m_GuoHuCount[wChairID] > 13)
				{
					CString cstr = L"";
					cstr.Format(L"麻将过胡数据出问题了");
					CTraceService::TraceString(cstr, TraceLevel_Normal);
					m_GuoHuCount[wChairID] = 0;
				}
				m_GuoHu[wChairID][m_GuoHuCount[wChairID]++] = m_cbProvideCard;
				m_GangKai = 0;

				m_IsGH[wChairID] = true;
			}
		}
		//设置变量
		m_bResponse[wChairID] = true;
		m_cbPerformAction[wChairID] = cbOperateCode;
		m_cbOperateCard[wChairID] = cbOperateCard;

		//动作优先级
	
		WORD TempUser = m_wProvideUser;

		for (WORD j = 0; j < GAME_PLAYER; j++)
		{
			if (bIsTwoPlayer && j == 1)continue;
			TempUser = (TempUser + 1) % GAME_PLAYER;
			if (TempUser == wChairID)continue;
			//获取动作
			int cbUserAction = (m_bResponse[TempUser] == false) ? m_cbUserAction[TempUser] : m_cbPerformAction[TempUser];
			//优先级别
			BYTE cbUserActionRank = m_GameLogic.GetUserActionRank(cbUserAction);
			BYTE cbTargetActionRank = m_GameLogic.GetUserActionRank(cbOperateCode);
			//动作判断
			if (cbUserActionRank > cbTargetActionRank)
			{
				wTargetUser = TempUser;
				cbTargetAction = cbUserAction;
			}

			if (m_FZ == 1 && cbTargetActionRank == 5 && cbUserActionRank == cbTargetActionRank)
			{
				if (m_bResponse[wTargetUser] == true)
				{
					wTargetUser = TempUser;
					cbTargetAction = cbUserAction;
					m_IsDuoXiang = true;
				}
				else
				{
					return true;
				}

			}
		}
	
	
		if (m_bResponse[wTargetUser] == false)//如果有玩家得操作级别更高，还没操作就需要等别人先确认
		{
			return true;
		}

		//变量定义
		BYTE cbTargetCard = m_cbOperateCard[wTargetUser];

		if (cbOperateCode == WIK_NULL && cbTargetAction == WIK_NULL)
		{
			CMD_S_OperateResult OperateResult = { 0 };
			OperateResult.wOperateUser = wChairID;
			OperateResult.cbOperateCode = WIK_NULL;
			OperateResult.cbActionMask = WIK_NULL;
			RepayRecord(INVALID_CHAIR, SUB_S_OPERATE_RESULT, &OperateResult, sizeof(OperateResult));

			//用户状态
			ZeroMemory(m_bResponse, sizeof(m_bResponse));
			ZeroMemory(m_cbUserAction, sizeof(m_cbUserAction));
			ZeroMemory(m_cbOperateCard, sizeof(m_cbOperateCard));
			ZeroMemory(m_cbPerformAction, sizeof(m_cbPerformAction));

			//抢杠胡不抢
			bool isBuGang = false;
			for (BYTE i = 0; i < m_cbWeaveItemCount[m_wProvideUser]; i++)
			{
				if (m_WeaveItemArray[m_wProvideUser][i].cbCenterCard == m_cbProvideCard && m_WeaveItemArray[m_wProvideUser][i].cbWeaveKind == WIK_BU_GANG)
				{
					isBuGang = true;
					break;
				}
			}

			if (m_bGangOutStatus && isBuGang)//抢杠胡不抢
			{

				CMD_S_GangScore gs;
				ZeroMemory(&gs, sizeof(gs));
				gs.wChairId = m_wProvideUser;
				gs.cbOperateCode = WIK_BU_GANG;
				BYTE FanShu = 0;
				int TempScore = 0;
				for (BYTE i = 0; i < GAME_PLAYER; i++)
				{
					if (i == m_wProvideUser)continue;

					gs.lGangScore[i] -= m_gameConfig.wDiScore * 5;

					m_lGameScore[i] += gs.lGangScore[i];
					m_lGameTatolScore[i] += gs.lGangScore[i];
					gs.cbWanJiaScore[i] = m_lGameTatolScore[i];
					TempScore -= gs.lGangScore[i];
				}
				gs.lGangScore[m_wProvideUser] += TempScore;
				m_lGameScore[m_wProvideUser] += gs.lGangScore[m_wProvideUser];
				m_lGameTatolScore[m_wProvideUser] += gs.lGangScore[m_wProvideUser];
				gs.cbWanJiaScore[m_wProvideUser] = m_lGameTatolScore[m_wProvideUser];

				m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_GANG_SCORE, &gs, sizeof(gs));
				m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_GANG_SCORE, &gs, sizeof(gs));

				for (BYTE i = 0; i < GAME_PLAYER; i++)
				{
					if (bIsTwoPlayer && i == 1)continue;
					gs.cbWanJiaScore[i] = m_lGameScore[i];
				}
				RepayRecord(INVALID_CHAIR, SUB_S_GANG_SCORE, &gs, sizeof(gs));

				m_cbMingGang[m_wProvideUser]++;
				DispatchCardData(m_wProvideUser, true);
				return true;
			}
			//发送扑克
			if (m_wCurrentUser == INVALID_CHAIR)
				DispatchCardData(m_wResumeUser);
			return true;
		}
		//出牌变量
		m_cbOutCardData = 0;
		m_bSendStatus = true;
		m_wOutCardUser = INVALID_CHAIR;
		//组合扑克
		if (cbTargetAction&(WIK_PENG | WIK_MING_GANG | WIK_LEFT | WIK_CENTER | WIK_RIGHT))
		{
			ASSERT(m_cbWeaveItemCount[wTargetUser] < 4);
			WORD wIndex = m_cbWeaveItemCount[wTargetUser]++;
			m_WeaveItemArray[wTargetUser][wIndex].cbPublicCard = TRUE;
			m_WeaveItemArray[wTargetUser][wIndex].cbCenterCard = cbTargetCard;
			m_WeaveItemArray[wTargetUser][wIndex].cbWeaveKind = cbTargetAction;
			m_WeaveItemArray[wTargetUser][wIndex].wProvideUser = (m_wProvideUser == INVALID_CHAIR) ? wTargetUser : m_wProvideUser;
		}
		//删除操作
		switch (cbTargetAction)
		{
		case WIK_PENG:		//碰牌操作
		{
			//用户状态
			ZeroMemory(m_bResponse, sizeof(m_bResponse));
			ZeroMemory(m_cbUserAction, sizeof(m_cbUserAction));
			ZeroMemory(m_cbOperateCard, sizeof(m_cbOperateCard));
			ZeroMemory(m_cbPerformAction, sizeof(m_cbPerformAction));
			//删除扑克
			if (m_cbCardIndex[wTargetUser][m_GameLogic.SwitchToCardIndex(m_cbProvideCard)] < 2)//手里面碰的这张牌小于2
			{
				return false;
			}
			BYTE cbRemoveCard[] = { m_cbProvideCard, m_cbProvideCard };

			VERIFY(m_GameLogic.RemoveCard(m_cbCardIndex[wTargetUser], cbRemoveCard, 2));

			//立即算这个组合的精分
			for (size_t i = 0; i < 2; i++)
			{
				if (cbRemoveCard[i] == m_aJingCardData)m_TempJingScore[wTargetUser] += 2;
				if (cbRemoveCard[i] == m_bJingCardData)m_TempJingScore[wTargetUser] += 1;
			}

			Grab(wTargetUser, m_wProvideUser, m_cbProvideCard);
			
			break;
		}
		/*
		case WIK_LEFT:	//左吃
		{
			
			//用户状态
			ZeroMemory(m_bResponse, sizeof(m_bResponse));
			ZeroMemory(m_cbUserAction, sizeof(m_cbUserAction));
			ZeroMemory(m_cbOperateCard, sizeof(m_cbOperateCard));
			ZeroMemory(m_cbPerformAction, sizeof(m_cbPerformAction));

			// 左吃逻辑：需要删除后两张牌（如吃1万，需要删除2万和3万）
			BYTE cbCurrentIndex = m_GameLogic.SwitchToCardIndex(m_cbProvideCard);

			// 边界检查
			if (cbCurrentIndex % 9 > 6) // 检查数值边界（7,8,9不能左吃）
			{
				ASSERT(FALSE);
				return false;
			}

			// 确定要删除的牌（后两张）
			BYTE cbRemoveCards[2] = 
			{
				m_GameLogic.SwitchToCardData(cbCurrentIndex + 1),
				m_GameLogic.SwitchToCardData(cbCurrentIndex + 2)
			};

			// 验证要删除的牌是否有效且在手牌中
			for (BYTE i = 0; i < 2; i++)
			{
				if (!m_GameLogic.IsValidCard(cbRemoveCards[i]))
				{
					ASSERT(FALSE);
					return false;
				}

				BYTE cbIndex = m_GameLogic.SwitchToCardIndex(cbRemoveCards[i]);
				if (m_cbCardIndex[wTargetUser][cbIndex] == 0)
				{
					ASSERT(FALSE);
					return false;
				}
			}

			// 删除吃牌所需的手牌
			if (!m_GameLogic.RemoveCard(m_cbCardIndex[wTargetUser], cbRemoveCards, 2))
			{
				ASSERT(FALSE);
				return false;
			}

			break;
		}
		case WIK_CENTER:	//中吃
		{
			
			//用户状态
			ZeroMemory(m_bResponse, sizeof(m_bResponse));
			ZeroMemory(m_cbUserAction, sizeof(m_cbUserAction));
			ZeroMemory(m_cbOperateCard, sizeof(m_cbOperateCard));
			ZeroMemory(m_cbPerformAction, sizeof(m_cbPerformAction));

			// 中吃逻辑：需要删除第1和第3张牌（如吃2万，需要删除1万和3万）
			BYTE cbCurrentIndex = m_GameLogic.SwitchToCardIndex(m_cbProvideCard);

			// 边界检查
			BYTE cbValueIndex = cbCurrentIndex % 9;
			if (cbValueIndex < 1 || cbValueIndex > 7) // 检查数值边界（1和9不能中吃）
			{
				ASSERT(FALSE);
				return false;
			}

			// 确定要删除的牌（前一张和后一张）
			BYTE cbRemoveCards[2] = {
				m_GameLogic.SwitchToCardData(cbCurrentIndex - 1),
				m_GameLogic.SwitchToCardData(cbCurrentIndex + 1)
			};

			// 验证要删除的牌是否有效且在手牌中
			for (BYTE i = 0; i < 2; i++)
			{
				if (!m_GameLogic.IsValidCard(cbRemoveCards[i]))
				{
					ASSERT(FALSE);
					return false;
				}

				BYTE cbIndex = m_GameLogic.SwitchToCardIndex(cbRemoveCards[i]);
				if (m_cbCardIndex[wTargetUser][cbIndex] == 0)
				{
					ASSERT(FALSE);
					return false;
				}
			}

			// 删除吃牌所需的手牌
			if (!m_GameLogic.RemoveCard(m_cbCardIndex[wTargetUser], cbRemoveCards, 2))
			{
				ASSERT(FALSE);
				return false;
			}

			break;
		}
		case WIK_RIGHT:	//右吃
		{

			//用户状态
			ZeroMemory(m_bResponse, sizeof(m_bResponse));
			ZeroMemory(m_cbUserAction, sizeof(m_cbUserAction));
			ZeroMemory(m_cbOperateCard, sizeof(m_cbOperateCard));
			ZeroMemory(m_cbPerformAction, sizeof(m_cbPerformAction));

			// 右吃逻辑：需要删除前两张牌（如吃3万，需要删除1万和2万）
			BYTE cbCurrentIndex = m_GameLogic.SwitchToCardIndex(m_cbProvideCard);

			// 边界检查
			if (cbCurrentIndex % 9 < 2) // 检查数值边界（1,2不能右吃）
			{
				ASSERT(FALSE);
				return false;
			}

			// 确定要删除的牌（前两张）
			BYTE cbRemoveCards[2] = {
				m_GameLogic.SwitchToCardData(cbCurrentIndex - 2),
				m_GameLogic.SwitchToCardData(cbCurrentIndex - 1)
			};

			// 验证要删除的牌是否有效且在手牌中
			for (BYTE i = 0; i < 2; i++)
			{
				if (!m_GameLogic.IsValidCard(cbRemoveCards[i]))
				{
					ASSERT(FALSE);
					return false;
				}

				BYTE cbIndex = m_GameLogic.SwitchToCardIndex(cbRemoveCards[i]);
				if (m_cbCardIndex[wTargetUser][cbIndex] == 0)
				{
					ASSERT(FALSE);
					return false;
				}
			}

			// 删除吃牌所需的手牌
			if (!m_GameLogic.RemoveCard(m_cbCardIndex[wTargetUser], cbRemoveCards, 2))
			{
				ASSERT(FALSE);
				return false;
			}

			break;
		}
		*/
		case WIK_LEFT:	//左吃
		{
			//用户状态
			ZeroMemory(m_bResponse, sizeof(m_bResponse));
			ZeroMemory(m_cbUserAction, sizeof(m_cbUserAction));
			ZeroMemory(m_cbOperateCard, sizeof(m_cbOperateCard));
			ZeroMemory(m_cbPerformAction, sizeof(m_cbPerformAction));

			// 左吃逻辑
			BYTE cbCurrentIndex = m_GameLogic.SwitchToCardIndex(m_cbProvideCard);

			// 特殊处理东南西北字牌
			bool isWindCard = (cbCurrentIndex >= 27 && cbCurrentIndex <= 30);
			BYTE cbRemoveCards[2] = { 0 };

			if (isWindCard) {
				// 东南西北的特殊吃牌规则 - 左吃要求当前牌是组合的第一张
				if (!GetWindEatCards(cbCurrentIndex, WIK_LEFT, cbRemoveCards)) {
					ASSERT(FALSE);
					return false;
				}
			}
			else {
				// 原有的数字牌逻辑
				// 边界检查
				if (cbCurrentIndex % 9 > 6) // 检查数值边界（7,8,9不能左吃）
				{
					ASSERT(FALSE);
					return false;
				}

				// 确定要删除的牌（后两张）
				cbRemoveCards[0] = m_GameLogic.SwitchToCardData(cbCurrentIndex + 1);
				cbRemoveCards[1] = m_GameLogic.SwitchToCardData(cbCurrentIndex + 2);
			}

			// 验证要删除的牌是否有效且在手牌中
			for (BYTE i = 0; i < 2; i++)
			{
				if (!m_GameLogic.IsValidCard(cbRemoveCards[i]))
				{
					ASSERT(FALSE);
					return false;
				}

				BYTE cbIndex = m_GameLogic.SwitchToCardIndex(cbRemoveCards[i]);
				if (m_cbCardIndex[wTargetUser][cbIndex] == 0)
				{
					ASSERT(FALSE);
					return false;
				}
			}

			// 删除吃牌所需的手牌
			if (!m_GameLogic.RemoveCard(m_cbCardIndex[wTargetUser], cbRemoveCards, 2))
			{
				ASSERT(FALSE);
				return false;
			}
			//立即算这个组合的精分
			for (size_t i = 0; i < 2; i++)
			{
				if (cbRemoveCards[i] == m_aJingCardData)m_TempJingScore[wTargetUser] += 2;
				if (cbRemoveCards[i] == m_bJingCardData)m_TempJingScore[wTargetUser] += 1;
			}
			Grab(wTargetUser, m_wProvideUser, m_cbProvideCard);
			break;
		}
		case WIK_CENTER:	//中吃
		{
			//用户状态
			ZeroMemory(m_bResponse, sizeof(m_bResponse));
			ZeroMemory(m_cbUserAction, sizeof(m_cbUserAction));
			ZeroMemory(m_cbOperateCard, sizeof(m_cbOperateCard));
			ZeroMemory(m_cbPerformAction, sizeof(m_cbPerformAction));

			// 中吃逻辑
			BYTE cbCurrentIndex = m_GameLogic.SwitchToCardIndex(m_cbProvideCard);

			// 特殊处理东南西北字牌
			bool isWindCard = (cbCurrentIndex >= 27 && cbCurrentIndex <= 30);
			BYTE cbRemoveCards[2] = { 0 };

			if (isWindCard) {
				// 东南西北的特殊吃牌规则 - 中吃要求当前牌是组合的第二张
				if (!GetWindEatCards(cbCurrentIndex, WIK_CENTER, cbRemoveCards)) {
					ASSERT(FALSE);
					return false;
				}
			}
			else {
				// 原有的数字牌逻辑
				// 边界检查
				BYTE cbValueIndex = cbCurrentIndex % 9;
				if (cbValueIndex < 1 || cbValueIndex > 7) // 检查数值边界（1和9不能中吃）
				{
					ASSERT(FALSE);
					return false;
				}

				// 确定要删除的牌（前一张和后一张）
				cbRemoveCards[0] = m_GameLogic.SwitchToCardData(cbCurrentIndex - 1);
				cbRemoveCards[1] = m_GameLogic.SwitchToCardData(cbCurrentIndex + 1);
			}

			// 验证要删除的牌是否有效且在手牌中
			for (BYTE i = 0; i < 2; i++)
			{
				if (!m_GameLogic.IsValidCard(cbRemoveCards[i]))
				{
					ASSERT(FALSE);
					return false;
				}

				BYTE cbIndex = m_GameLogic.SwitchToCardIndex(cbRemoveCards[i]);
				if (m_cbCardIndex[wTargetUser][cbIndex] == 0)
				{
					ASSERT(FALSE);
					return false;
				}
			}

			// 删除吃牌所需的手牌
			if (!m_GameLogic.RemoveCard(m_cbCardIndex[wTargetUser], cbRemoveCards, 2))
			{
				ASSERT(FALSE);
				return false;
			}
			//立即算这个组合的精分
			for (size_t i = 0; i < 2; i++)
			{
				if (cbRemoveCards[i] == m_aJingCardData)m_TempJingScore[wTargetUser] += 2;
				if (cbRemoveCards[i] == m_bJingCardData)m_TempJingScore[wTargetUser] += 1;
			}
			Grab(wTargetUser, m_wProvideUser, m_cbProvideCard);
			break;
		}
		case WIK_RIGHT:	//右吃
		{
			//用户状态
			ZeroMemory(m_bResponse, sizeof(m_bResponse));
			ZeroMemory(m_cbUserAction, sizeof(m_cbUserAction));
			ZeroMemory(m_cbOperateCard, sizeof(m_cbOperateCard));
			ZeroMemory(m_cbPerformAction, sizeof(m_cbPerformAction));

			// 右吃逻辑
			BYTE cbCurrentIndex = m_GameLogic.SwitchToCardIndex(m_cbProvideCard);

			// 特殊处理东南西北字牌
			bool isWindCard = (cbCurrentIndex >= 27 && cbCurrentIndex <= 30);
			BYTE cbRemoveCards[2] = { 0 };

			if (isWindCard) {
				// 东南西北的特殊吃牌规则 - 右吃要求当前牌是组合的第三张
				if (!GetWindEatCards(cbCurrentIndex, WIK_RIGHT, cbRemoveCards)) {
					ASSERT(FALSE);
					return false;
				}
			}
			else {
				// 原有的数字牌逻辑
				// 边界检查
				if (cbCurrentIndex % 9 < 2) // 检查数值边界（1,2不能右吃）
				{
					ASSERT(FALSE);
					return false;
				}

				// 确定要删除的牌（前两张）
				cbRemoveCards[0] = m_GameLogic.SwitchToCardData(cbCurrentIndex - 2);
				cbRemoveCards[1] = m_GameLogic.SwitchToCardData(cbCurrentIndex - 1);
			}

			// 验证要删除的牌是否有效且在手牌中
			for (BYTE i = 0; i < 2; i++)
			{
				if (!m_GameLogic.IsValidCard(cbRemoveCards[i]))
				{
					ASSERT(FALSE);
					return false;
				}

				BYTE cbIndex = m_GameLogic.SwitchToCardIndex(cbRemoveCards[i]);
				if (m_cbCardIndex[wTargetUser][cbIndex] == 0)
				{
					ASSERT(FALSE);
					return false;
				}
			}

			// 删除吃牌所需的手牌
			if (!m_GameLogic.RemoveCard(m_cbCardIndex[wTargetUser], cbRemoveCards, 2))
			{
				ASSERT(FALSE);
				return false;
			}
			//立即算这个组合的精分
			for (size_t i = 0; i < 2; i++)
			{
				if (cbRemoveCards[i] == m_aJingCardData)m_TempJingScore[wTargetUser] += 2;
				if (cbRemoveCards[i] == m_bJingCardData)m_TempJingScore[wTargetUser] += 1;
			}
			Grab(wTargetUser, m_wProvideUser, m_cbProvideCard);
			break;
		}
		case WIK_MING_GANG:		//明杠牌操作
		{
			//用户状态
			ZeroMemory(m_bResponse, sizeof(m_bResponse));
			ZeroMemory(m_cbUserAction, sizeof(m_cbUserAction));
			ZeroMemory(m_cbOperateCard, sizeof(m_cbOperateCard));
			ZeroMemory(m_cbPerformAction, sizeof(m_cbPerformAction));
			if (m_cbCardIndex[wTargetUser][m_GameLogic.SwitchToCardIndex(m_cbProvideCard)] != 3)
			{
				return false;
			}
			BYTE cbRemoveCard[] = { m_cbProvideCard, m_cbProvideCard, m_cbProvideCard };
			VERIFY(m_GameLogic.RemoveCard(m_cbCardIndex[wTargetUser], cbRemoveCard, CountArray(cbRemoveCard)));
			//立即算这个组合的精分
			if (m_cbProvideCard == m_bJingCardData)m_TempJingScore[wTargetUser] += 3;
			Grab(wTargetUser, m_wProvideUser, m_cbProvideCard);
			if (m_JingDiao)
				m_ShuangGangDiao++;
			break;
		}
		case WIK_CHI_HU:
		{
			if (!bIsTwoPlayer)//非两人模式，看是否有人点了杠
			{
				for (WORD j = 0; j < m_userCount; j++)
				{
					//自己点杠了														    //没来得及点杠但是手里有牌可以杠
					if ((m_bResponse[j] == true && m_cbPerformAction[j] == WIK_MING_GANG)  /*||   m_cbCardIndex[j][m_GameLogic.SwitchToCardIndex(m_cbProvideCard)] == 3*/)
					{
						WORD wIndex = m_cbWeaveItemCount[j]++;
						m_WeaveItemArray[j][wIndex].cbPublicCard = TRUE;
						m_WeaveItemArray[j][wIndex].cbCenterCard = cbTargetCard;
						m_WeaveItemArray[j][wIndex].cbWeaveKind = WIK_MING_GANG;
						m_WeaveItemArray[j][wIndex].wProvideUser = (m_wProvideUser == INVALID_CHAIR) ? wTargetUser : m_wProvideUser;

						//删除杠牌玩家的扑克 
						if (m_cbCardIndex[j][m_GameLogic.SwitchToCardIndex(cbTargetCard)] != 3)
						{
							return false;
						}
						BYTE cbRemoveCard[] = { cbTargetCard, cbTargetCard, cbTargetCard };
						VERIFY(m_GameLogic.RemoveCard(m_cbCardIndex[j], cbRemoveCard, CountArray(cbRemoveCard)));

						//发送给前端消息
						HttpUserOperate(j, m_wProvideUser, WIK_MING_GANG, cbTargetCard, WIK_NULL, cbRemoveCard);

						//计算杠牌积分 
						m_cbMingGang[j]++;
						OperateScoreChanges(j, m_wProvideUser, WIK_MING_GANG);
					}

				}

			}

			// --- 新增：检查是否有玩家可以杠但没点击，需要等待操作 ---
			bool bHasPotentialGang = false;
			for (WORD j = 0; j < m_userCount; j++)
			{
				// 跳过胡牌玩家和出牌玩家
				if (j == wTargetUser || j == m_wProvideUser) continue;

				// 检查是否有玩家可以杠但还没点击
				if (!m_bResponse[j] && m_cbCardIndex[j][m_GameLogic.SwitchToCardIndex(m_cbProvideCard)] == 3)
				{
					bHasPotentialGang = true;
					break;
				}
			}

			// 如果有玩家可以杠但还没操作，等待他们操作
			if (bHasPotentialGang)
			{
				return true; // 等待玩家操作
			}



			bool TingNum = false;
			if (m_TabbTingCardCount[wChairID][m_TabbOutCardCout[wChairID]] == 255)
			{
				TingNum = true;
			}
			bool IsDiHu = true;
			int TempAction;
			BYTE TempCardData = cbTargetCard;
			
			for (BYTE i = 0; i < m_userCount; i++)
			{
				int chr = 0;
				if (bIsTwoPlayer && i == 1)continue;
				if (i == m_wProvideUser)continue;
				if (m_cbPerformAction[i] == WIK_CHI_HU)
				{
					//砍胡判断
					//int chr;
					if (m_FZ == 0)//比精
						m_cbUserAction[i] |= m_GameLogic.AnalyseChiHuCard(m_cbCardIndex[i], m_WeaveItemArray[i], m_cbWeaveItemCount[i], m_cbProvideCard, chr, m_aJingCardData, m_bJingCardData, m_JingDiao, false, TingNum);
					else
						m_cbUserAction[i] |= m_GameLogic.AnalyseDianPaoChiHuCard(m_bIsZiKeChengShun, m_cbCardIndex[i], m_WeaveItemArray[i], m_cbWeaveItemCount[i], m_cbProvideCard, chr, BaoTing[i]);
					TempAction = m_cbUserAction[i];
					if (TempAction == WIK_NULL)
					{
						ASSERT(false);
						return false;
					}

					//测试
					//chr = CHR_QING_YISE | CHR_DA_QI_DUI;
					//测试

					m_HuPai[i]++;
					b_HuPai[i] = TRUE;

					//乐安麻将没有混一色
					if (chr & CHR_HUN_YISE)
					{
						chr &= ~CHR_HUN_YISE;
					}

					m_HuPaiPaiXing[i] = chr;

					if (!m_bIsTianDiHu)
					{
						IsDiHu = false;
					}

					for (size_t j = 0; j < m_userCount; j++)
					{
						if (j == m_wBankerUser || (j == 1 && bIsTwoPlayer)) continue;
						if (m_cbDiscardCount[j] != 0)
						{
							IsDiHu = false;
						}
					}

					if (m_cbDiscardCount[i] != 1)
					{
						IsDiHu = false;
					}
					if (IsDiHu)
					{
						m_HuPaiPaiXing[i] = CHR_DI_HU;
					}


					if (m_bGangOutStatus)
					{
						//	ChiHu.wChiHuUser[i] |= CHR_QIANG_GANG_HU;
					}
					/*if (m_GangKai)
					{
						m_HuPaiPaiXing[i] |= CHR_GANGSHANG_KAIHUA;
					}*/
					HuGameScore(i, m_wProvideUser, chr, IsDiHu);
				}
			}
			ZeroMemory(m_bResponse, sizeof(m_bResponse));
			ZeroMemory(m_cbUserAction, sizeof(m_cbUserAction));
			ZeroMemory(m_cbOperateCard, sizeof(m_cbOperateCard));
			ZeroMemory(m_cbPerformAction, sizeof(m_cbPerformAction));

			//RepayRecord(INVALID_CHAIR, SUB_S_CHI_HU, &ChiHu, sizeof(ChiHu));
			////发送消息
			//m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_CHI_HU, &ChiHu, sizeof(ChiHu));
			//m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_CHI_HU, &ChiHu, sizeof(ChiHu));
			
			WORD  Temp = (m_wProvideUser == INVALID_CHAIR) ? wTargetUser : m_wProvideUser;
			HttpUserOperate(wTargetUser, Temp, cbTargetAction, cbTargetCard, WIK_CHI_HU);

			OnEventGameConclude(wTargetUser, NULL, GER_NORMAL);

			return true;
		}
		default:
			ASSERT(FALSE);
			return false;
		}

		//构造结果
		CMD_S_OperateResult OperateResult;
		memset(&OperateResult, 0, sizeof(OperateResult));
		OperateResult.wOperateUser = wTargetUser;
		OperateResult.cbOperateCard = cbTargetCard;
		OperateResult.cbOperateCode = cbTargetAction;
		OperateResult.wProvideUser = (m_wProvideUser == INVALID_CHAIR) ? wTargetUser : m_wProvideUser;
		
		if (OperateResult.cbOperateCode == WIK_MING_GANG)
		{
			BYTE Temp[3] = { cbTargetCard, cbTargetCard, cbTargetCard };
			CopyMemory(OperateResult.cbActionCard, Temp, sizeof(OperateResult.cbActionCard));
		}

		if (OperateResult.cbOperateCode == WIK_PENG || OperateResult.cbOperateCode == WIK_LEFT || OperateResult.cbOperateCode == WIK_RIGHT || OperateResult.cbOperateCode ==WIK_CENTER )
		{
			//听牌函数
			TingCard(wTargetUser,false);

			//杠牌分析

			tagGangCardResult GangCardResult;
			OperateResult.cbActionMask |= m_GameLogic.AnalyseGangCard(m_cbCardIndex[wTargetUser], m_WeaveItemArray[wTargetUser], m_cbWeaveItemCount[wTargetUser], GangCardResult, 0, m_GuoGang[wTargetUser]);
			if (GangCardResult.cbCardCount > 0)
			{
				for (int i = 0; i < GangCardResult.cbCardCount; i++)
				{
					if (GangCardResult.cbCardData[i] == (cbTargetCard | 0x40))
					{
						m_GuoGang[wTargetUser][m_GuoGangCount[wTargetUser]++] = cbTargetCard;
						if (GangCardResult.cbCardCount == 1) OperateResult.cbActionMask = OperateResult.cbActionMask &(~WIK_BU_GANG);
					}
					else
					{
						OperateResult.cbActionCard[i] = GangCardResult.cbCardData[i];
					}
				}
			}
		}
		
		RepayRecord(INVALID_CHAIR, SUB_S_OPERATE_RESULT, &OperateResult, sizeof(OperateResult));
		//发送消息
		m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_OPERATE_RESULT, &OperateResult, sizeof(OperateResult));
		m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_OPERATE_RESULT, &OperateResult, sizeof(OperateResult));
		  

		//设置用户
		m_wCurrentUser = wTargetUser;
		//杠牌处理
		if (cbTargetAction == WIK_MING_GANG)
		{
			//发送信息
			m_wDianGangUser = m_wProvideUser;
			OperateScoreChanges(wTargetUser, m_wProvideUser, WIK_MING_GANG);
			m_cbMingGang[wTargetUser]++;

			//DispatchCardData(wTargetUser, true);
			DispatchCardData(wTargetUser, true,false,true);//杠开
		}
		

		//碰、吃牌后进行听牌分析
		if (cbTargetAction == WIK_PENG || OperateResult.cbOperateCode == WIK_LEFT || OperateResult.cbOperateCode == WIK_CENTER || OperateResult.cbOperateCode == WIK_RIGHT)
		{
			TingCard(wTargetUser,false);

			if (m_TabbOutCardCout[wTargetUser] > 0)
			{
				HttpTingCard(wTargetUser);
			}
		}
		return true;
	}

	//主动动作
	if (m_wCurrentUser == wChairID) //如果是摸牌用户的操作，比如自摸或者自杠,或者报听
	{

		if (cbOperateCode == WIK_NULL)
		{
			CMD_S_OperateResult OperateResult = { 0 };
			OperateResult.wOperateUser = wChairID;
			OperateResult.cbOperateCode = WIK_NULL;
			OperateResult.cbActionMask = WIK_NULL;
			RepayRecord(INVALID_CHAIR, SUB_S_OPERATE_RESULT, &OperateResult, sizeof(OperateResult));
		}

		//设置变量
		m_bSendStatus = true;
		//m_bEnjoinChiHu[m_wCurrentUser]=true;
		m_cbUserAction[m_wCurrentUser] = WIK_NULL;
		m_cbPerformAction[m_wCurrentUser] = WIK_NULL;

		bool bPublic = false;

		if (m_QiangGangHu)
		{
			cbOperateCode = WIK_ZI_MO;
		}
		//执行动作
		switch (cbOperateCode)
		{
		case WIK_NULL:
		{
			return true;
		}
		case WIK_AN_GANG:			//暗杠牌操作
		{
			//扑克效验
			ASSERT((cbOperateCode == WIK_AN_GANG) || (m_GameLogic.IsValidCard(cbOperateCard) == true));
			if ((cbOperateCode != WIK_AN_GANG) && (m_GameLogic.IsValidCard(cbOperateCard) == false))
				return false;
			//变量定义
			BYTE cbWeaveIndex = 0xFF;
			BYTE cbCardIndex = m_GameLogic.SwitchToCardIndex(cbOperateCard);
			//杠牌处理
			if (m_cbCardIndex[wChairID][cbCardIndex] == 4)
			{
				cbWeaveIndex = m_cbWeaveItemCount[wChairID]++;
				m_WeaveItemArray[wChairID][cbWeaveIndex].cbPublicCard = FALSE;
				m_WeaveItemArray[wChairID][cbWeaveIndex].wProvideUser = wChairID;
				m_WeaveItemArray[wChairID][cbWeaveIndex].cbWeaveKind = cbOperateCode;
				m_WeaveItemArray[wChairID][cbWeaveIndex].cbCenterCard = cbOperateCard;
			}
			else
			{
				ASSERT(false);
				return false;
			}
			//删除扑克
			m_cbCardIndex[wChairID][cbCardIndex] = 0;
			m_wDianGangUser = wChairID;
			//立即算这个组合的精分
			if (m_cbProvideCard == m_bJingCardData)m_TempJingScore[wChairID] += 4;
			
			if (m_JingDiao)
				m_ShuangGangDiao++;
			//构造结果
			CMD_S_OperateResult OperateResult;
			memset(&OperateResult, 0, sizeof(OperateResult));
			OperateResult.wOperateUser = wChairID;
			OperateResult.wProvideUser = wChairID;
			OperateResult.cbOperateCode = cbOperateCode;
			OperateResult.cbOperateCard = cbOperateCard;

			RepayRecord(INVALID_CHAIR, SUB_S_OPERATE_RESULT, &OperateResult, sizeof(OperateResult));
			//发送消息
			m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_OPERATE_RESULT, &OperateResult, sizeof(OperateResult));
			m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_OPERATE_RESULT, &OperateResult, sizeof(OperateResult));

			OperateScoreChanges(wChairID, m_wProvideUser, WIK_AN_GANG);
			m_cbAnGang[wChairID]++;
			//DispatchCardData(wChairID, true);
			DispatchCardData(wChairID, true, false, true);//杠开
			return true;
		}
		case WIK_BU_GANG:
		{
			//扑克效验
			ASSERT((cbOperateCode == WIK_BU_GANG) || (m_GameLogic.IsValidCard(cbOperateCard) == true));
			if ((cbOperateCode != WIK_BU_GANG) && (m_GameLogic.IsValidCard(cbOperateCard) == false))
				return false;
			BYTE cbWeaveIndex = 0xFF;
			BYTE cbCardIndex = m_GameLogic.SwitchToCardIndex(cbOperateCard);
			//杠牌处理
			if (m_cbCardIndex[wChairID][cbCardIndex] == 1)//表示续杠类型
			{
				//寻找组合
				for (BYTE i = 0; i < m_cbWeaveItemCount[wChairID]; i++)
				{
					BYTE cbWeaveKind = m_WeaveItemArray[wChairID][i].cbWeaveKind;
					BYTE cbCenterCard = m_WeaveItemArray[wChairID][i].cbCenterCard;
					if ((cbCenterCard == cbOperateCard) && (cbWeaveKind == WIK_PENG))
					{
						cbWeaveIndex = i;
						break;
					}
				}
				//效验动作
				ASSERT(cbWeaveIndex != 0xFF);
				if (cbWeaveIndex == 0xFF)
				{
					ASSERT(false);
					return false;
				}
				//组合扑克
				m_WeaveItemArray[wChairID][cbWeaveIndex].cbPublicCard = TRUE;
				//m_WeaveItemArray[wChairID][cbWeaveIndex].wProvideUser = wChairID;
				m_WeaveItemArray[wChairID][cbWeaveIndex].cbWeaveKind = cbOperateCode;
				m_WeaveItemArray[wChairID][cbWeaveIndex].cbCenterCard = cbOperateCard;
				m_wDianGangUser = m_WeaveItemArray[wChairID][cbWeaveIndex].wProvideUser;	
			}
			else
			{
				ASSERT(false);
				return false;
			}

			if (m_JingDiao)
				m_ShuangGangDiao++;
		

			//删除扑克
			m_cbCardIndex[wChairID][cbCardIndex] = 0;
			//m_wDianGangUser = wChairID;


			//构造结果
			CMD_S_OperateResult OperateResult;
			OperateResult.wOperateUser = wChairID;
			OperateResult.wProvideUser = wChairID;
			OperateResult.cbOperateCode = cbOperateCode;
			OperateResult.cbOperateCard = cbOperateCard;

			OperateResult.cbActionMask = WIK_NULL;
			ZeroMemory(OperateResult.cbActionCard, sizeof(OperateResult.cbActionCard));

			RepayRecord(INVALID_CHAIR, SUB_S_OPERATE_RESULT, &OperateResult, sizeof(OperateResult));
			//发送消息
			m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_OPERATE_RESULT, &OperateResult, sizeof(OperateResult));
			m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_OPERATE_RESULT, &OperateResult, sizeof(OperateResult));

			//抢杠胡
			bool bAroseAction = EstimateUserRespond(wChairID, cbOperateCard, EstimatKind_GangCard);
			if (bAroseAction)
			{
				m_bGangOutStatus = true;
				return true;

			}

			OperateScoreChanges(wChairID, m_wDianGangUser, WIK_BU_GANG);
			m_cbMingGang[wChairID]++;
			//DispatchCardData(wChairID, true);
			DispatchCardData(wChairID, true, false, true);//杠开
			return true;
		}
		case WIK_ZI_MO:
		{
			if (m_QiangGangHu)
			{
				m_wProvideUser = TempProvideUser;
			}

			BYTE TempCardData = m_cbProvideCard;
			int TempAction;

			bool TingNum = false;
			if (m_TabbTingCardCount[wChairID][m_TabbOutCardCout[wChairID]] == 255)
			{
				TingNum = true;
			}

			//测试打出胡牌是听的个数
			BYTE tingCount = m_TingPaiNum[wChairID];
			int chr=0;
			if (m_FZ == 0)
				m_cbUserAction[wChairID] |= m_GameLogic.AnalyseChiHuCard(m_cbCardIndex[wChairID], m_WeaveItemArray[wChairID],
				m_cbWeaveItemCount[wChairID], 0, chr, m_aJingCardData, m_bJingCardData, m_JingDiao, true, TingNum);
			else if (m_QiangGangHu)m_cbUserAction[wChairID] |= m_GameLogic.AnalyseDianPaoChiHuCard(m_bIsZiKeChengShun, m_cbCardIndex[wChairID], m_WeaveItemArray[wChairID], m_cbWeaveItemCount[wChairID], m_cbProvideCard, chr, BaoTing[wChairID]);
			else
				m_cbUserAction[wChairID] |= m_GameLogic.AnalyseDianPaoChiHuCard(m_bIsZiKeChengShun, m_cbCardIndex[wChairID], m_WeaveItemArray[wChairID], m_cbWeaveItemCount[wChairID], 0, chr, BaoTing[wChairID]);

			TempAction = m_cbUserAction[wChairID];
			if (TempAction == WIK_NULL)
			{
				ASSERT(false);
				return false;
			}
			m_HuPai[wChairID]++;
			b_HuPai[wChairID] = TRUE;

			//测试
			//chr = CHR_QING_YISE | CHR_DA_QI_DUI;
			//测试

			if (m_bGangOutStatus)
			{
				//	ChiHu.wChiHuUser[wChairID] |= CHR_GANG_HUA;
			}

			//乐安麻将没有混一色
			if (chr | CHR_HUN_YISE)
			{
				chr &= ~CHR_HUN_YISE;
			}

			if (chr != (CHR_QIXING | CHR_SHISAN_LAN))
			{
				chr &= ~CHR_QIXING;
			}
			m_HuPaiPaiXing[wChairID] = chr;
			if (m_GangKai==1)
			{
				m_HuPaiPaiXing[wChairID] |= CHR_GANGSHANG_KAIHUA;
			}
			if (m_GangKai == 2)
			{
				if (m_FZ == 0)
				{
					m_HuPaiPaiXing[wChairID] &= ~CHR_GANGSHANG_KAIHUA;
					m_HuPaiPaiXing[wChairID] &= ~CHR_JING_DIAO;
					m_HuPaiPaiXing[wChairID] = CHR_SHUANGANG_DIAO;
				}
				else
				{
					m_HuPaiPaiXing[wChairID] |= CHR_GANGSHANG_KAIHUA;
				}
			}
			if (TianHu)
			{
				m_HuPaiPaiXing[wChairID] = CHR_TIAN_HU;
			}

			//积分变动
			CMD_S_GangScore gs;
			ZeroMemory(&gs, sizeof(gs));
			gs.wChairId = wChairID;
			gs.cbOperateCode = cbOperateCode;
			int TempInfoScore = 0;
			BYTE FanShu = 0;
			FanShu = FanHuiBeiShu(wChairID, chr);
			int GK = 1;
			if (m_GangKai)
			{
				GK *= 2;
			}

			int Ma = 0;//胡牌买马

			int Ying_Ma = 0;//庄家买马
			int Shu_Ma[4] = {0,0,0,0};
			if (m_gameConfig.fengding)			//马牌算分
			{
				if (m_HuPaiMaiMa)
				{
					Ma = MaScore(wChairID);

					for (size_t i = 0; i < 4; i++)
					{
						if ((bIsTwoPlayer && i == 1) || i == wChairID)continue;
						for (size_t j = 0; j < 16; j++)
						{
							m_MaCard[i][j] = m_MaCard[wChairID][j];
						}
					}
				}
				else if (m_ZhuangJia)
				{
					Ying_Ma = MaScore(wChairID);
					for (size_t i = 0; i < m_userCount; i++)
					{
						if (i == wChairID) continue;
						Shu_Ma[i]= MaScore(i,true);
					}
					
					for (size_t i = 0; i < 4; i++)
					{
						if ((bIsTwoPlayer && i == 1) || i == m_wBankerUser)continue;
						for (size_t j = 0; j < 16; j++)
						{
							m_MaCard[m_wBankerUser][j] |= m_MaCard[i][j];
						}
					}

					for (size_t i = 0; i < 4; i++)
					{
						if ((bIsTwoPlayer && i == 1) || i == m_wBankerUser)continue;
						for (size_t j = 0; j < 16; j++)
						{
							m_MaCard[i][j] = m_MaCard[m_wBankerUser][j];
						}
					}

				}
			}


			if (TianHu)
			{
				for (size_t i = 0; i < m_userCount; i++)
				{
					if (i == wChairID)continue;
					if (i == 1 && bIsTwoPlayer)continue;
					gs.lGangScore[i] -= 20;
					gs.lGangScore[wChairID] += 20;

					m_GameScore[i] = gs.lGangScore[i];
					m_lGameScore[i] += gs.lGangScore[i];
					m_lGameTatolScore[i] += gs.lGangScore[i];
					gs.cbWanJiaScore[i] = m_lGameTatolScore[i];
				}
				m_GameScore[wChairID] = gs.lGangScore[wChairID];
				m_lGameScore[wChairID] += gs.lGangScore[wChairID];
				m_lGameTatolScore[wChairID] += gs.lGangScore[wChairID];
				gs.cbWanJiaScore[wChairID] = m_lGameTatolScore[wChairID];
			}
			else
			{
				if (m_FZ == 0 && wChairID == m_wBankerUser)
				{
					FanShu *= 2;
					for (size_t i = 0; i < m_userCount; i++)
					{
						if (i == wChairID)continue;
						if (i == 1 && bIsTwoPlayer)continue;
						gs.lGangScore[i] -= m_gameConfig.wDiScore*FanShu * 2;
						gs.lGangScore[wChairID] += m_gameConfig.wDiScore*FanShu * 2;

						m_GameScore[i] = gs.lGangScore[i];
						m_lGameScore[i] += gs.lGangScore[i];
						m_lGameTatolScore[i] += gs.lGangScore[i];
						gs.cbWanJiaScore[i] = m_lGameTatolScore[i];
					}
					m_GameScore[wChairID] = gs.lGangScore[wChairID];
					m_lGameScore[wChairID] += gs.lGangScore[wChairID];
					m_lGameTatolScore[wChairID] += gs.lGangScore[wChairID];
					gs.cbWanJiaScore[wChairID] = m_lGameTatolScore[wChairID];
				}
				else if (m_FZ == 0 && wChairID != m_wBankerUser)
				{
					for (size_t i = 0; i < m_userCount; i++)
					{
						if (i == wChairID)continue;
						if (i == 1 && bIsTwoPlayer)continue;
						gs.lGangScore[i] -= m_gameConfig.wDiScore*FanShu * 2;
						gs.lGangScore[wChairID] += m_gameConfig.wDiScore*FanShu * 2;
						if (i == m_wBankerUser)
						{
							gs.lGangScore[i] -= m_gameConfig.wDiScore*FanShu * 2;
							gs.lGangScore[wChairID] += m_gameConfig.wDiScore*FanShu * 2;
						}
						m_GameScore[i] = gs.lGangScore[i];
						m_lGameScore[i] += gs.lGangScore[i];
						m_lGameTatolScore[i] += gs.lGangScore[i];
						gs.cbWanJiaScore[i] = m_lGameTatolScore[i];
					}
					m_GameScore[wChairID] = gs.lGangScore[wChairID];
					m_lGameScore[wChairID] += gs.lGangScore[wChairID];
					m_lGameTatolScore[wChairID] += gs.lGangScore[wChairID];
					gs.cbWanJiaScore[wChairID] = m_lGameTatolScore[wChairID];
				}
				else
				{
					int temp = 1;
					int CardNum = m_GameLogic.GetCardCount(m_cbCardIndex[wChairID]);
					if (m_bIsPPDdanDiao && (chr & CHR_DA_QI_DUI) && (CardNum==2))
					{
						temp = 2; 
					}
					int t = FanShu;
					int t0 = 0;
					int t1 = 0;
					for (size_t i = 0; i < m_userCount; i++)
					{
						if (i == wChairID)continue;
						if (i == 1 && bIsTwoPlayer)continue;

						t0 = 0;
						t1 = 0;

						if (m_gameConfig.winChoice != 0)
						{
							if (FanShu>m_gameConfig.winChoice)
							{
								FanShu = m_gameConfig.winChoice;
								m_HTScoreS[0] = 1;
							}
						}

						if (m_bIsZhuangjiaFanbei&&wChairID == m_wBankerUser)
						{
							 
							m_GameScore[i] -= (m_gameConfig.wDiScore*t) * 2 * temp*GK*(Ma + 1);
							m_GameScore[wChairID] += (m_gameConfig.wDiScore*t) * 2 * temp*GK*(Ma + 1);

							gs.lGangScore[i] -= (m_gameConfig.wDiScore*FanShu) * 2 * temp*GK*(Ma + 1);
							gs.lGangScore[wChairID] += (m_gameConfig.wDiScore*FanShu) * 2 * temp*GK*(Ma + 1);
						}
						else
						{
							if (m_bIsZhuangjiaFanbei&&i == m_wBankerUser)			
							{
								m_GameScore[i] -= (m_gameConfig.wDiScore*t) * 2 * temp*GK*(Ma + 1);
								m_GameScore[wChairID] += (m_gameConfig.wDiScore*t) * 2 * temp*GK*(Ma + 1);

								gs.lGangScore[i] -= (m_gameConfig.wDiScore*FanShu) * 2 * temp*GK*(Ma + 1);
								gs.lGangScore[wChairID] += (m_gameConfig.wDiScore*FanShu) * 2 * temp*GK*(Ma + 1);
							}
							else  //乐安没有庄家翻倍，只能走这里
							{
								if (!m_gameConfig.fengding || m_HuPaiMaiMa)			//不买马或者胡牌买马
								{
									m_GameScore[i] -= (m_gameConfig.wDiScore*t)* temp*GK*(Ma + 1);
									m_GameScore[wChairID] += (m_gameConfig.wDiScore*t)* temp*GK*(Ma + 1);

									gs.lGangScore[i] -= (m_gameConfig.wDiScore*FanShu)* temp*GK*(Ma + 1);
									gs.lGangScore[wChairID] += (m_gameConfig.wDiScore*FanShu)* temp*GK*(Ma + 1);
								}
								else if (m_ZhuangJia)	//庄家买马
								{
									m_GameScore[i] -= (m_gameConfig.wDiScore*t)* temp*GK;
									m_GameScore[wChairID] += (m_gameConfig.wDiScore*t)* temp*GK;

									gs.lGangScore[i] -= (m_gameConfig.wDiScore*FanShu)* temp*GK;
									gs.lGangScore[wChairID] += (m_gameConfig.wDiScore*FanShu)* temp*GK;
								}
							}
						}

						//m_ZGameScore[i] = gs.lGangScore[i];
						//m_lGameScore[i] += gs.lGangScore[i];
						//m_lGameTatolScore[i] += gs.lGangScore[i];
						//gs.cbWanJiaScore[i] = m_lGameTatolScore[i];
					}

					if (m_ZhuangJia)
					{
						//庄家抓到赢家的马，每个人给庄家对应的分数
						for (size_t i = 0; i < m_userCount; i++)
						{
							if (bIsTwoPlayer && i == 1) continue;
							if (i == wChairID)continue;
							m_GameScore[m_wBankerUser] += (t*m_gameConfig.wDiScore)* temp*GK*(Ying_Ma);
							m_GameScore[i] -= (t*m_gameConfig.wDiScore)* temp*GK*(Ying_Ma);

							gs.lGangScore[m_wBankerUser] += (t*m_gameConfig.wDiScore)* temp*GK*(Ying_Ma);
							gs.lGangScore[i] -= (t*m_gameConfig.wDiScore)* temp*GK*(Ying_Ma);
						}

						//庄家抓到输家的马，庄家需要给赢家对应的分数
						for (size_t i = 0; i < m_userCount; i++)
						{
							if (bIsTwoPlayer && i == 1) continue;
							if (Shu_Ma[i] == 0)continue;

							m_GameScore[m_wBankerUser] -= (t*m_gameConfig.wDiScore)* temp*GK*(Shu_Ma[i]);
							m_GameScore[wChairID] += (t*m_gameConfig.wDiScore)* temp*GK*(Shu_Ma[i]);

							gs.lGangScore[m_wBankerUser] -= (t*m_gameConfig.wDiScore)* temp*GK*(Shu_Ma[i]);
							gs.lGangScore[wChairID] += (t*m_gameConfig.wDiScore)* temp*GK*(Shu_Ma[i]);
						}

					}
				
					for (size_t i = 0; i < m_userCount; i++)
					{
						if (bIsTwoPlayer && i == 1) continue;
						if (i == wChairID)continue;
						m_ZGameScore[i] = gs.lGangScore[i];
						m_lGameScore[i] += gs.lGangScore[i];
						m_lGameTatolScore[i] += gs.lGangScore[i];
						gs.cbWanJiaScore[i] = m_lGameTatolScore[i];
					}
					if (m_QiangGangHu)
					{
						for (size_t i = 0; i < m_userCount; i++)
						{
							if (bIsTwoPlayer && i == 1) continue;
							if (i == wChairID || i == m_wProvideUser)continue;
							m_GameScore[m_wProvideUser] += m_GameScore[i];
							m_ZGameScore[m_wProvideUser] += m_GameScore[i];

							m_lGameScore[m_wProvideUser] += m_GameScore[i];
							m_lGameTatolScore[m_wProvideUser] += m_GameScore[i];

							m_lGameScore[i] -= m_GameScore[i];
							m_lGameTatolScore[i] -= m_GameScore[i];

							m_GameScore[i] = 0;
							m_ZGameScore[i] = 0;
						}
						m_wProvideUser = wChairID;
					}
					m_ZGameScore[wChairID] = gs.lGangScore[wChairID];
					m_lGameScore[wChairID] += gs.lGangScore[wChairID];
					m_lGameTatolScore[wChairID] += gs.lGangScore[wChairID];
					gs.cbWanJiaScore[wChairID] = m_lGameTatolScore[wChairID];
				}
			}
			
			if (!m_QiangGangHu)
			{
				m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_GANG_SCORE, &gs, sizeof(gs));
				m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_GANG_SCORE, &gs, sizeof(gs));
				RepayRecord(INVALID_CHAIR, SUB_S_GANG_SCORE, &gs, sizeof(gs));
			}
			

			/*for (BYTE i = 0; i < GAME_PLAYER; i++)
			{
				if (bIsTwoPlayer && i == 1)continue;
				gs.cbWanJiaScore[i] = m_lGameScore[i];
			}*/
			

			//操作通知
			CMD_S_OperateResult OperateResult;
			memset(&OperateResult, 0, sizeof(OperateResult));
			OperateResult.wOperateUser = wChairID;
			OperateResult.wProvideUser = wChairID;
			OperateResult.cbOperateCode = cbOperateCode;
			OperateResult.cbOperateCard = cbOperateCard;

			RepayRecord(INVALID_CHAIR, SUB_S_OPERATE_RESULT, &OperateResult, sizeof(OperateResult));
			//发送消息
			m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_OPERATE_RESULT, &OperateResult, sizeof(OperateResult));
			m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_OPERATE_RESULT, &OperateResult, sizeof(OperateResult));

			OnEventGameConclude(wChairID, NULL, GER_NORMAL);
			return true;
		}
		}
		return true;
	}
	return false;
}

//操作对应的分数变动
bool CTableFrameSink::OperateScoreChanges(WORD wChairID, WORD wProvideUser, int cbOperateCode, int chr)
{
	//积分变动
	CMD_S_GangScore gs;
	ZeroMemory(&gs, sizeof(gs));
	gs.wChairId = wProvideUser;
	gs.cbOperateCode = cbOperateCode;
	BYTE FanShu = 0;

	switch (cbOperateCode)
	{
	case WIK_MING_GANG:
	{
		int TempScore = 0;
		int TempUserScore[GAME_PLAYER] = { 0 };

		TempScore = m_gameConfig.wDiScore * 2;

		TempUserScore[wProvideUser] -= TempScore;
		TempUserScore[wChairID] += TempScore;

		m_GangScore[wProvideUser] += TempUserScore[wProvideUser];
		m_GangScore[wChairID] += TempUserScore[wChairID];

		if (WIK_MING_GANG || WIK_BU_GANG)		//别的类型的分数变动通知在外部处理了
		{
			for (BYTE i = 0; i < m_userCount; i++)
			{
				if (bIsTwoPlayer && i == 1)continue;
				gs.lGangScore[i] += TempUserScore[i];
				m_lGameScore[i] += gs.lGangScore[i];
				m_lGameTatolScore[i] += gs.lGangScore[i];
				gs.cbWanJiaScore[i] = m_lGameTatolScore[i];
			}

			RepayRecord(INVALID_CHAIR, SUB_S_GANG_SCORE, &gs, sizeof(gs));
			m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_GANG_SCORE, &gs, sizeof(gs));
			m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_GANG_SCORE, &gs, sizeof(gs));
		}

		break;
	}
	case WIK_BU_GANG:
	{
		int TempScore = 0;
		int TempUserScore[GAME_PLAYER] = { 0 };

		TempScore = m_gameConfig.wDiScore;
		
		for (size_t i = 0; i < m_userCount; i++)
		{
			if (i == wChairID) continue;
			if (bIsTwoPlayer && i == 1) continue;

			TempUserScore[i] -= TempScore;
			TempUserScore[wChairID] += TempScore;
			
		}
		
		for (BYTE i = 0; i < m_userCount; i++)
		{
			if (bIsTwoPlayer && i == 1)continue;
			m_GangScore[i] += TempUserScore[i];
		}

		if ((cbOperateCode == WIK_MING_GANG) || (cbOperateCode == WIK_BU_GANG))		//别的类型的分数变动通知在外部处理了
		{
			for (BYTE i = 0; i < m_userCount; i++)
			{
				if (bIsTwoPlayer && i == 1)continue;
				gs.lGangScore[i] += TempUserScore[i];
				m_lGameScore[i] += gs.lGangScore[i];
				m_lGameTatolScore[i] += gs.lGangScore[i];
				gs.cbWanJiaScore[i] = m_lGameTatolScore[i];
			}

			RepayRecord(INVALID_CHAIR, SUB_S_GANG_SCORE, &gs, sizeof(gs));
			m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_GANG_SCORE, &gs, sizeof(gs));
			m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_GANG_SCORE, &gs, sizeof(gs));
		}

		break;
	}
	case WIK_AN_GANG:
	{
		int TempScore = 0;
		int TempUserScore[GAME_PLAYER] = { 0 };
		TempScore = m_gameConfig.wDiScore * 2;
		for (BYTE i = 0; i < m_userCount; i++)
		{
			if (i == wChairID)continue;
			if (bIsTwoPlayer && i == 1)continue;

			if (m_FZ == 0)//比精
			{
				if (m_cbProvideCard == m_bJingCardData)// 副精杠 锁定20分
				{
					TempUserScore[i] -= 20;
					TempUserScore[wChairID] += 20;
				}
				else
				{
					TempUserScore[i] -= TempScore;
					TempUserScore[wChairID] += TempScore;
				}
			}
			else		//点炮
			{
				TempUserScore[i] -= TempScore;
				TempUserScore[wChairID] += TempScore;
			}
			
		}

		//if (m_gameConfig.winChoice == 0)//比精 奖励分
		//{
		//	if (m_cbProvideCard == m_aJingCardData)		// 正精杠(不存在)
		//	{
		//		TempUserScore[wChairID] += 40 * (m_userCount-1);
		//		for (size_t i = 0; i < m_userCount; i++)
		//		{
		//			if (i == wChairID) continue;
		//			TempUserScore[i] -= 40;
		//		}
		//	}
		//	else if (m_cbProvideCard == m_bJingCardData)// 副精杠 锁定20分
		//	{
		//		TempUserScore[wChairID] = 20 * (m_userCount - 1);
		//		for (size_t i = 0; i < m_userCount; i++)
		//		{
		//			if (i == wChairID) continue;
		//			TempUserScore[i] = 20;
		//		}
		//	}
		//	else										// 普通暗杠
		//	{
		//		TempUserScore[wChairID] += 2 * (m_userCount - 1);
		//		for (size_t i = 0; i < m_userCount; i++)
		//		{
		//			if (i == wChairID) continue;
		//			TempUserScore[i] -= 1;
		//		}
		//	}
		//}
		
		for (BYTE i = 0; i < m_userCount; i++)
		{
			if (bIsTwoPlayer && i == 1)continue;
			m_GangScore[i] += TempUserScore[i];
		}

		/*for (BYTE i = 0; i < m_userCount; i++)
			m_lGameScore[i] = m_lGameScore[i] + m_GangScore[i];*/

		//if (WIK_AN_GANG)		//别的类型的分数变动通知在外部处理了
		//{
			//报听玩法，玩家已经报听
			/*if (bIsTwoPlayer)
			{*/
				gs.lGangScore[wChairID] += TempUserScore[wChairID];
			/*}*/
			/*else
			{
				gs.lGangScore[wChairID] += TempScore*(m_userCount - 1);
			}*/
			m_lGameScore[wChairID] += gs.lGangScore[wChairID];
			m_lGameTatolScore[wChairID] += gs.lGangScore[wChairID];
			gs.cbWanJiaScore[wChairID] += m_lGameTatolScore[wChairID];

			for (size_t i = 0; i < m_userCount; i++)
			{
				if (wChairID == i || (i == 1 && bIsTwoPlayer))continue;
				gs.lGangScore[i] += TempUserScore[i];
				m_lGameScore[i] += gs.lGangScore[i];
				m_lGameTatolScore[i] += gs.lGangScore[i];
				gs.cbWanJiaScore[i] = m_lGameTatolScore[i];
			}

			RepayRecord(INVALID_CHAIR, SUB_S_GANG_SCORE, &gs, sizeof(gs));
			m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_GANG_SCORE, &gs, sizeof(gs));
			m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_GANG_SCORE, &gs, sizeof(gs));
		//}
		break;
	}
	case WIK_CHI_HU:
	{
		for (BYTE i = 0; i < m_userCount; i++)
		{
			if (bIsTwoPlayer && i == 1)continue;
			if (m_HuPai[i])
			{
				//胡牌人得分
				FanShu = FanHuiBeiShu(i, m_HuPaiPaiXing[i]);
				/*if (m_GangKai)
				{
					m_HuPaiPaiXing[i] |= CHR_GANGSHANG_KAIHUA;
				}*/
				gs.lGangScore[i] += m_gameConfig.wDiScore * FanShu;
				gs.lGangScore[m_wProvideUser] -= m_gameConfig.wDiScore * FanShu;
			}
		}

		//总分数计算
		for (BYTE i = 0; i < m_userCount; i++)
		{
			if (i == 1 && bIsTwoPlayer)continue;
			m_lGameScore[i] += gs.lGangScore[i];
			m_lGameTatolScore[i] += gs.lGangScore[i];
			gs.cbWanJiaScore[i] = m_lGameTatolScore[i];
		}
		break;
	}
	case WIK_ZI_MO:
	{
		//积分变动
		CMD_S_GangScore gs;
		ZeroMemory(&gs, sizeof(gs));
		gs.wChairId = wChairID;
		gs.cbOperateCode = cbOperateCode;
		int TempInfoScore = 0;
		BYTE FanShu = 0;
		for (BYTE i = 0; i < m_userCount; i++) //各个玩家游戏积分变动
		{
			if (i == wChairID)continue;
			if (bIsTwoPlayer && i == 1)continue;
			FanShu = FanHuiBeiShu(wChairID, chr);

			gs.lGangScore[i] -= m_gameConfig.wDiScore*FanShu;
			m_lGameScore[i] += gs.lGangScore[i];
			m_lGameTatolScore[i] += gs.lGangScore[i];
			gs.cbWanJiaScore[i] = m_lGameTatolScore[i];
			TempInfoScore -= gs.lGangScore[i];
		}
		gs.lGangScore[wChairID] = TempInfoScore;
		m_lGameScore[wChairID] += gs.lGangScore[wChairID];
		m_lGameTatolScore[wChairID] += gs.lGangScore[wChairID];
		gs.cbWanJiaScore[wChairID] = m_lGameTatolScore[wChairID];
		break;
	}
	default:
		break;
	}//switch (cbOperateCode)

	//m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_GANG_SCORE, &gs, sizeof(gs));
	//m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_GANG_SCORE, &gs, sizeof(gs));
	///*for (BYTE i = 0; i < GAME_PLAYER; i++)
	//{
	//	if (bIsTwoPlayer && i == 1)continue;
	//	gs.cbWanJiaScore[i] = m_lGameScore[i];
	//}*/
	//RepayRecord(INVALID_CHAIR, SUB_S_GANG_SCORE, &gs, sizeof(gs));

	return true;
}

//发送操作
bool CTableFrameSink::SendOperateNotify()
{
	//发送提示
	for (WORD i = 0; i<GAME_PLAYER; i++)
	{
		if (bIsTwoPlayer && i == 1)continue;
		if (m_cbUserAction[i] != WIK_NULL)
		{
			//构造数据
			CMD_S_OperateNotify OperateNotify;
			OperateNotify.wResumeUser = m_wResumeUser;
			OperateNotify.cbActionCard = m_cbProvideCard;
			OperateNotify.cbActionMask = m_cbUserAction[i];
			//RepayRecord(i, SUB_S_OPERATE_NOTIFY, &OperateNotify, sizeof(OperateNotify));
			//发送数据
			m_pITableFrame->SendTableData(i, SUB_S_OPERATE_NOTIFY, &OperateNotify, sizeof(OperateNotify));
			OperateNotify.wResumeUser = i;
			RepayRecord(i, SUB_S_OPERATE_NOTIFY, &OperateNotify, sizeof(OperateNotify));
		}
	}
	return true;
}

//派发扑克,wCurrentUser表示给哪个用户 //派发扑克，bTail默认false正常抓牌,bTing false 正常添加丢棋牌
bool CTableFrameSink::DispatchCardData(WORD wCurrentUser, bool bTail, bool bTing, bool bGang)
{
	//状态效验
	ASSERT(wCurrentUser != INVALID_CHAIR);
	if (wCurrentUser == INVALID_CHAIR)
		return false;
	if (wCurrentUser == 1 && bIsTwoPlayer)return false;

	//丢弃扑克
	if ((m_wOutCardUser != INVALID_CHAIR) && (m_cbOutCardData != 0))
	{
		//m_cbOutCardData最大值是55
		m_cbDiscardCount[m_wOutCardUser]++;
		if (bTing)
			m_cbDiscardCard[m_wOutCardUser][m_cbDiscardCount[m_wOutCardUser] - 1] = (0x80 | m_cbOutCardData);
		else
			m_cbDiscardCard[m_wOutCardUser][m_cbDiscardCount[m_wOutCardUser] - 1] = m_cbOutCardData;
	}

	//算抄庄分 乐安里面叫前烧
	if (m_ShaoZhuang)
	{
		if (Chao&&m_cbDiscardCard[0][1] != 0 /*&& ((m_gameConfig.playWay >> 4) & 1)*/)
		{
			Chao = false;
		}
		if (m_userCount == 4 && Chao)
		{
			BYTE IsTrue = true;
			BYTE Temp = m_cbDiscardCard[0][0];
			for (size_t i = 1; i < m_userCount; i++)
			{
				if (m_cbDiscardCard[i][0] != Temp)
					IsTrue = false;
			}

			if (IsTrue)
			{
				for (int i = 0; i < m_userCount; i++)
				{
					if (i == m_wBankerUser)
					{
						ChaoZhuangScore[i] -= 6;
						m_lGameScore[i] += ChaoZhuangScore[i];
					}
					else
					{
						ChaoZhuangScore[i] += 2;
						m_lGameScore[i] += ChaoZhuangScore[i];
					}
					Chao = false;
				}

				CMD_S_GangScore gs;
				ZeroMemory(&gs, sizeof(gs));
				gs.wChairId = INVALID_CHAIR;
				gs.cbOperateCode = WIK_NULL;
				for (size_t i = 0; i < m_userCount; i++)
				{
					if (i == m_wBankerUser)
					{
						gs.lGangScore[i] -= 6;
						m_lGameTatolScore[i] -= 6;
					}
					else
					{
						gs.lGangScore[i] += 2;
						m_lGameTatolScore[i] += 2;
					}
					gs.cbWanJiaScore[i] = m_lGameTatolScore[i];
				}

				CMD_S_HuiTouScoure HuiTou;
				HuiTou.cbOperateCode = 2;
				HuiTou.ZhengJingCard = mH_aJingCardData;
				HuiTou.FuJingCard = mH_bJingCardData;
				CopyMemory(HuiTou.updateScoure, gs.lGangScore, sizeof(gs.lGangScore));
				CopyMemory(HuiTou.nowCoure, gs.cbWanJiaScore, sizeof(gs.lGangScore));


				m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_HUITOUYIXIAO_CHAOZHUANG, &HuiTou, sizeof(HuiTou));
				m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_HUITOUYIXIAO_CHAOZHUANG, &HuiTou, sizeof(HuiTou));
			}
		}
	}
	

	//荒庄结束
	if (m_cbLeftCardCount == 0)
	{
		m_wProvideUser = INVALID_CHAIR;
		bIsHuang = true;
		if (bIsTwoPlayer)
		{
			LastUser = (wCurrentUser - 1 + 2) % 3;
		}
		else
		{
			LastUser = (wCurrentUser - 1 + m_userCount) % m_userCount;
		}
		
		OnEventGameConclude(m_wProvideUser, NULL, GER_NORMAL);

		return true;
	}
	//设置变量
	m_cbOutCardData = 0;
	m_wCurrentUser = wCurrentUser;		//记录拿牌人的索引。
	m_wOutCardUser = INVALID_CHAIR;		//置空上次出牌用户的索引
	BYTE ActionCard[3] = { 0 };//操作牌值
	BYTE AnActionCount = 0;
	//发牌处理

	OutTingCard(wCurrentUser, 0,true);
	//发送扑克
	m_cbSendCardCount++;
	if (m_FZ == 0 && m_cbLeftCardCount <= (Position + 1))	//比精时不摸翻开的正精
	{
		m_cbSendCardData = m_cbRepertoryCard[--Position];
		m_cbLeftCardCount--;
	}
	else
	{
		m_cbSendCardData = m_cbRepertoryCard[--m_cbLeftCardCount];
	}
	

	if (m_FZ == 0 && m_cbLeftCardCount == 1)//比精时最后一张正精丢弃
	{
		m_cbLeftCardCount--;
	}
	
	//加牌
	m_cbCardIndex[wCurrentUser][m_GameLogic.SwitchToCardIndex(m_cbSendCardData)]++;
	//设置变量
	m_wProvideUser = wCurrentUser;
	m_cbProvideCard = m_cbSendCardData;

	bool TingNum = false;
	if (m_TabbTingCardCount[wCurrentUser][m_TabbOutCardCout[wCurrentUser]] == 255)
	{
		TingNum = true;
	}
	
	//自摸判断 
	int chr=0;
	if (m_FZ == 0)
		m_cbUserAction[wCurrentUser] |= m_GameLogic.AnalyseChiHuCard(m_cbCardIndex[wCurrentUser], m_WeaveItemArray[wCurrentUser], m_cbWeaveItemCount[wCurrentUser], 0, chr, m_aJingCardData, m_bJingCardData, m_JingDiao, true, TingNum);
	else
		m_cbUserAction[wCurrentUser] |= m_GameLogic.AnalyseDianPaoChiHuCard(m_bIsZiKeChengShun, m_cbCardIndex[wCurrentUser], m_WeaveItemArray[wCurrentUser], m_cbWeaveItemCount[wCurrentUser], 0, chr, BaoTing[wCurrentUser]);

	//杠开判断
	if (bGang&&m_cbUserAction[wCurrentUser] == WIK_ZI_MO)
	{
		if (m_GangKai<2)
		{
			m_GangKai ++;
		}
	}

	//双杠吊
	if (m_ShuangGangDiao>1 && m_cbUserAction[wCurrentUser] == WIK_ZI_MO)
	{
		m_IsShuangGangDiao = true;
	}


	//杠牌判断
	//if (m_cbLeftCardCount >= 0)
	//{
	//	tagGangCardResult GangCardResult;
	//	//m_cbUserAction[wCurrentUser] |= m_GameLogic.AnalyseGangCard(m_cbCardIndex[wCurrentUser],
	//		//m_WeaveItemArray[wCurrentUser], m_cbWeaveItemCount[wCurrentUser], GangCardResult, m_cbSendCardData, m_GuoGang[wCurrentUser]);
	//	
	//	m_cbUserAction[wCurrentUser] |= m_GameLogic.AnalyseGangCardEx(m_cbCardIndex[wCurrentUser],
	//		m_WeaveItemArray[wCurrentUser], m_cbWeaveItemCount[wCurrentUser], GangCardResult, m_cbSendCardData, m_GuoGang[wCurrentUser]);

	//	for (BYTE i = 0; i < GangCardResult.cbCardCount; i++)
	//	{
	//		ActionCard[i] = GangCardResult.cbCardData[i];
	//	}
	//}

	//杠牌判断
	if (m_cbLeftCardCount >= 0)
	{
		tagGangCardResult GangCardResult;
		//m_cbUserAction[wCurrentUser] |= m_GameLogic.AnalyseGangCard(m_cbCardIndex[wCurrentUser],
			//m_WeaveItemArray[wCurrentUser], m_cbWeaveItemCount[wCurrentUser], GangCardResult, m_cbSendCardData, m_GuoGang[wCurrentUser]);
		
		m_cbUserAction[wCurrentUser] |= m_GameLogic.AnalyseGangCardEx(m_cbCardIndex[wCurrentUser],
			m_WeaveItemArray[wCurrentUser], m_cbWeaveItemCount[wCurrentUser], GangCardResult, m_cbSendCardData, m_GuoGang[wCurrentUser]);

		if (m_bIsGuoQuan)
		{
			if (m_cbDiscardCard[0][1] == 0)	//还在第一圈内
			{
				for (BYTE i = 0; i < GangCardResult.cbCardCount; i++)
				{
					ActionCard[i] = GangCardResult.cbCardData[i];
				}
			}
			else
			{
				if (GangCardResult.cbCardData[0] == m_cbProvideCard)
				{
					ActionCard[0] = GangCardResult.cbCardData[0];
				}
				else
				{
					m_cbUserAction[wCurrentUser] &=~0x40;
					//m_cbUserAction[wCurrentUser] &=~0x10;
				}
			}
		}
		else
		{
			for (BYTE i = 0; i < GangCardResult.cbCardCount; i++)
			{
				ActionCard[i] = GangCardResult.cbCardData[i];
			}
		}
	}

	//构造数据
	//听牌
	//报听玩法
	TingCard(wCurrentUser,true);


	CMD_S_SendCard SendCard;
	ZeroMemory(&SendCard, sizeof(SendCard));
	SendCard.wCurrentUser = wCurrentUser;
	SendCard.bTail = bTail;
	SendCard.bLeftCardCount = m_cbLeftCardCount;
	SendCard.cbCardData = m_cbSendCardData;

	//RepayRecord(INVALID_CHAIR, SUB_S_SEND_CARD, &SendCard, sizeof(SendCard));
	//发送数据
	for (int i = 0; i < GAME_PLAYER; i++)
	{
		if (i == 1 && bIsTwoPlayer)continue;
		if (i == m_wCurrentUser)
		{//发送给摸牌玩家的数据，附带麻将牌面数据
			SendCard.cbCardData = m_cbSendCardData;
			SendCard.cbActionMask = m_cbUserAction[wCurrentUser];

			CopyMemory(SendCard.cbActionCard, ActionCard, sizeof(ActionCard));
			m_pITableFrame->SendTableData(i, SUB_S_SEND_CARD, &SendCard, sizeof(SendCard));
		}
		else
		{//发送给其他玩家的数据，没有麻将牌面数据（防止客户端作弊）
			SendCard.cbCardData = 0x00;
			SendCard.cbActionMask = 0x0000;
			ZeroMemory(SendCard.cbActionCard, sizeof(SendCard.cbActionCard));//对哪个牌操作

			m_pITableFrame->SendTableData(i, SUB_S_SEND_CARD, &SendCard, sizeof(SendCard));
		}
	}
	SendCard.cbCardData = (m_bSendStatus == true) ? m_cbSendCardData : 0x00;
	SendCard.cbActionMask = m_cbUserAction[wCurrentUser];
	RepayRecord(INVALID_CHAIR, SUB_S_SEND_CARD, &SendCard, sizeof(SendCard));
	SendCard.cbActionMask = 0;
	SendCard.cbCardData = 0;
	ZeroMemory(SendCard.cbActionCard, sizeof(SendCard.cbCardData));
	//给旁观者的抓牌动作
	m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_SEND_CARD, &SendCard, sizeof(SendCard));

	//一直发数据
	if (m_TabbOutCardCout[wCurrentUser] > 0)
	{
		HttpTingCard(wCurrentUser);
	}

	return true;
}

//响应判断
bool CTableFrameSink::EstimateUserRespond(WORD wCenterUser, BYTE cbCenterCard, enEstimatKind EstimatKind)
{
	//变量定义
	bool bAroseAction = false;
	//用户状态
	ZeroMemory(m_bResponse, sizeof(m_bResponse));
	ZeroMemory(m_cbUserAction, sizeof(m_cbUserAction));
	ZeroMemory(m_cbPerformAction, sizeof(m_cbPerformAction));

	WORD xiajia;
	if (bIsTwoPlayer)
	{
		// 两人玩法的特殊处理
		xiajia = (wCenterUser + 2) % GAME_PLAYER;
	}
	else
	{
		xiajia = (wCenterUser + 1) % m_userCount;
	}
	//动作判断
	for (WORD i = 0; i < m_userCount; i++)
	{
		
		bool bguohu = false;
		//用户过滤
		if (wCenterUser == i || (i == 1 && bIsTwoPlayer))continue;
		//出牌类型
		if (EstimatKind == EstimatKind_OutCard)
		{
			for (int k = 0; k < m_GuoHuCount[i]; k++)
			{
				if (m_GuoHu[i][k] == cbCenterCard)
				{
					bguohu = true;
					break;
				}
			}

			if (!bguohu)
			{
				bool TingNum = false;
				if (m_TabbTingCardCount[i][m_TabbOutCardCout[i]] == 255)
				{
					TingNum = true;
				}

				int chr=0;
				if (m_FZ == 0)
				{
					m_cbUserAction[i] |= m_GameLogic.AnalyseChiHuCard(m_cbCardIndex[i], m_WeaveItemArray[i], m_cbWeaveItemCount[i], cbCenterCard, chr, m_aJingCardData, m_bJingCardData, m_JingDiao, false, TingNum);
					if (m_cbUserAction[i] != NULL)
					{
						m_cbUserAction[i] = WIK_CHI_HU;
					}
					//碰牌判断	
					m_cbUserAction[i] |= m_GameLogic.EstimatePengCard(m_cbCardIndex[i], cbCenterCard, m_aJingCardData, m_bJingCardData);
					//吃
					if (i == xiajia)
					{
						m_cbUserAction[i] |= m_GameLogic.EstimateEatCard(m_cbCardIndex[i], cbCenterCard, m_aJingCardData, m_bJingCardData);
					}
					
					//杠牌判断
					if (m_cbLeftCardCount >= 0)
					{
						m_cbUserAction[i] |= m_GameLogic.EstimateGangCard(m_cbCardIndex[i], cbCenterCard, m_aJingCardData, m_bJingCardData);
					}
				}
				else
				{
					if (!m_bIsDianPao && !m_IsGH[i])
					{
						m_cbUserAction[i] |= m_GameLogic.AnalyseDianPaoChiHuCard(m_bIsZiKeChengShun, m_cbCardIndex[i], m_WeaveItemArray[i], m_cbWeaveItemCount[i], cbCenterCard, chr, BaoTing[i]);
					}
					if (m_cbUserAction[i] != NULL)
					{
						m_cbUserAction[i] = WIK_CHI_HU;
					}
					//碰牌判断						
					m_cbUserAction[i] |= m_GameLogic.EstimateDianPaoPengCard(m_cbCardIndex[i], cbCenterCard);
					//吃				//点炮玩法不能吃
					/*if (i==xiajia)
					{
						m_cbUserAction[i] |= m_GameLogic.EstimateDianPaoEatCard(m_cbCardIndex[i], cbCenterCard);
					}*/
					
					//杠牌判断
					if (m_cbLeftCardCount >= 0)
					{
						m_cbUserAction[i] |= m_GameLogic.EstimateDianPaoGangCard(m_cbCardIndex[i], cbCenterCard);
					}
				}
			}
		}

		if (EstimatKind == EstimatKind_GangCard)
		{
			bool TingNum = false;
			if (m_TabbTingCardCount[i][m_TabbOutCardCout[i]] == 255)
			{
				TingNum = true;
			}


			int chr=0;
			if (m_FZ == 0)
				m_cbUserAction[i] |= m_GameLogic.AnalyseChiHuCard(m_cbCardIndex[i], m_WeaveItemArray[i],
				m_cbWeaveItemCount[i], cbCenterCard, chr, m_aJingCardData, m_bJingCardData, m_JingDiao, false, TingNum);
			else
				m_cbUserAction[i] |= m_GameLogic.AnalyseDianPaoChiHuCard(m_bIsZiKeChengShun, m_cbCardIndex[i], m_WeaveItemArray[i], m_cbWeaveItemCount[i], cbCenterCard, chr, BaoTing[i]);

			if (m_cbUserAction[i] != NULL)
			{
				m_cbUserAction[i] = WIK_ZI_MO;//抢杠胡算自摸
				m_QiangGangHu = true;
				//m_GangKai++;
			}

		}

		//结果判断
		if (m_cbUserAction[i] != WIK_NULL)
		{
			bAroseAction = true;

			/*if (m_cbUserAction[i] & (WIK_CHI_HU | WIK_PENG))
			{
				BYTE bTemp = 0;
				for (BYTE j = 0; j < m_cbLastDisCount[i]; j++)
				{
					if (m_cbLastDisCardData[i][j] == cbCenterCard)
					{
						m_cbUserAction[i] = m_cbUserAction[i] & (~(WIK_CHI_HU | WIK_PENG));
						if (m_cbUserAction[i] == WIK_NULL)
						{
							bAroseAction = false;
							break;
						}
					}
				}
			}*/

		}
	}

	//结果处理
	if (bAroseAction == true)
	{
		//设置变量
		m_wProvideUser = wCenterUser;
		m_cbProvideCard = cbCenterCard;
		m_wResumeUser = m_wCurrentUser;
		m_wCurrentUser = INVALID_CHAIR;

		//发送提示
		SendOperateNotify();

		return true;
	}

	return false;
}

BYTE CTableFrameSink::RemainNum(WORD wChairId, const BYTE m_cbCard, BYTE bIndex)
{
	BYTE m_cbNum = 0;
	BYTE mCard[MAX_INDEX] = { 0 };
	BYTE TempIndex = m_GameLogic.SwitchToCardIndex(m_cbCard);
	for (BYTE i = 0; i < GAME_PLAYER; i++)
	{
		if (i == wChairId)continue;
		if (i == 1 && bIsTwoPlayer)continue;
		m_cbNum += m_cbCardIndex[i][TempIndex];
	}
	for (BYTE i = 0; i< m_cbLeftCardCount; i++)
	{
		if (TempIndex == m_GameLogic.SwitchToCardIndex(m_cbRepertoryCard[i]))
			m_cbNum++;
	}

	//m_cbNum = 4 - mCard[TempIndex];
	ASSERT(m_cbNum >= 0 && m_cbNum <= 4);
	if (m_cbNum < 0 || m_cbNum>4)m_cbNum = 0;
	return m_cbNum;
}

bool CTableFrameSink::TingCard(WORD wChairID,bool IsZiMo)
{
	m_TabbOutCardCout[wChairID] = 0;													//可以打出的牌就听牌的个数，当打出牌已经完成，默认255不存在
	ZeroMemory(m_TabbOutCardData[wChairID], sizeof(m_TabbOutCardData[wChairID]));		//具体打哪几张牌
	ZeroMemory(m_TabbTingCardCount[wChairID], sizeof(m_TabbTingCardCount[wChairID]));	//相对应打出牌可听牌个数，索引表示第几张，值是对应对应的听牌个数
	ZeroMemory(m_TabbTingCardData[wChairID], sizeof(m_TabbTingCardData[wChairID]));		//具体听牌数据，一维索引表示打出牌的第几个，二维索引表示听牌的第几个，值表示牌数据

	m_TabbOutCardCout_Send[wChairID] = 0;
	ZeroMemory(m_TabbOutCardData_Send[wChairID], sizeof(m_TabbOutCardData_Send[wChairID]));		//具体打哪几张牌
	ZeroMemory(m_TabbTingCardCount_Send[wChairID], sizeof(m_TabbTingCardCount_Send[wChairID]));	//相对应打出牌可听牌个数，索引表示第几张，值是对应对应的听牌个数
	ZeroMemory(m_TabbTingCardData_Send[wChairID], sizeof(m_TabbTingCardData_Send[wChairID]));		//具体听牌数据，一维索引表示打出牌的第几个，二维索引表示听牌的第几个，值表示牌数据

	BYTE FanHui[MAX_INDEX] = { 0 };
	//m_GameLogic.IsCanChangCardAndCount(m_cbCardIndex[wChairID],m_CardIndex, FanHui);
	for (BYTE i = 0; i < MAX_INDEX; i++)
	{
		if (m_cbCardIndex[wChairID][i] == 0)continue;
		if (--m_cbCardIndex[wChairID][i] < 0){ ASSERT(false); return false; }
		m_TabbOutCardData[wChairID][m_TabbOutCardCout[wChairID]] = m_GameLogic.SwitchToCardData(i);
		m_TabbOutCardData_Send[wChairID][m_TabbOutCardCout_Send[wChairID]] = m_GameLogic.SwitchToCardData(i);
		BYTE m_cbTingPai[MAX_INDEX] = { 0 };//听牌数组，听哪个牌就把哪个牌设置为1

		BYTE m_cbTingPai_Send[MAX_INDEX] = { 0 };//听牌数组，听哪个牌就把哪个牌设置为1

		BYTE m_cbTingParCount = 0;			//听牌数据
		BYTE m_cbTingParCount_Send = 0;
		int chr=0;

		bool TingNum = false;
		if (m_TabbTingCardCount[wChairID][m_TabbOutCardCout[wChairID]] == 255)
		{
			TingNum = true;
		}
		
		if (m_GameLogic.AnalyseTingCard(m_bIsZiKeChengShun, m_cbCardIndex[wChairID], m_WeaveItemArray[wChairID], m_cbWeaveItemCount[wChairID], m_cbTingPai, m_cbTingPai_Send, chr, m_gameConfig.winChoice, m_aJingCardData, m_bJingCardData, m_JingDiao, IsZiMo, TingNum))
		{
			for (BYTE j = 0; j < MAX_INDEX; j++)
			{
				if (m_cbTingPai[j] > 0)
				{
					if (m_cbTingParCount == 9)
					{
						m_cbTingParCount++;
						break;
					}
					
					m_TabbTingCardData[wChairID][m_TabbOutCardCout[wChairID]][m_cbTingParCount++] = m_GameLogic.SwitchToCardData(j);
					BYTE num = RemainNum(wChairID, m_TabbTingCardData[wChairID][m_TabbOutCardCout[wChairID]][m_cbTingParCount - 1], i);
					m_TabbTingCardData[wChairID][m_TabbOutCardCout[wChairID]][m_cbTingParCount - 1] = m_GameLogic.GetValue(num, m_cbTingPai[j], m_TabbTingCardData[wChairID][m_TabbOutCardCout[wChairID]][m_cbTingParCount - 1]);
				}
			}


			//发送到数据
			for (size_t j = 0; j < MAX_INDEX; j++)
			{
				
				if (m_cbTingPai_Send[j] > 0)
				{
					if (m_cbTingParCount_Send == 9)
					{
						m_cbTingParCount_Send++;
						break;
					}

					m_TabbTingCardData_Send[wChairID][m_TabbOutCardCout_Send[wChairID]][m_cbTingParCount_Send++] = m_GameLogic.SwitchToCardData(j);
					BYTE num = RemainNum(wChairID, m_TabbTingCardData_Send[wChairID][m_TabbOutCardCout_Send[wChairID]][m_cbTingParCount_Send - 1], i);
					m_TabbTingCardData_Send[wChairID][m_TabbOutCardCout_Send[wChairID]][m_cbTingParCount_Send - 1] = m_GameLogic.GetValue(num, m_cbTingPai_Send[j], m_TabbTingCardData_Send[wChairID][m_TabbOutCardCout_Send[wChairID]][m_cbTingParCount_Send - 1]);
				}
			}
			//发送到数据



			if (m_cbTingParCount == 10 /*&& m_gameConfig.winChoice != 0*/)
			{
				m_TabbTingCardCount[wChairID][m_TabbOutCardCout[wChairID]] = 255;
				ZeroMemory(m_TabbTingCardData[wChairID][m_TabbOutCardCout[wChairID]], m_cbTingParCount);
			}
			else
				m_TabbTingCardCount[wChairID][m_TabbOutCardCout[wChairID]] = m_cbTingParCount;



			//发送到数据
			if (m_cbTingParCount_Send == 10)
			{
				m_TabbTingCardCount_Send[wChairID][m_TabbOutCardCout_Send[wChairID]] = 255;
				ZeroMemory(m_TabbTingCardData_Send[wChairID][m_TabbOutCardCout_Send[wChairID]], m_cbTingParCount_Send);
			}
			else
				m_TabbTingCardCount_Send[wChairID][m_TabbOutCardCout_Send[wChairID]] = m_cbTingParCount_Send;
			//发送到数据

		}
		if (m_cbTingParCount > 0)
			m_TabbOutCardCout[wChairID]++;
		else{ m_TabbOutCardData[wChairID][m_TabbOutCardCout[wChairID]] = 0; }
		//m_cbCardIndex[wChairID][i]++;

		//发送到数据
		if (m_cbTingParCount_Send > 0)
			m_TabbOutCardCout_Send[wChairID]++;
		else{ m_TabbOutCardData_Send[wChairID][m_TabbOutCardCout_Send[wChairID]] = 0; }
		//发送到数据

		m_cbCardIndex[wChairID][i]++;
		
	}
	return true;
}

bool CTableFrameSink::OutTingCard(WORD wChairID, BYTE cardIndex,bool IsZiMo)
{
	m_TabbOutCardCout[wChairID] = 255;													//可以打出的牌就听牌的个数，当打出牌已经完成，默认255不存在
	ZeroMemory(m_TabbOutCardData[wChairID], sizeof(m_TabbOutCardData[wChairID]));		//具体打哪几张牌
	ZeroMemory(m_TabbTingCardCount[wChairID], sizeof(m_TabbTingCardCount[wChairID]));	//相对应打出牌可听牌个数，索引表示第几张，值是对应对应的听牌个数
	ZeroMemory(m_TabbTingCardData[wChairID], sizeof(m_TabbTingCardData[wChairID]));		//具体听牌数据，一维索引表示打出牌的第几个，二维索引表示听牌的第几个，值表示牌数据
	m_TingPaiNum[wChairID] = 0;

	m_TabbOutCardCout_Send[wChairID] = 255;
	ZeroMemory(m_TabbOutCardData_Send[wChairID], sizeof(m_TabbOutCardData_Send[wChairID]));		//具体打哪几张牌
	ZeroMemory(m_TabbTingCardCount_Send[wChairID], sizeof(m_TabbTingCardCount_Send[wChairID]));	//相对应打出牌可听牌个数，索引表示第几张，值是对应对应的听牌个数
	ZeroMemory(m_TabbTingCardData_Send[wChairID], sizeof(m_TabbTingCardData_Send[wChairID]));		//具体听牌数据，一维索引表示打出牌的第几个，二维索引表示听牌的第几个，值表示牌数据
	m_TingPaiNum_Send[wChairID] = 0;

	BYTE m_cbTingPai[MAX_INDEX] = { 0 };//听牌数组，听哪个牌就把哪个牌设置为1

	BYTE m_cbTingPai_Send[MAX_INDEX] = { 0 };//听牌数组，听哪个牌就把哪个牌设置为1

	BYTE m_cbTingParCount = 0;//听牌数据
	BYTE m_cbTingParCount_Send = 0;
	BYTE FanHui[MAX_INDEX] = { 0 };
	//m_GameLogic.IsCanChangCardAndCount(m_cbCardIndex[wChairID],m_CardIndex, FanHui);
	bool TingNum = false;
	if (m_TabbTingCardCount[wChairID][m_TabbOutCardCout[wChairID]] == 255)
	{
		TingNum = true;
	}

	int chr=0;
	if (m_GameLogic.AnalyseTingCard(m_bIsZiKeChengShun, m_cbCardIndex[wChairID], m_WeaveItemArray[wChairID], m_cbWeaveItemCount[wChairID], m_cbTingPai, m_cbTingPai_Send, chr, m_gameConfig.winChoice, m_aJingCardData, m_bJingCardData, m_JingDiao, IsZiMo, TingNum))
	{
		for (BYTE j = 0; j < MAX_INDEX; j++)
		{
			if (m_cbTingPai[j] > 0)
			{
				if (m_cbTingParCount > 9)
				{
					m_cbTingParCount++;
					break;
				}

				m_TabbTingCardData[wChairID][0][m_cbTingParCount++] = m_GameLogic.SwitchToCardData(j);
				BYTE num = RemainNum(wChairID, m_TabbTingCardData[wChairID][0][m_cbTingParCount - 1], cardIndex);
				m_TabbTingCardData[wChairID][0][m_cbTingParCount - 1] = m_GameLogic.GetValue(num, m_cbTingPai[j], m_TabbTingCardData[wChairID][0][m_cbTingParCount - 1]);
			}
		}

		//发送到数据
		for (size_t j = 0; j < MAX_INDEX; j++)
		{
			if (m_cbTingPai_Send[j] > 0)
			{
				//m_cbTingParCount_Send = m_cbTingParCount;
				if (m_cbTingParCount_Send > 9)
				{
					m_cbTingParCount_Send++;
					break;
				}

				m_TabbTingCardData_Send[wChairID][0][m_cbTingParCount_Send++] = m_GameLogic.SwitchToCardData(j);
				BYTE num = RemainNum(wChairID, m_TabbTingCardData_Send[wChairID][0][m_cbTingParCount_Send - 1], cardIndex);
				m_TabbTingCardData_Send[wChairID][0][m_cbTingParCount_Send - 1] = m_GameLogic.GetValue(num, m_cbTingPai_Send[j], m_TabbTingCardData_Send[wChairID][0][m_cbTingParCount_Send - 1]);
			}
		}
		//发送到数据


		if (m_cbTingParCount == 10)
		{
			m_TabbTingCardCount[wChairID][0] = 255;
			ZeroMemory(m_TabbTingCardData[wChairID][0], m_cbTingParCount);
			m_TingPaiNum[wChairID] = 255;
		}
		else
		{
			m_TabbTingCardCount[wChairID][0] = m_cbTingParCount;
			m_TingPaiNum[wChairID] = m_cbTingParCount;
		}


		//发送到数据
		if (m_cbTingParCount_Send == 10)
		{
			m_TabbTingCardCount_Send[wChairID][0] = 255;
			ZeroMemory(m_TabbTingCardData_Send[wChairID][0], m_cbTingParCount_Send);
			m_TingPaiNum[wChairID] = 255;
		}
		else
		{
			m_TabbTingCardCount_Send[wChairID][0] = m_cbTingParCount_Send;
			m_TingPaiNum_Send[wChairID] = m_cbTingParCount_Send;
		}
		//发送到数据
		return true;
	}
	return false;
}

void CTableFrameSink::HttpTingCard(WORD wChairID)
{
	CMD_S_TingCard strTingCard;
	ZeroMemory(&strTingCard, sizeof(strTingCard));


	strTingCard.bOutCardCout = m_TabbOutCardCout[wChairID];
	CopyMemory(strTingCard.bOutCardData, m_TabbOutCardData[wChairID], sizeof(m_TabbOutCardData[wChairID]));
	CopyMemory(strTingCard.bTingCardCount, m_TabbTingCardCount[wChairID], sizeof(m_TabbTingCardCount[wChairID]));
	CopyMemory(strTingCard.bTingCardData, m_TabbTingCardData[wChairID], sizeof(m_TabbTingCardData[wChairID]));

	/*strTingCard.bOutCardCout = m_TabbOutCardCout_Send[wChairID];
	CopyMemory(strTingCard.bOutCardData, m_TabbOutCardData_Send[wChairID], sizeof(m_TabbOutCardData_Send[wChairID]));
	CopyMemory(strTingCard.bTingCardCount, m_TabbTingCardCount_Send[wChairID], sizeof(m_TabbTingCardCount_Send[wChairID]));
	CopyMemory(strTingCard.bTingCardData, m_TabbTingCardData_Send[wChairID], sizeof(m_TabbTingCardData_Send[wChairID]));*/

	m_pITableFrame->SendTableData(wChairID, SUB_S_TING_CARD, &strTingCard, sizeof(strTingCard));
}

BYTE CTableFrameSink::GetNextJingCardData(BYTE caJingCardData)
{
	BYTE TmpCardData = 0;
	BYTE HuaSe = m_GameLogic.GetCardColor(caJingCardData);
	switch (HuaSe)
	{
	case 0:
	case 1:
	case 2:
	{
		if ((caJingCardData & MASK_VALUE) == 0x09)
		{
			TmpCardData = (caJingCardData & MASK_COLOR) | 0x01;
		}
		else
		{
			TmpCardData = caJingCardData + 1;
		}
		break;
	}
	case 3:
	{
		if ((caJingCardData & MASK_VALUE) == 0x04)
		{
			TmpCardData = (caJingCardData & MASK_COLOR) | 0x01;
		}
		else if ((caJingCardData & MASK_VALUE) == 0x07)
		{
			TmpCardData = caJingCardData - 2;
		}
		else
		{
			TmpCardData = caJingCardData + 1;
		}
		break;
	}
	default:
	{
		ASSERT(false);
		break;
	}
	}
	return TmpCardData;
}

BYTE CTableFrameSink::FanHuiBeiShu(WORD wChairID, int chr)
{
	if (m_FZ == 0)	//比精
	{
		BYTE HuPaiBeiShu = 1;//平胡1分				

		int i = 1;

		if (chr &CHR_PING_HU)	//平胡		
		{
			chr &= ~CHR_PING_HU;
		}

		if (chr &CHR_XIAO_QI_DUI)	//小七对		
		{
			chr &= ~CHR_XIAO_QI_DUI;
			i*=2;
		}

		if (chr &CHR_DA_QI_DUI)	//碰碰胡
		{
			chr &= ~CHR_DA_QI_DUI;
			i *= 2;
		}

		if (chr &CHR_SHISAN_LAN)	//十三烂
		{
			chr &= ~CHR_SHISAN_LAN;
			i *= 2;
		}

		if (chr &CHR_SHISAN_LAN && chr &CHR_QIXING)	//七星十三烂
		{
			chr &= ~CHR_SHISAN_LAN;
			chr &= ~CHR_QIXING;
			i *= 4;
		}

		if (chr &CHR_QING_YISE)//清一色
		{
			chr &= ~CHR_QING_YISE;
			i *= 2;
		}

		if (chr &CHR_ZI_YISE)//字一色
		{
			chr &= ~CHR_ZI_YISE;
			i *= 4;
		}

		if (chr &CHR_HUN_YISE)//混一色
		{
			chr &= ~CHR_HUN_YISE;
			i *= 2;
		}

		if (m_GangKai==1)		//杠开
		{
			i *= 2;
		}
		if (m_GangKai == 2)		//杠开
		{
			i *= 4;
		}

		if (chr &CHR_JING_DIAO)//精吊
		{
			chr &= ~CHR_JING_DIAO;
			i *= 2;
		}

		if (chr &CHR_JING_HUANYUAN)//精还原
		{
			chr &= ~CHR_JING_HUANYUAN;
			i *= 2;
		}

		if (chr &CHR_WU_JING)//无精
		{
			chr &= ~CHR_WU_JING;
			i *= 2;
		}

		if (m_IsShuangGangDiao)//双杠吊
		{
			i *= 2;
		}
		
		return HuPaiBeiShu*i;
	}
	else
	{
		BYTE HuPaiBeiShu = 2;//平胡2分
		//先判断是不是七星或者混一色                                 
		//int i = 1;

		switch (chr)
		{
		case CHR_PING_HU:{HuPaiBeiShu = 2; break; }				//平胡

		case CHR_SHISAN_LAN:{HuPaiBeiShu = 3; break; }			//十三烂

		case CHR_QIXING | CHR_SHISAN_LAN:{HuPaiBeiShu = 5; break; }	//七星十三烂

		case CHR_DA_QI_DUI:{HuPaiBeiShu = 5; break; }		//七大对 碰碰胡

		case CHR_QING_YISE | CHR_DA_QI_DUI:{HuPaiBeiShu = 20; break; }//清一色碰碰胡

		case CHR_ZI_YISE | CHR_DA_QI_DUI:{HuPaiBeiShu = 40; break; }//字一色碰碰胡

		case CHR_XIAO_QI_DUI:{HuPaiBeiShu = 10; break; }				//小七对

		case CHR_SIGUIYI:{HuPaiBeiShu = 4; break; }					//四归一

		case CHR_BAGUIYI:{HuPaiBeiShu = 8; break; }					//八归一

		case CHR_SHIERGUIYI:{HuPaiBeiShu = 16; break; }				//十二归一

		case CHR_XIAO_QI_DUI | CHR_SIGUIYI:{HuPaiBeiShu = 20; break; }	//四归一七对

		case CHR_XIAO_QI_DUI | CHR_BAGUIYI:{HuPaiBeiShu = 40; break; }	//八归一七对

		case CHR_XIAO_QI_DUI | CHR_SHIERGUIYI:{HuPaiBeiShu = 80; break; }	//十二归一七对

		case CHR_QING_YISE | CHR_XIAO_QI_DUI:{HuPaiBeiShu = 20; break; }	//清一色七对

		case CHR_ZI_YISE | CHR_XIAO_QI_DUI:{HuPaiBeiShu = 40; break; }		//字一色七对


		//文档没有 新加的
		case CHR_QING_YISE | CHR_XIAO_QI_DUI | CHR_SIGUIYI:{HuPaiBeiShu = 40; break; }	//清一色七对四归一

		case CHR_QING_YISE | CHR_XIAO_QI_DUI | CHR_BAGUIYI:{HuPaiBeiShu = 80; break; }	//清一色七对八归一

		case CHR_QING_YISE | CHR_XIAO_QI_DUI | CHR_SHIERGUIYI:{HuPaiBeiShu = 120; break; }	//清一色七对十二归一

		case CHR_ZI_YISE | CHR_XIAO_QI_DUI | CHR_SIGUIYI:{HuPaiBeiShu = 40; break; }	//清一色七对四归一

		case CHR_ZI_YISE | CHR_XIAO_QI_DUI | CHR_BAGUIYI:{HuPaiBeiShu = 80; break; }	//清一色七对八归一

		case CHR_ZI_YISE | CHR_XIAO_QI_DUI | CHR_SHIERGUIYI:{HuPaiBeiShu = 120; break; }	//清一色七对十二归一
		//文档没有 新加的


		case CHR_QING_YISE | CHR_ZHEN_HU:{HuPaiBeiShu = 10; break; }		//清一色真胡

		case CHR_ZI_YISE | CHR_ZHEN_HU:{HuPaiBeiShu = 20; break; }			//字一色真胡

		case CHR_QING_YISE | CHR_JIA_HU:{HuPaiBeiShu = 5; break; }			//清一色假胡

		case CHR_ZI_YISE | CHR_JIA_HU:{HuPaiBeiShu = 10; break; }			//字一色假胡

		case CHR_QING_YISE | CHR_JIA_HU | CHR_SIGUIYI:{HuPaiBeiShu = 10; break; }			//清一色假胡四归一

		case CHR_QING_YISE | CHR_ZHEN_HU | CHR_SIGUIYI:{HuPaiBeiShu = 20; break; }			//清一色真胡四归一

		case CHR_QING_YISE | CHR_JIA_HU | CHR_BAGUIYI:{HuPaiBeiShu = 20; break; }			//清一色假胡八归一

		case CHR_QING_YISE | CHR_ZHEN_HU | CHR_BAGUIYI:{HuPaiBeiShu = 40; break; }			//清一色真胡八归一

		case CHR_QING_YISE | CHR_JIA_HU | CHR_SHIERGUIYI:{HuPaiBeiShu = 40; break; }		//清一色假胡十二归一

		case CHR_QING_YISE | CHR_ZHEN_HU | CHR_SHIERGUIYI:{HuPaiBeiShu = 80; break; }		//清一色真胡十二归一

		//============
		case CHR_ZI_YISE | CHR_JIA_HU | CHR_SIGUIYI:{HuPaiBeiShu = 20; break; }				//字一色假胡四归一
																							  
		case CHR_ZI_YISE | CHR_ZHEN_HU | CHR_SIGUIYI:{HuPaiBeiShu = 40; break; }			//字一色真胡四归一
																							  
		case CHR_ZI_YISE | CHR_JIA_HU | CHR_BAGUIYI:{HuPaiBeiShu = 40; break; }				//字一色假胡八归一
																							  
		case CHR_ZI_YISE | CHR_ZHEN_HU | CHR_BAGUIYI:{HuPaiBeiShu = 80; break; }			//字一色真胡八归一
																							  
		case CHR_ZI_YISE | CHR_JIA_HU | CHR_SHIERGUIYI:{HuPaiBeiShu = 80; break; }			//字一色假胡十二归一
																							  
		case CHR_ZI_YISE | CHR_ZHEN_HU | CHR_SHIERGUIYI:{HuPaiBeiShu = 160; break; }		//字一色真胡十二归一

		//=================
		case CHR_QING_YISE | CHR_ZHEN_HU | CHR_SIGUIYI | CHR_XIAO_QI_DUI:{HuPaiBeiShu = 40; break; }				//清一色真胡四归一七对

		case CHR_QING_YISE | CHR_ZHEN_HU | CHR_BAGUIYI | CHR_XIAO_QI_DUI:{HuPaiBeiShu = 80; break; }				//清一色真胡八归一七对

		case CHR_QING_YISE | CHR_ZHEN_HU | CHR_SHIERGUIYI | CHR_XIAO_QI_DUI:{HuPaiBeiShu = 160; break; }				//清一色真胡十二归一七对

		case CHR_ZI_YISE | CHR_ZHEN_HU | CHR_SIGUIYI | CHR_XIAO_QI_DUI:{HuPaiBeiShu = 80; break; }					//字一色真胡四归一七对

		case CHR_ZI_YISE | CHR_ZHEN_HU | CHR_BAGUIYI | CHR_XIAO_QI_DUI:{HuPaiBeiShu = 160; break; }					//字一色真胡八归一七对

		case CHR_ZI_YISE | CHR_ZHEN_HU | CHR_SHIERGUIYI | CHR_XIAO_QI_DUI:{HuPaiBeiShu = 320; break; }				//字一色真胡十二归一七对

		case CHR_TIAN_HU:{HuPaiBeiShu = 20; break; }						//天胡

		case CHR_DI_HU:{HuPaiBeiShu = 10; break; }							//地胡
		default:
			break;
		}
		
		//if (m_GangKai)
		//{
		//	i *= 2;
		//}

		//int Ma=1;
		//if (m_gameConfig.fengding)			//马牌算分
		//{
		//	Ma=MaScore(wChairID);
		//}

		//m_HuP[wChairID] = HuPaiBeiShu * i*(Ma + 1);

		return HuPaiBeiShu /** i*(Ma + 1)*/;

	}
	
}

//发送操作协议
void CTableFrameSink::HttpUserOperate(WORD wChairID, WORD wProvideUser, int cbOperateCode, BYTE cbOperateCard, int cbActionMask, BYTE cbActionCard[3])
{
	CMD_S_OperateResult OperateResult;
	memset(&OperateResult, 0, sizeof(OperateResult));
	OperateResult.wOperateUser = wChairID;
	OperateResult.wProvideUser = wProvideUser;
	OperateResult.cbOperateCode = cbOperateCode;
	OperateResult.cbOperateCard = cbOperateCard;

	OperateResult.cbActionMask = cbActionMask;

	if (cbActionCard)
	{
		CopyMemory(OperateResult.cbActionCard, cbActionCard, sizeof(OperateResult.cbActionCard));
	}
	else
	{
		ZeroMemory(OperateResult.cbActionCard, sizeof(OperateResult.cbActionCard));
	}

	RepayRecord(INVALID_CHAIR, SUB_S_OPERATE_RESULT, &OperateResult, sizeof(OperateResult));
	//发送消息
	m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_OPERATE_RESULT, &OperateResult, sizeof(OperateResult));
	m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_OPERATE_RESULT, &OperateResult, sizeof(OperateResult));

}

bool CTableFrameSink::HuGameScore(WORD wChairID, WORD wProvideUser, int chr, bool IsDiHu)
{
	BYTE FanShu = FanHuiBeiShu(wChairID, chr);
	int GK = 1;
	if (m_GangKai)
	{
		GK *= 2;
	}
	
	int Ma = 0;//胡牌买马
	
	int Ying_Ma = 0;//庄家买马
	int Shu_Ma = 0;

	int TempHuSoure[4] = { 0, 0, 0, 0 };
	if (m_gameConfig.fengding)			//马牌算分
	{
		if (m_HuPaiMaiMa)
		{
			//if (m_IsDuoXiang)
			//{
			//	Ma = MaScore(wProvideUser);//乐安一炮多响输家抓自己的马
			//}
			//else
			//{
			Ma = MaScore(wChairID);
			//}

			if (!m_IsDuoXiang)
			{
				for (size_t i = 0; i < 4; i++)
				{
					if ((bIsTwoPlayer && i == 1) || i == wChairID)continue;
					for (size_t j = 0; j < 16; j++)
					{
						m_MaCard[i][j] = m_MaCard[wChairID][j];
					}
				}
			}
			
		}
		else if (m_ZhuangJia)
		{
			Ying_Ma = MaScore(wChairID);
			Shu_Ma = MaScore(wProvideUser, true);

			for (size_t i = 0; i < 4; i++)
			{
				if ((bIsTwoPlayer && i == 1) || i == m_wBankerUser)continue;
				for (size_t j = 0; j < 16; j++)
				{
					m_MaCard[m_wBankerUser][j] |= m_MaCard[i][j];
				}
			}
			
			for (size_t i = 0; i < 4; i++)
			{
				if ((bIsTwoPlayer && i == 1) || i == m_wBankerUser)continue;
				for (size_t j = 0; j < 16; j++)
				{
					m_MaCard[i][j] = m_MaCard[m_wBankerUser][j];
				}
			}
			
		}
	}
	int t = FanShu;
	
	if (IsDiHu)
	{
		for (size_t i = 0; i < m_userCount; i++)
		{
			if (i == 1 && bIsTwoPlayer)continue;
			m_GameScore[i] -= 10;
			m_GameScore[wChairID] += 10;
			if (i == m_wBankerUser)
			{
				m_GameScore[i] -= 10;
				m_GameScore[wChairID] += 10;
			}
		}
	}
	else
	{
		//比精吃胡 点炮人出2其余出1
		if (m_FZ == 0 && wChairID == m_wBankerUser) //赢家是庄家
		{
			FanShu *= 2;
			for (size_t i = 0; i < m_userCount; i++)
			{
				if (i == 1 && bIsTwoPlayer)
				{
					continue;
				}
				if (i != wChairID &&i == wProvideUser)
				{
					m_GameScore[i] -= FanShu*m_gameConfig.wDiScore * 2;
					m_GameScore[wChairID] += FanShu*m_gameConfig.wDiScore * 2;
				}
				else
				{
					m_GameScore[i] -= FanShu*m_gameConfig.wDiScore;
					m_GameScore[wChairID] += FanShu*m_gameConfig.wDiScore;
				}
			}
		}
		else if (m_FZ == 0 && wChairID != m_wBankerUser)//赢家不是庄家
		{
			for (size_t i = 0; i < m_userCount; i++)
			{
				if (i == 1 && bIsTwoPlayer)
				{
					continue;
				}
				if (i != wChairID &&i == wProvideUser)
				{
					m_GameScore[i] -= FanShu*m_gameConfig.wDiScore * 2;
					m_GameScore[wChairID] += FanShu*m_gameConfig.wDiScore * 2;
					if (wProvideUser == m_wBankerUser)
					{
						m_GameScore[wProvideUser] -= FanShu*m_gameConfig.wDiScore * 2;
						m_GameScore[wChairID] += FanShu*m_gameConfig.wDiScore * 2;
					}
				}
				else
				{
					m_GameScore[i] -= FanShu*m_gameConfig.wDiScore;
					m_GameScore[wChairID] += FanShu*m_gameConfig.wDiScore;
					if (i == m_wBankerUser)
					{
						m_GameScore[i] -= FanShu*m_gameConfig.wDiScore;
						m_GameScore[wChairID] += FanShu*m_gameConfig.wDiScore;
					}
				}
			}
		}
		else												//非比精算分
		{
			if (m_gameConfig.winChoice != 0)
			{
				if (FanShu>m_gameConfig.winChoice)
				{
					FanShu = m_gameConfig.winChoice;
					m_HTScoreS[0] = 1;
				}
			}

			int temp = 1;
			int CardNum = m_GameLogic.GetCardCount(m_cbCardIndex[wChairID]);

			if (m_bIsPPDdanDiao && (chr & CHR_DA_QI_DUI) && (CardNum == 1))
			{
				temp = 2;
			}
			//for (size_t i = 0; i < m_userCount; i++)
			//{
				
				//if (i == wProvideUser)continue;
				//if (b_HuPai[i] == 0)continue;

			if (m_bIsZhuangjiaFanbei && (wChairID == m_wBankerUser || wProvideUser == m_wBankerUser))	//乐安不存在庄家翻倍
				{
					m_GameScore[wChairID] += (t*m_gameConfig.wDiScore) * 2 * temp*GK*(Ma + 1);
					m_GameScore[wProvideUser] -= (t*m_gameConfig.wDiScore) * 2 * temp*GK*(Ma + 1);

					m_ZGameScore[wChairID] += (FanShu*m_gameConfig.wDiScore) * 2 * temp*GK*(Ma + 1);
					m_ZGameScore[wProvideUser] -= (FanShu*m_gameConfig.wDiScore) * 2 * temp*GK*(Ma + 1);

					TempHuSoure[wChairID] += (FanShu*m_gameConfig.wDiScore) * 2 * temp*GK*(Ma + 1);
					TempHuSoure[wProvideUser] -= (FanShu*m_gameConfig.wDiScore) * 2 * temp*GK*(Ma + 1);
				}
				else
				{
					if (!m_gameConfig.fengding || m_HuPaiMaiMa)			//不买马或者胡牌买马
					{
						m_GameScore[wChairID] += (t*m_gameConfig.wDiScore)* temp*GK*(Ma + 1);
						m_GameScore[wProvideUser] -= (t*m_gameConfig.wDiScore)* temp*GK*(Ma + 1);

						m_ZGameScore[wChairID] += (FanShu*m_gameConfig.wDiScore)* temp*GK*(Ma + 1);
						m_ZGameScore[wProvideUser] -= (FanShu*m_gameConfig.wDiScore)* temp*GK*(Ma + 1);

						TempHuSoure[wChairID] += (FanShu*m_gameConfig.wDiScore)* temp*GK*(Ma + 1);
						TempHuSoure[wProvideUser] -= (FanShu*m_gameConfig.wDiScore)* temp*GK*(Ma + 1);
					}
					else if (m_ZhuangJia)	//庄家买马
					{
						m_GameScore[wChairID] += (t*m_gameConfig.wDiScore)* temp*GK;
						m_GameScore[wProvideUser] -= (t*m_gameConfig.wDiScore)* temp*GK;

						m_ZGameScore[wChairID] += (FanShu*m_gameConfig.wDiScore)* temp*GK;
						m_ZGameScore[wProvideUser] -= (FanShu*m_gameConfig.wDiScore)* temp*GK;

						TempHuSoure[wChairID] += (FanShu*m_gameConfig.wDiScore)* temp*GK;
						TempHuSoure[wProvideUser] -= (FanShu*m_gameConfig.wDiScore)* temp*GK;
					}
				}
			//}

			if (m_ZhuangJia)
			{
				m_GameScore[m_wBankerUser] += (t*m_gameConfig.wDiScore)* temp*GK*(Ying_Ma);
				m_GameScore[wProvideUser] -= (t*m_gameConfig.wDiScore)* temp*GK*(Ying_Ma);

				m_ZGameScore[m_wBankerUser] += (t*m_gameConfig.wDiScore)* temp*GK*(Ying_Ma);
				m_ZGameScore[wProvideUser] -= (t*m_gameConfig.wDiScore)* temp*GK*(Ying_Ma);

				TempHuSoure[m_wBankerUser] += (t*m_gameConfig.wDiScore)* temp*GK*(Ying_Ma);
				TempHuSoure[wProvideUser] -= (t*m_gameConfig.wDiScore)* temp*GK*(Ying_Ma);

				m_GameScore[m_wBankerUser] -= (t*m_gameConfig.wDiScore)* temp*GK*(Shu_Ma);
				m_GameScore[wChairID] += (t*m_gameConfig.wDiScore)* temp*GK*(Shu_Ma);

				m_ZGameScore[m_wBankerUser] -= (t*m_gameConfig.wDiScore)* temp*GK*(Shu_Ma);
				m_ZGameScore[wChairID] += (t*m_gameConfig.wDiScore)* temp*GK*(Shu_Ma);

				TempHuSoure[m_wBankerUser] -= (t*m_gameConfig.wDiScore)* temp*GK*(Shu_Ma);
				TempHuSoure[wChairID] += (t*m_gameConfig.wDiScore)* temp*GK*(Shu_Ma);

			}

		}
	}

	for (BYTE i = 0; i < m_userCount; i++)
	{
		m_lGameScore[i] += TempHuSoure[i];
		m_lGameTatolScore[i] += TempHuSoure[i];
	}
	

	return true;
}

bool CTableFrameSink::GetWindEatCards(BYTE cbCurrentIndex, BYTE cbEatKind, BYTE cbRemoveCards[2])
{
	// 东南西北的索引：东=27(0x31), 南=28(0x32), 西=29(0x33), 北=30(0x34)
	static const BYTE WIND_CARDS[4] = { 0x31, 0x32, 0x33, 0x34 };

	BYTE cbCurrentWindIndex = cbCurrentIndex - 27;

	// 定义四种固定组合
	static const BYTE WIND_COMBOS[4][3] = {
			{ 0, 1, 2 }, // 东南西 (0=东,1=南,2=西)
			{ 1, 2, 3 }, // 南西北 (1=南,2=西,3=北)
			{ 2, 3, 0 }, // 西北东 (2=西,3=北,0=东)
			{ 3, 0, 1 }  // 北东西 (3=北,0=东,1=南)
	};

	// 检查当前牌在哪个组合中，并且吃牌类型是否匹配
	for (int combo = 0; combo < 4; combo++) {
		// 检查当前牌是否在此组合中
		bool found = false;
		int pos = -1;
		for (int i = 0; i < 3; i++) {
			if (WIND_COMBOS[combo][i] == cbCurrentWindIndex) {
				found = true;
				pos = i;
				break;
			}
		}

		if (!found) continue;

		// 根据吃牌类型和位置确定是否正确
		switch (cbEatKind) {
		case WIK_LEFT:   // 左吃：当前牌必须是组合的第一张
			if (pos == 0) {
				cbRemoveCards[0] = WIND_CARDS[WIND_COMBOS[combo][1]]; // 第二张
				cbRemoveCards[1] = WIND_CARDS[WIND_COMBOS[combo][2]]; // 第三张
				return true;
			}
			break;

		case WIK_CENTER: // 中吃：当前牌必须是组合的第二张
			if (pos == 1) {
				cbRemoveCards[0] = WIND_CARDS[WIND_COMBOS[combo][0]]; // 第一张
				cbRemoveCards[1] = WIND_CARDS[WIND_COMBOS[combo][2]]; // 第三张
				return true;
			}
			break;

		case WIK_RIGHT:  // 右吃：当前牌必须是组合的第三张
			if (pos == 2) {
				cbRemoveCards[0] = WIND_CARDS[WIND_COMBOS[combo][0]]; // 第一张
				cbRemoveCards[1] = WIND_CARDS[WIND_COMBOS[combo][1]]; // 第二张
				return true;
			}
			break;
		}
	}

	return false;
}

void CTableFrameSink::Grab(WORD wChairID, WORD wProvideUser, BYTE cbOperateCard)
{
	/*if (cbOperateCard==m_aJingCardData)
	{
		m_TempJingScore[wChairID] += 2;
		m_TempJingScore[wProvideUser] -= 2;
	}
	else if (cbOperateCard == m_bJingCardData)
	{
		m_TempJingScore[wChairID] += 1;
		m_TempJingScore[wProvideUser] -= 1;
	}

	if (m_TempJingScore[wChairID]>=5)
	{
		m_CPG[wChairID] = wProvideUser;
	}
	if (m_TempJingScore[wChairID]<5)
	{
		m_CPG[wChairID] = 0;
	}*/
}

void CTableFrameSink::BijingScore(INT Temp[4], INT Score[4],BYTE aJing, BYTE bJing)
{
	INT JF[4] = {0};
	
	for (size_t i = 0; i < m_userCount; i++)
	{
		if (i == 1 && bIsTwoPlayer)
		{
			continue;
		}

		BYTE cbCardData[MAX_COUNT] = { 0 };
		BYTE cbCardCount = m_GameLogic.SwitchToCardData(m_cbCardIndex[i],cbCardData);

		for (size_t j = 0; j < MAX_COUNT; j++)
		{
			if (cbCardData[j] == aJing)
			{
				Temp[i] += 2;
			}
			else if (cbCardData[j] == bJing)
			{
				Temp[i]++;
			}
		}
	}
	
	//int numCG = 0;
	//if (m_gameConfig.playWay & 1)						//冲关
	//{
	//	for (size_t i = 0; i < m_userCount; i++)
	//	{
	//		if (i == 1 && bIsTwoPlayer)
	//		{
	//			continue;
	//		}
	//		if (Temp[i] >= 5)
	//		{
	//			numCG = (Temp[i] - 5) + 2;
	//			//Temp[i] *= T + 2;
	//		}
	//	}
	//}

	CopyMemory(JF, Temp, sizeof(JF));
	
	int foundIndex = -1;		//霸王精			
	int count = 0;	

	for (int i = 0; i < m_userCount; i++)
	{
		if (i == 1 && bIsTwoPlayer)
		{
			continue;
		}

		if (Temp[i] != 0)
		{
			foundIndex = i;
			count++;
		}
	}
	if (count==1)
	{
		Temp[foundIndex] *= 2;
	}

	for (int i = 0; i < m_userCount; i++)		//比精
	{
		if (i == 1 && bIsTwoPlayer)continue;
		for (int j = i + 1; j < m_userCount; j++)
		{
			if (i == 1 && bIsTwoPlayer || bIsTwoPlayer && (j == 1))continue;
			int Temp0 = Temp[i] - Temp[j];
			Score[i] += Temp0;
			Score[j] -= Temp0;
		}
	}

	//=================================================== 奖励分

	//冲关,冲关分是奖励分
	if (m_gameConfig.playWay & 1)
	{
		for (size_t i = 0; i < m_userCount; i++)
		{
			if (i == 1 && bIsTwoPlayer)continue;

			int FanBei = (JF[i] - 5) + 2;
			if (JF[i] >= 5)
			{
				int totalScore = FanBei * JF[i];
				int actualUserCount = bIsTwoPlayer ? 1 : (m_userCount - 1);

				if (m_CPG[i] != 0)//别人导致的冲关
				{
					Score[i] += totalScore * actualUserCount;
					Score[m_CPG[i]] -= totalScore * actualUserCount;
				}
				else			//自己冲关
				{
					for (size_t k = 0; k < m_userCount; k++)
					{
						if (k == i) continue;
						if (bIsTwoPlayer && k == 1) continue;
						Score[k] -= totalScore;
						Score[i] += totalScore;
					}

				}
			}
		}
	}
	

	int num = 0;
	for (int i = 0; i < m_userCount; i++)
	{
		if (i == 1 && bIsTwoPlayer)
		{
			continue;
		}
		num += JF[i];
	}
	if (num==10)//奖精
	{
		Score[m_wBankerUser] += (m_userCount - 1) * 2;
		for (size_t i = 0; i < m_userCount; i++)
		{
			if (i == 1 && bIsTwoPlayer)
			{
				continue;
			}
			if (i == m_wBankerUser) continue;
			else
			{
				Score[i] -= 2;
			}
		}
	}
	else if (num == 0)// 罚精
	{
		if (bIsTwoPlayer)
		{
			if (m_wBankerUser==0)
			{
				Score[m_wBankerUser] -= 2;
				Score[2] += 2;
			}
			else
			{
				Score[m_wBankerUser] -= 2;
				Score[0] += 2;
			}
		}
		else
		{
			Score[m_wBankerUser] -= (m_userCount - 1) * 2;
			for (size_t i = 0; i < m_userCount; i++)
			{
				if (i == m_wBankerUser) continue;
				else
				{
					Score[i] += 2;
				}
			}
		}
		
	}
}

int CTableFrameSink::MaScore(WORD wChairID, bool Fag)
{
	int Score = 0;

	if (bIsTwoPlayer)
	{
		if (wChairID == m_wBankerUser)
		{
			for (BYTE i = 0; i < 16; i++)
			{
				BYTE TempData = m_MaCard[wChairID][i] & 0x0f;
				if (TempData == 0x01 || TempData == 0x05 || TempData == 0x09)
				{
					Score++;

					if (Fag)
					{
						m_MaCard[wChairID][i] = (1 << 6) | m_MaCard[wChairID][i];
					}
					else
					{
						m_MaCard[wChairID][i] = (1 << 7) | m_MaCard[wChairID][i];
					}

				}

				
			}
		}
		else
		{
			for (BYTE i = 0; i < 16; i++)
			{
				BYTE TempData = m_MaCard[wChairID][i] & 0x0f;
				if (TempData == 0x02 || TempData == 0x06)
				{
					Score++;
					if (Fag)
					{
						m_MaCard[wChairID][i] = (1 << 6) | m_MaCard[wChairID][i];
					}
					else
					{
						m_MaCard[wChairID][i] = (1 << 7) | m_MaCard[wChairID][i];
					}
				}

				
			}
		}
	}
	else
	{

		if (wChairID == m_wBankerUser)//表示胡派人就是庄家，也是东方位
		{
			for (BYTE i = 0; i <16; i++)
			{
				BYTE TempData = m_MaCard[wChairID][i] & 0x0f;
				if (TempData == 0x01 || TempData == 0x05 || TempData == 0x09)
				{
					Score++;
					if (Fag)
					{
						m_MaCard[wChairID][i] = (1 << 6) | m_MaCard[wChairID][i];
					}
					else
					{
						m_MaCard[wChairID][i] = (1 << 7) | m_MaCard[wChairID][i];
					}
				}
				
			}
		}
		else if ((wChairID + 1) % m_userCount == m_wBankerUser)//表示胡牌人是庄家下家，也是南方位
		{
			if (m_userCount == GAME_PLAYER)
			{
				for (BYTE i = 0; i < 16; i++)
				{
					BYTE TempData = m_MaCard[wChairID][i] & 0x0f;
					if (TempData == 0x04 || TempData == 0x08)
					{
						Score++;
						if (Fag)
						{
							m_MaCard[wChairID][i] = (1 << 6) | m_MaCard[wChairID][i];
						}
						else
						{
							m_MaCard[wChairID][i] = (1 << 7) | m_MaCard[wChairID][i];
						}
					}
					
				}
			}
			else
			{
				for (BYTE i = 0; i < 16; i++)
				{
					BYTE TempData = m_MaCard[wChairID][i] & 0x0f;
					if (TempData == 0x03 || TempData == 0x07)
					{
						Score++;
						if (Fag)
						{
							m_MaCard[wChairID][i] = (1 << 6) | m_MaCard[wChairID][i];
						}
						else
						{
							m_MaCard[wChairID][i] = (1 << 7) | m_MaCard[wChairID][i];
						}
					}
					
				}
			}
		}
		else if ((wChairID + 2) % m_userCount == m_wBankerUser)//表示胡牌人是庄家下下家，也是西方位
		{
			if (m_userCount == GAME_PLAYER)
			{
				for (BYTE i = 0; i < 16; i++)
				{
					BYTE TempData = m_MaCard[wChairID][i] & 0x0f;
					if (TempData == 0x03 || TempData == 0x07)
					{
						Score++;
						if (Fag)
						{
							m_MaCard[wChairID][i] = (1 << 6) | m_MaCard[wChairID][i];
						}
						else
						{
							m_MaCard[wChairID][i] = (1 << 7) | m_MaCard[wChairID][i];
						}
					}
					
				}
			}
			else
			{
				for (BYTE i = 0; i < 16; i++)
				{
					BYTE TempData = m_MaCard[wChairID][i] & 0x0f;
					if (TempData == 0x02 || TempData == 0x06)
					{
						Score++;
						if (Fag)
						{
							m_MaCard[wChairID][i] = (1 << 6) | m_MaCard[wChairID][i];
						}
						else
						{
							m_MaCard[wChairID][i] = (1 << 7) | m_MaCard[wChairID][i];
						}
					}
					
				}
			}
		}
		else if ((wChairID + 3) % m_userCount == m_wBankerUser)//表示胡牌人是庄家下下下家，也是北方位
		{
			for (BYTE i = 0; i < 16; i++)
			{
				BYTE TempData = m_MaCard[wChairID][i] & 0x0f;
				if (TempData == 0x02 || TempData == 0x06)
				{
					Score++;
					if (Fag)
					{
						m_MaCard[wChairID][i] = (1 << 6) | m_MaCard[wChairID][i];
					}
					else
					{
						m_MaCard[wChairID][i] = (1 << 7) | m_MaCard[wChairID][i];
					}
				}
				
			}
		}
	}

	return Score;
}

int CTableFrameSink::AnalyseGangCardGuoGang(const BYTE cbCardIndex[MAX_INDEX], const tagWeaveItem WeaveItem[], BYTE cbWeaveCount, tagGangCardResult & GangCardResult, BYTE bProvideCard)
{
	//设置变量
	BYTE cbMaxIndex = MAX_INDEX;
	int cbActionMask = WIK_NULL;
	ZeroMemory(&GangCardResult, sizeof(GangCardResult));

	//手上杠牌
	for (BYTE i = 0; i < cbMaxIndex; i++)
	{
		if (cbCardIndex[i] == 4)
		{
			BYTE cbCardData = m_GameLogic.SwitchToCardData(i);
			cbActionMask |= WIK_AN_GANG;
			GangCardResult.cbCardData[GangCardResult.cbCardCount++] = cbCardData;
		}
	}

	//组合杠牌
	for (BYTE i = 0; i < cbWeaveCount; i++)
	{
		if (WeaveItem[i].cbWeaveKind == WIK_PENG)
		{
			if (cbCardIndex[m_GameLogic.SwitchToCardIndex(WeaveItem[i].cbCenterCard)] == 1)
			{
				cbActionMask |= WIK_BU_GANG;
				GangCardResult.cbCardData[GangCardResult.cbCardCount++] = WeaveItem[i].cbCenterCard | 0x40;
			}
		}
	}

	return cbActionMask;
}


