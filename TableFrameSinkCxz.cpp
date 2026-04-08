#include "StdAfx.h"
#include "TableFrameSinkCxz.h"


//构造函数
CTableFrameSinkCxz::CTableFrameSinkCxz():m_GameLogicCxz(this)
{
	//游戏变量
	bIsTwoPlayer = false;
	bGameType = 0;
	m_lSiceCount = 0;
	m_lSiceCount1 = 0;
	m_CardCount = 0;
	m_CardIndex = 0;
	m_wBankerUser = INVALID_CHAIR;
	m_wCardUser = INVALID_CHAIR;

	ZeroMemory(m_cbCardIndex,sizeof(m_cbCardIndex));
	ZeroMemory(m_bTrustee,sizeof(m_bTrustee));
	ZeroMemory(m_bPlayStatus,sizeof(m_bPlayStatus) );
	ZeroMemory(m_lGameScore, sizeof(m_lGameScore));
	ZeroMemory(m_lGameTatolScore, sizeof(m_lGameTatolScore));
	ZeroMemory(m_lGameTatolScoreSave, sizeof(m_lGameTatolScoreSave));
	ZeroMemory(m_HuPai, sizeof(m_HuPai));
	ZeroMemory(b_HuPai, sizeof(b_HuPai));
	ZeroMemory(m_HuPaiPaiXing, sizeof(m_HuPaiPaiXing));

	ZeroMemory(m_BaoTing, sizeof(m_BaoTing));
	ZeroMemory(m_GuoGang, sizeof(m_GuoGang));
	ZeroMemory(m_GuoGangCount, sizeof(m_GuoGangCount));
	ZeroMemory(m_GuoHu, sizeof(m_GuoHu));
	ZeroMemory(m_GuoHuCount, sizeof(m_GuoHuCount));
	ZeroMemory(m_isDianguo, sizeof(m_isDianguo));
	ZeroMemory(m_TingPaiNum, sizeof(m_TingPaiNum));
	
	ZeroMemory(m_TabbOutCardCout, sizeof(m_TabbOutCardCout));		//可以打出的牌就听牌的个数
	ZeroMemory(m_TabbOutCardData, sizeof(m_TabbOutCardData));		//具体打哪几张牌
	ZeroMemory(m_TabbTingCardCount, sizeof(m_TabbTingCardCount));	//相对应打出牌可听牌个数，索引表示第几张，值是对应对应的听牌个数
	ZeroMemory(m_TabbTingCardData, sizeof(m_TabbTingCardData));		//具体听牌数据，一维索引表示打出牌的第几个，二维索引表示听牌的第几个，值表示牌数据

	ZeroMemory(m_cbMingGang, sizeof(m_cbMingGang));				//明杠次数
	ZeroMemory(m_cbAnGang, sizeof(m_cbAnGang));					//暗杠次数
				
	//出牌信息
	m_cbOutCardData=0;
	m_cbOutCardCount=0;
	m_wOutCardUser=INVALID_CHAIR;
	ZeroMemory(m_cbDiscardCard,sizeof(m_cbDiscardCard));
	ZeroMemory(m_cbDiscardCount,sizeof(m_cbDiscardCount));
	ZeroMemory(m_cbLastDisCardData, sizeof(m_cbLastDisCardData));
	ZeroMemory(m_cbLastDisCount, sizeof(m_cbLastDisCount));

	//发牌信息
	m_cbSendCardData=0;
	m_cbSendCardCount=0;
	m_cbLeftCardCount=0;
	ZeroMemory(m_cbRepertoryCard,sizeof(m_cbRepertoryCard));

	//运行变量
	m_cbProvideCard=0;
	m_wResumeUser=INVALID_CHAIR;
	m_wCurrentUser=INVALID_CHAIR;
	m_wProvideUser=INVALID_CHAIR;

	//状态变量
	m_bSendStatus=false;
	m_bGangOutStatus = false;
	//用户状态
	ZeroMemory(m_bResponse,sizeof(m_bResponse));
	ZeroMemory(m_cbUserAction,sizeof(m_cbUserAction));
	ZeroMemory(m_cbOperateCard,sizeof(m_cbOperateCard));
	ZeroMemory(m_cbPerformAction,sizeof(m_cbPerformAction));

	//组合扑克
	ZeroMemory(m_WeaveItemArray,sizeof(m_WeaveItemArray));
	ZeroMemory(m_cbWeaveItemCount,sizeof(m_cbWeaveItemCount));

	//结束信息
	ZeroMemory(m_HuPai, sizeof(m_HuPai)); 
	ZeroMemory(m_HuPaiLiuShui, sizeof(m_HuPaiLiuShui));

	//组件变量
	m_pITableFrame=NULL;
	m_pGameServiceOption=NULL;

	for (int i = 0; i < GAME_PLAYER_3; ++i)
	{
		m_lUserTmpScore[i] = TEMP_MAX_SCORE;	//用户临时积分
	}
	bIsHuang = false;
	CardTool::OnParseConfig(L"cfg.ini");
	return;
}

//析构函数
CTableFrameSinkCxz::~CTableFrameSinkCxz(void)
{
	//组件变量
	m_pITableFrame = NULL;
	m_pGameServiceOption = NULL;
}

//接口查询
void * CTableFrameSinkCxz::QueryInterface(const IID & Guid, DWORD dwQueryVer)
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
bool CTableFrameSinkCxz::Initialization(IUnknownEx * pIUnknownEx)
{
	//查询接口
	ASSERT(pIUnknownEx!=NULL);
	m_pITableFrame=QUERY_OBJECT_PTR_INTERFACE(pIUnknownEx,ITableFrame);
	if (m_pITableFrame==NULL)
		return false;

	//获取参数
	m_pGameServiceOption=m_pITableFrame->GetGameServiceOption();
	ASSERT(m_pGameServiceOption!=NULL);

	//开始模式
	m_pITableFrame->SetStartMode(START_MODE_FULL_READY);

	return true;
}

//复位桌子
VOID CTableFrameSinkCxz::RepositionSink()
{
	//游戏变量
	m_lSiceCount=0;
	m_lSiceCount1 = 0;
	ZeroMemory(m_cbCardIndex,sizeof(m_cbCardIndex));
	ZeroMemory(m_bTrustee,sizeof(m_bTrustee));
	ZeroMemory(m_lGameScore,sizeof(m_lGameScore) );
	CopyMemory(m_lGameTatolScoreSave, m_lGameTatolScore, sizeof(m_lGameTatolScore));

	ZeroMemory(m_bPlayStatus,sizeof(m_bPlayStatus) );
	ZeroMemory(b_HuPai, sizeof(b_HuPai));
	ZeroMemory(m_HuPaiPaiXing, sizeof(m_HuPaiPaiXing));
	
	ZeroMemory(m_BaoTing, sizeof(m_BaoTing));
	ZeroMemory(m_GuoGang, sizeof(m_GuoGang));
	ZeroMemory(m_GuoGangCount, sizeof(m_GuoGangCount));
	ZeroMemory(m_GuoHu, sizeof(m_GuoHu));
	ZeroMemory(m_GuoHuCount, sizeof(m_GuoHuCount));
	ZeroMemory(m_isDianguo, sizeof(m_isDianguo));
	ZeroMemory(m_TingPaiNum, sizeof(m_TingPaiNum));
	

	ZeroMemory(m_TabbOutCardCout, sizeof(m_TabbOutCardCout));		//可以打出的牌就听牌的个数
	ZeroMemory(m_TabbOutCardData, sizeof(m_TabbOutCardData));		//具体打哪几张牌
	ZeroMemory(m_TabbTingCardCount, sizeof(m_TabbTingCardCount));	//相对应打出牌可听牌个数，索引表示第几张，值是对应对应的听牌个数
	ZeroMemory(m_TabbTingCardData, sizeof(m_TabbTingCardData));		//具体听牌数据，一维索引表示打出牌的第几个，二维索引表示听牌的第几个，值表示牌数据
	
	//出牌信息
	m_cbOutCardData=0;
	m_cbOutCardCount=0;
	m_wOutCardUser=INVALID_CHAIR;
	ZeroMemory(m_cbDiscardCard,sizeof(m_cbDiscardCard));
	ZeroMemory(m_cbDiscardCount,sizeof(m_cbDiscardCount));
	ZeroMemory(m_cbLastDisCardData, sizeof(m_cbLastDisCardData));
	ZeroMemory(m_cbLastDisCount, sizeof(m_cbLastDisCount));

	ZeroMemory(m_cbMingGang, sizeof(m_cbMingGang));			//明杠次数
	ZeroMemory(m_cbAnGang, sizeof(m_cbAnGang));				//暗杠次数

	//发牌信息
	m_cbSendCardData=0;
	m_cbSendCardCount=0;
	m_cbLeftCardCount=0;
	ZeroMemory(m_cbRepertoryCard,sizeof(m_cbRepertoryCard));

	//运行变量
	m_cbProvideCard = 0;
	m_wResumeUser = INVALID_CHAIR;
	m_wCurrentUser = INVALID_CHAIR;
	m_wProvideUser = INVALID_CHAIR;
	m_wBankerUser = INVALID_CHAIR;
	m_wBankerUser = INVALID_CHAIR;

	//状态变量
	m_bSendStatus=false;
	m_bGangOutStatus = false;

	//用户状态
	ZeroMemory(m_bResponse,sizeof(m_bResponse));
	ZeroMemory(m_cbUserAction,sizeof(m_cbUserAction));
	ZeroMemory(m_cbOperateCard,sizeof(m_cbOperateCard));
	ZeroMemory(m_cbPerformAction,sizeof(m_cbPerformAction));

	//组合扑克
	ZeroMemory(m_WeaveItemArray,sizeof(m_WeaveItemArray));
	ZeroMemory(m_cbWeaveItemCount,sizeof(m_cbWeaveItemCount));

	//结束信息
	bIsHuang = false;
	return;
}


bool CTableFrameSinkCxz::RepayRecordStart()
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

bool CTableFrameSinkCxz::RepayRecordEnd()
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

	for (int j = 0; j < GAME_PLAYER_3; ++j)
	{
		IServerUserItem * pIServerUserItem = m_pITableFrame->GetTableUserItem(j);
		if ((pIServerUserItem == NULL) /*|| (pIServerUserItem->IsClientReady() == false)*/)	
			continue;
		auto& chairInfo = urr.m_chairList[j];
		chairInfo.dwUserId = pIServerUserItem->GetUserID();
		chairInfo.wChairId = pIServerUserItem->GetChairID();
		lstrcpy(chairInfo.userName, pIServerUserItem->GetNickName());
		lstrcpy(chairInfo.headUrl, pIServerUserItem->GetUserInfo ()->szHeadUrl);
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

bool CTableFrameSinkCxz::RepayRecord(WORD wChairID, WORD wSubCmdId, void* pData, WORD wSize)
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
bool CTableFrameSinkCxz::OnEventGameStart()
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
	srand(time(0));

	if (1 == m_gameConfig.wHadPlayCount || m_wNextBankerUser == INVALID_CHAIR)
	{
		//确定庄家
		m_lSiceCount = MAKELONG(MAKEWORD(rand() % 6 + 1, rand() % 6 + 1), MAKEWORD(rand() % 6 + 1, rand() % 6 + 1));
		WORD wSice = WORD(m_lSiceCount & 0xffff);
		GameStart.cbFirstSaizi = HIBYTE(wSice);
		GameStart.cbSecondSaizi = LOBYTE(wSice);
		m_wBankerUser = (GameStart.cbFirstSaizi + GameStart.cbSecondSaizi -1) % wChairCount;
		if (bIsTwoPlayer) m_wBankerUser = (GameStart.cbFirstSaizi + GameStart.cbSecondSaizi - 1) % 2 ? 2 : 0;
		//m_wBankerUser = 0;

		//确定发牌玩家
		m_lSiceCount1 = MAKELONG(MAKEWORD(rand() % 6 + 1, rand() % 6 + 1), MAKEWORD(rand() % 6 + 1, rand() % 6 + 1));
		wSice = WORD(m_lSiceCount1 & 0xffff);
		GameStart.cbFirstSaizi = HIBYTE(wSice);
		GameStart.cbSecondSaizi = LOBYTE(wSice);
		m_wCardUser = (GameStart.cbFirstSaizi + GameStart.cbSecondSaizi -1) % wChairCount;
		if (bIsTwoPlayer) m_wCardUser = (GameStart.cbFirstSaizi + GameStart.cbSecondSaizi - 1) % 2 ? 2 : 0;
	}
	else
	{
		//确定庄家
		m_wBankerUser = m_wNextBankerUser;
		GameStart.cbFirstSaizi = 0;
		GameStart.cbSecondSaizi = 0;

		//确定发牌玩家
		m_lSiceCount1 = MAKELONG(MAKEWORD(rand() % 6 + 1, rand() % 6 + 1), MAKEWORD(rand() % 6 + 1, rand() % 6 + 1));
		WORD wSice = WORD(m_lSiceCount1 & 0xffff);
		GameStart.cbFirstSaizi = HIBYTE(wSice);
		GameStart.cbSecondSaizi = LOBYTE(wSice);
		m_wCardUser = (GameStart.cbFirstSaizi + GameStart.cbSecondSaizi-1) % wChairCount;
		if (bIsTwoPlayer) m_wCardUser = (GameStart.cbFirstSaizi + GameStart.cbSecondSaizi - 1) % 2 ? 2 : 0;
	}
    m_wNextBankerUser = INVALID_CHAIR;

	//混乱扑克
	m_lSiceCount = MAKELONG(MAKEWORD(rand() % 6 + 1, rand() % 6 + 1), MAKEWORD(rand() % 6 + 1, rand() % 6 + 1));
	m_cbLeftCardCount = m_GameLogicCxz.RandCardData(m_cbRepertoryCard,m_CardCount,m_gameConfig.RoomId);
	
	BYTE byTest[MAX_REPERTORY_JZ1] = { 0 };

	if (m_GameLogicCxz.PeiPai(byTest, m_CardCount))
	{
		CopyMemory(m_cbRepertoryCard, byTest, m_CardCount);
	}
	CardTool::OnWritePaiCardData(m_gameConfig.sPrivateTableID, m_gameConfig.wHadPlayCount, byTest, m_CardCount);
	CardTool::OnReadGameData(L"Table48.dat", (void*)byTest, m_CardCount);
	//分发扑克
	for (WORD i = 0; i < GAME_PLAYER_3; i++)
	{
		if (bIsTwoPlayer && i == 1)continue;
		//m_bPlayStatus[i] = true;
		m_cbLeftCardCount -= (MAX_COUNT - 1);//每一个玩家都发出去13张牌，还剩多少
		m_GameLogicCxz.SwitchToCardIndex(&m_cbRepertoryCard[m_cbLeftCardCount], MAX_COUNT - 1, m_cbCardIndex[i]);
	}

	//庄家听牌判断
	OutTingCard(m_wBankerUser, 0);

	//发送扑克,庄家摸牌
	m_cbSendCardCount++;
	m_cbSendCardData = m_cbRepertoryCard[--m_cbLeftCardCount];
	m_cbCardIndex[m_wBankerUser][m_GameLogicCxz.SwitchToCardIndex(m_cbSendCardData)]++;

	//设置变量
	m_cbProvideCard = 0;
	m_wProvideUser = m_wBankerUser;
	m_wCurrentUser = m_wBankerUser;

	//杠牌判断
	tagGangCardResult GangCardResult;
	BYTE ActionCard[3] = { 0 };//杠哪个牌
	m_cbUserAction[m_wBankerUser] |= m_GameLogicCxz.AnalyseGangCard(m_cbCardIndex[m_wBankerUser], m_CardIndex, NULL, 0, GangCardResult, 0, m_GuoGang[m_wBankerUser]);
	for (BYTE i = 0; i < GangCardResult.cbCardCount; i++)
	{
		ActionCard[i] = GangCardResult.cbCardData[i];
	}

	////胡牌判断
	CChiHuRight chr;
	if (m_gameConfig.playWay & CHK_YING_BA)
	{
		if (isHasEightCard(m_wBankerUser))
		{
			m_cbUserAction[m_wBankerUser] |= m_GameLogicCxz.AnalyseChiHuCard(m_cbCardIndex[m_wBankerUser], m_CardIndex, NULL, 0, 0, chr, bGameType);
		}
	}
	else
	{
		m_cbUserAction[m_wBankerUser] |= m_GameLogicCxz.AnalyseChiHuCard(m_cbCardIndex[m_wBankerUser], m_CardIndex, NULL, 0, 0, chr, bGameType);
	}
	
	m_cbProvideCard = m_cbSendCardData;
	m_wResumeUser = m_wCurrentUser;

	//听牌
	TingCard(m_wBankerUser);
	//听有数据发送听牌协议
	if (m_TabbOutCardCout[m_wBankerUser] > 0)
	{
		if (m_gameConfig.playWay & CHK_BAO_TING)
		{
			if (!(m_cbUserAction[m_wBankerUser] & WIK_ZI_MO))
				m_cbUserAction[m_wBankerUser] |= WIK_TING;
		}
	}

	for (BYTE i = 0; i < GAME_PLAYER_3; i++)
	{
		if (m_wBankerUser == i)continue;
		if (bIsTwoPlayer && i == 1)continue;
		OutTingCard(i,0);
	}

	//GameStart.wBankerUser = m_wBankerUser;
	//GameStart.cbLeftCardCount = m_cbLeftCardCount;

	//WORD wSice = WORD(m_lSiceCount & 0xffff);
	//GameStart.cbSaizi[2] = HIBYTE(wSice);
	//GameStart.cbSaizi[3] = LOBYTE(wSice);
	//GameStart.cbTotalCardCount = m_CardCount;

	//GameStart.cbCurrPlay = m_gameConfig.wHadPlayCount;
	//GameStart.cbOptTime = GAME_TIMEOUT;

	////发送数据
	//for (WORD i = 0; i < wChairCount; i++)
	//{
	//	//if (!m_bPlayStatus[i]) continue;
	//	if (bIsTwoPlayer && i == 1)continue;
	//	//设置变量
	//	GameStart.wCurrentUser = i;
	//	GameStart.cbUserAction = m_cbUserAction[i];
	//	ZeroMemory(GameStart.ActionCard, sizeof(GameStart.ActionCard));
	//	if (i == m_wCurrentUser)
	//	{
	//		if (m_cbCardIndex[m_wBankerUser][m_GameLogicCxz.SwitchToCardIndex(m_cbSendCardData)] > 0 && m_wBankerUser == i)
	//		{
	//			m_cbCardIndex[m_wBankerUser][m_GameLogicCxz.SwitchToCardIndex(m_cbSendCardData)]--;//从手上去掉抓的牌
	//		}
	//		else
	//		{
	//			return false;
	//		}
	//	}
	//	ZeroMemory(GameStart.cbCardData, sizeof(GameStart.cbCardData));
	//	m_GameLogicCxz.SwitchToCardData(m_cbCardIndex[i], m_CardIndex, &GameStart.cbCardData[MAX_COUNT*i]);
	//	if (i == m_wCurrentUser)
	//	{
	//		CopyMemory(GameStart.ActionCard, ActionCard, sizeof(ActionCard));
	//		GameStart.cbCardData[i * 14 + 13] = m_cbSendCardData;//把去掉的牌加到数组末尾，
	//		m_cbCardIndex[m_wBankerUser][m_GameLogicCxz.SwitchToCardIndex(m_cbSendCardData)]++;//把去掉的加进来
	//	}
	//	//发送数据
	//	m_pITableFrame->SendTableData(i, SUB_S_GAME_START, &GameStart, sizeof(GameStart));
	//}

	//听有数据发送听牌协议
	if (m_TabbOutCardCout[m_wBankerUser] > 0)
	{
		HttpTingCard(m_wBankerUser);
	}

	//用户回放
	//ZeroMemory(GameStart.cbCardData, sizeof(GameStart.cbCardData));
	//清手牌 旁观只能发一次
	m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_GAME_START, &GameStart, sizeof(GameStart));
	for (WORD i = 0; i < wChairCount; i++)
	{
		if (bIsTwoPlayer && i == 1)continue;
		m_GameLogicCxz.SwitchToCardData(m_cbCardIndex[i], m_CardIndex, &GameStart.cbCardData[MAX_COUNT*i]);
	}
	RepayRecord(INVALID_CHAIR, SUB_S_GAME_START, &GameStart, sizeof(GameStart));

	return true;
}

void CTableFrameSinkCxz::DeletePrivateTable(bool bSendState)
{
	tagScoreInfo ScoreInfoArray[GAME_PLAYER_3];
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
bool CTableFrameSinkCxz::OnEventGameConclude(WORD wChairID, IServerUserItem * pIServerUserItem, BYTE cbReason, bool bSendState)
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
		if (m_cbLeftCardCount <= 0 || bDelete)//荒庄了
		{
			if (!bDelete) GameEnd.bOptType = (bIsHuang == true ? 2 : 1);//庄荒了，需要返回信息
			else GameEnd.bOptType = 3;

			if (GameEnd.bOptType == 1)
			{//海底捞月
				GameEnd.bOptType = 1;
				GameEnd.HuPaiCard = m_cbProvideCard;
				GameEnd.wDianpao = m_wProvideUser;
				//统计积分,胡牌得分,玩家牌值
				for (WORD i = 0; i < GAME_PLAYER_3; i++)
				{
					if (bIsTwoPlayer && i == 1)continue;
					GameEnd.cbWanJiaScore[i] = m_lGameTatolScore[i];//各玩家积分3…………
					if (i == wChairID && (i == m_wProvideUser))continue;
					m_GameLogicCxz.SwitchToCardData(m_cbCardIndex[i], m_CardIndex, GameEnd.cbCardData[i]);
					if (b_HuPai[i])
					{
						GameEnd.wHuChairId[i] = m_HuPaiPaiXing[i];
					}
				}
				if ((wChairID == m_wProvideUser) && m_cbCardIndex[wChairID][m_GameLogicCxz.SwitchToCardIndex(m_cbProvideCard)]--)
				{
					//GameEnd.bHuPaiWanJia |= (1 << wChairID);
					GameEnd.wHuChairId[wChairID] = m_HuPaiPaiXing[wChairID];
					m_GameLogicCxz.SwitchToCardData(m_cbCardIndex[wChairID], m_CardIndex, GameEnd.cbCardData[wChairID]);
					BYTE TempWanJiaCardCount = m_GameLogicCxz.GetCardCount(m_cbCardIndex[wChairID], m_CardIndex);
					GameEnd.cbCardData[wChairID][TempWanJiaCardCount] = m_cbProvideCard;//手牌数据4……
					m_cbCardIndex[wChairID][m_GameLogicCxz.SwitchToCardIndex(m_cbProvideCard)]++;
				}
				if (GameEnd.wHuChairId[0] || GameEnd.wHuChairId[1] || GameEnd.wHuChairId[2] || GameEnd.wHuChairId[3])
				{
					m_wNextBankerUser = wChairID;

				}
				else
				{
					m_wNextBankerUser = m_wProvideUser;
				}
			}
			else
			{
				if (m_wBankerUser == 0 && bIsTwoPlayer) m_wNextBankerUser = 2;
				else
					m_wNextBankerUser = (m_wBankerUser + 0) % GAME_PLAYER_3;
				//黄庄了
				//统计玩家积分,牌值
				CMD_S_GangScore gs;
				ZeroMemory(&gs, sizeof(gs));
				gs.wChairId = INVALID_CHAIR;
				gs.cbOperateCode = WIK_NULL;

				for (WORD i = 0; i < GAME_PLAYER_3; i++)
				{
					if (bIsTwoPlayer && i == 1)continue;
					//GameEnd.cbWanJiaScore[i] = m_lGameTatolScore[i];//各玩家积分4…………
					//黄庄分数回退
					if (GameEnd.bOptType == 2)
					{
						m_lGameScore[i] = 0;
						gs.cbWanJiaScore[i] = GameEnd.cbWanJiaScore[i] = m_lGameTatolScore[i] = m_lGameTatolScoreSave[i];
					}
					else
					{
						gs.cbWanJiaScore[i] = GameEnd.cbWanJiaScore[i] = m_lGameTatolScore[i];
					}
					m_GameLogicCxz.SwitchToCardData(m_cbCardIndex[i], m_CardIndex, GameEnd.cbCardData[i]);
				}

				m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_GANG_SCORE, &gs, sizeof(gs));
				m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_GANG_SCORE, &gs, sizeof(gs));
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
			for (WORD i = 0; i < GAME_PLAYER_3; i++)
			{
				if (bIsTwoPlayer && i == 1)continue;
				GameEnd.cbWanJiaScore[i] = m_lGameTatolScore[i];//各玩家积分3…………
				if (i == wChairID && (m_wProvideUser == wChairID))continue;
				m_GameLogicCxz.SwitchToCardData(m_cbCardIndex[i], m_CardIndex, GameEnd.cbCardData[i]);
				if (b_HuPai[i])
				{
					//GameEnd.bHuPaiWanJia |= (1 << i);
					GameEnd.wHuChairId[i] = m_HuPaiPaiXing[i];
				}
			}
			if ((m_wProvideUser == wChairID) && m_cbCardIndex[wChairID][m_GameLogicCxz.SwitchToCardIndex(m_cbProvideCard)]--)
			{
				//GameEnd.bHuPaiWanJia |= (1 << wChairID);
				GameEnd.wHuChairId[wChairID] = m_HuPaiPaiXing[wChairID];
				m_GameLogicCxz.SwitchToCardData(m_cbCardIndex[wChairID], m_CardIndex, GameEnd.cbCardData[wChairID]);
				TempWanJiaCardCount = m_GameLogicCxz.GetCardCount(m_cbCardIndex[wChairID], m_CardIndex);
				GameEnd.cbCardData[wChairID][TempWanJiaCardCount] = m_cbProvideCard;//手牌数据4……
				m_cbCardIndex[wChairID][m_GameLogicCxz.SwitchToCardIndex(m_cbProvideCard)]++;
			}
			if (GameEnd.wHuChairId[0] || GameEnd.wHuChairId[1] || GameEnd.wHuChairId[2])
			{
				m_wNextBankerUser = wChairID;

				//一炮多响庄家判断
				for (int j = 1; j < GAME_PLAYER_3; j++)
				{
					if (bIsTwoPlayer && j == 1)continue;
					if (GameEnd.wHuChairId[(m_wProvideUser + j) % GAME_PLAYER_3])
					{
						m_wNextBankerUser = (m_wProvideUser + j) % GAME_PLAYER_3;
						break;
					}
				}

			}
			else
			{
				m_wNextBankerUser = m_wProvideUser;
			}
		}

		GameEnd.bLeftCardCount = m_cbLeftCardCount;//剩余牌输量6…………
		CopyMemory(GameEnd.bLeftCardDada, m_cbRepertoryCard, m_cbLeftCardCount);//剩余牌值7………………
		CopyMemory(GameEnd.bZimo, m_HuPai, sizeof(m_HuPai));//玩家胡牌次数8…………
		GameEnd.playGameNum = m_gameConfig.wHadPlayCount;//得到第几局了，10…………
		for (BYTE i = 0; i < GAME_PLAYER; i++)
		{
			if (i < GAME_PLAYER_3)
				m_HuPaiLiuShui[(m_gameConfig.wHadPlayCount - 1) * 4 + i] = m_lGameScore[i];
			else
				m_HuPaiLiuShui[(m_gameConfig.wHadPlayCount - 1) * 4 + i] = 0;
		}
		CopyMemory(GameEnd.lGameScoreDetail, m_HuPaiLiuShui, sizeof(m_HuPaiLiuShui));//游戏流水，10…………

		//数据处理
		int iSendLen = 0;
		CMD_S_GameEnd GameEndBuffer;
		BYTE *pOutData = (BYTE *)&GameEndBuffer;
		BYTE *pInData = (BYTE *)&GameEnd;
		ZeroMemory(&GameEndBuffer, sizeof(GameEndBuffer));
		CopyMemory(pOutData, &GameEnd, 90);
		iSendLen = iSendLen + 90;
		pInData = pInData + 90;
		pOutData = pOutData + 90;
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

		tagScoreInfo ScoreInfoArray[GAME_PLAYER_3];
		ZeroMemory(&ScoreInfoArray, sizeof(ScoreInfoArray));
		for (WORD i = 0; i < GAME_PLAYER_3; i++)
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
		for (WORD i = 0; i < GAME_PLAYER_3; i++)
		{
			m_GameLogicCxz.SwitchToCardData(m_cbCardIndex[i], m_CardIndex, GameEnd.cbCardData[i]);
		}

		//数据处理
		int iSendLen = 0;
		CMD_S_GameEnd GameEndBuffer;
		BYTE *pOutData = (BYTE *)&GameEndBuffer;
		BYTE *pInData = (BYTE *)&GameEnd;
		ZeroMemory(&GameEndBuffer, sizeof(GameEndBuffer));
		CopyMemory(pOutData, &GameEnd, 90);
		iSendLen = iSendLen + 90;
		pInData = pInData + 90;
		pOutData = pOutData + 90;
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
		tagScoreInfo ScoreInfoArray[GAME_PLAYER_3];
		ZeroMemory(&ScoreInfoArray, sizeof(ScoreInfoArray));
		for (WORD i = 0; i < GAME_PLAYER_3; i++)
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
bool CTableFrameSinkCxz::OnEventSendGameScene(WORD wChiarID, IServerUserItem * pIServerUserItem, BYTE cbGameStatus, bool bSendSecret)
{
	//这个座位号不可信，要做校验
	if (wChiarID >= MAX_CHAIR)
		return false;

	switch (cbGameStatus)
	{
	case GS_MJ_FREE:	//空闲状态
		{
			//变量定义
			CMD_S_StatusFree StatusFree;
			memset(&StatusFree,0,sizeof(StatusFree));

			//游戏房主基础配置
			CopyMemory(&StatusFree.gameConfig, &m_gameConfig, sizeof(CMD_S_GameConfig));

			for (int i = 0; i < GAME_PLAYER_3; i++)
			{
				if (bIsTwoPlayer && i == 1)continue;
				StatusFree.lUserTmpScore[i] = (INT)m_lGameTatolScore[i];
			}

			StatusFree.gameConfig.IsOwner = m_pITableFrame->GetPrivateTableOwnerID() == pIServerUserItem->GetUserID() ? 1 : 0;
			//构造数据
			StatusFree.UserStat = pIServerUserItem->GetUserInfo()->cbUserStatus;

			//发送场景
			return m_pITableFrame->SendGameScene(pIServerUserItem,&StatusFree,sizeof(StatusFree));
		}
	case GS_MJ_PLAY:	//游戏状态
		{
			//变量定义
			CMD_S_StatusPlay StatusPlay;
			memset(&StatusPlay,0,sizeof(StatusPlay));

			//游戏房主基础配置
			CopyMemory(&StatusPlay.gameConfig, &m_gameConfig, sizeof(CMD_S_GameConfig));
			CopyMemory(StatusPlay.lUserTmpScore, m_lGameTatolScore, sizeof(m_lGameTatolScore));

			StatusPlay.cbTotalCardCount = m_CardCount;
			StatusPlay.cbLeftCardCount = m_cbLeftCardCount;
			StatusPlay.gameConfig.IsOwner = m_pITableFrame->GetPrivateTableOwnerID() == pIServerUserItem->GetUserID() ? 1 : 0;

			//游戏变量
			StatusPlay.wBankerUser=m_wBankerUser;
			WORD wSice1 = WORD(m_lSiceCount1 & 0xffff);
			StatusPlay.lSiZi[0] = HIBYTE(wSice1);
			StatusPlay.lSiZi[1] = LOBYTE(wSice1);

			WORD wSice = WORD(m_lSiceCount & 0xffff);
			StatusPlay.lSiZi[2] = HIBYTE(wSice);
			StatusPlay.lSiZi[3] = LOBYTE(wSice);

			CopyMemory(StatusPlay.BaoTing, m_BaoTing, sizeof(m_BaoTing));
			CopyMemory(StatusPlay.cbDiscardCard, m_cbDiscardCard, sizeof(m_cbDiscardCard));
			CopyMemory(StatusPlay.cbDiscardCount, m_cbDiscardCount, sizeof(m_cbDiscardCount));

			for (BYTE i = 0; i < GAME_PLAYER_3; i++)
			{
				if (bIsTwoPlayer && i == 1)continue;
				StatusPlay.cbCardCount[i] = m_GameLogicCxz.GetCardCount(m_cbCardIndex[i], m_CardIndex);
			}
			m_GameLogicCxz.SwitchToCardData(m_cbCardIndex[wChiarID], m_CardIndex, StatusPlay.cbCardData);//玩家手牌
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
				if (m_cbUserAction[wChiarID] & (WIK_AN_GANG|WIK_BU_GANG))
				{
					tagGangCardResult GangCardResult;
					m_GameLogicCxz.AnalyseGangCard(m_cbCardIndex[wChiarID], m_CardIndex, m_WeaveItemArray[wChiarID], m_cbWeaveItemCount[wChiarID], GangCardResult, 0, m_GuoGang[wChiarID]);
					for (BYTE i = 0; i < GangCardResult.cbCardCount; i++)
					{
						StatusPlay.gangCards[i] = GangCardResult.cbCardData[i];
					}					
				}
				BYTE TempCardIndex[MAX_INDEX];
				CopyMemory(TempCardIndex, m_cbCardIndex[wChiarID], sizeof(TempCardIndex));
				BYTE TempCardData = m_GameLogicCxz.GetEndCard(m_cbCardIndex[wChiarID], m_CardIndex);
				TempCardIndex[m_GameLogicCxz.SwitchToCardIndex(TempCardData)]--;
				m_GameLogicCxz.SwitchToCardData(TempCardIndex, m_CardIndex, StatusPlay.cbCardData);
				BYTE cardNum = m_GameLogicCxz.GetCardCount(TempCardIndex, m_CardIndex);
				StatusPlay.cbCardData[cardNum] = TempCardData;//处理得到最后一张牌数据放最后
			}
			if (wChiarID == StatusPlay.wCurrentUser&&m_wCurrentUser != INVALID_CHAIR&&m_wCurrentUser == m_wProvideUser)//牌权是轮到他抓牌，未打出
			{
				ZeroMemory(StatusPlay.cbCardData, sizeof(StatusPlay.cbCardData));
				if (m_cbUserAction[wChiarID] & (WIK_AN_GANG | WIK_BU_GANG))
				{
					tagGangCardResult GangCardResult;
					m_GameLogicCxz.AnalyseGangCard(m_cbCardIndex[wChiarID], m_CardIndex, m_WeaveItemArray[wChiarID], m_cbWeaveItemCount[wChiarID], GangCardResult, 0, m_GuoGang[wChiarID]);
					for (BYTE i = 0; i < GangCardResult.cbCardCount; i++)
					{
						StatusPlay.gangCards[i] = GangCardResult.cbCardData[i];
					}
				}
				BYTE TempCardIndex[MAX_INDEX];
				CopyMemory(TempCardIndex, m_cbCardIndex[wChiarID], sizeof(TempCardIndex));
				BYTE TempIndex = m_GameLogicCxz.SwitchToCardIndex(m_cbProvideCard);
				if (m_cbCardIndex[wChiarID][TempIndex] == 0)
				{
					ASSERT(false); return false;
				}
				TempCardIndex[TempIndex]--;
				m_GameLogicCxz.SwitchToCardData(TempCardIndex, m_CardIndex, StatusPlay.cbCardData);
				BYTE cardNum = m_GameLogicCxz.GetCardCount(TempCardIndex, m_CardIndex);
				StatusPlay.cbCardData[cardNum] = m_cbProvideCard;//处理得到最后一张牌数据放最后
			}
			//组合扑克
			CopyMemory(StatusPlay.WeaveItemArray,m_WeaveItemArray,sizeof(m_WeaveItemArray));
			CopyMemory(StatusPlay.cbWeaveCount,m_cbWeaveItemCount,sizeof(m_cbWeaveItemCount));

			//发送场景
			return m_pITableFrame->SendGameScene(pIServerUserItem,&StatusPlay,sizeof(StatusPlay));
		}
	}
	return false;
}

//定时器事件
bool CTableFrameSinkCxz::OnTimerMessage(DWORD wTimerID, WPARAM wBindParam)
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
void CTableFrameSinkCxz::SetGameConfig(VOID * pDataBuffer, WORD wDataSize, std::wstring sPrivateRoomId)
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
	m_gameConfig.winChoice = ppConfig->bDuoLai; //胡牌选择
	m_gameConfig.playWay= ppConfig->wFengDing;  //玩法 32硬八张

	//bGameType = m_gameConfig.winChoice;
	//玩法不报听不带风不只自摸
	//m_gameConfig.playWay = 0;  //玩法
	if ((m_gameConfig.playWay & CHK_YING_BA) && (!(m_gameConfig.playWay & CHK_YIN_QI_DUI)))
	{
		bGameType = 1;
	}
	if (m_gameConfig.playWay & CHK_TWO_PLAYER)
	{
		bIsTwoPlayer = true;
		m_pITableFrame->SetStartMode(START_MODE_ALL_READY);
	}

	m_CardCount = MAX_REPERTORY_JZ1;
	m_CardIndex = MAX_INDEX1;

	m_pITableFrame->SetChairCount(GAME_PLAYER_3);
	ASSERT(m_gameConfig.wSubGameID >= 0);
}

//游戏消息处理
bool CTableFrameSinkCxz::OnGameMessage(WORD wSubCmdID, VOID* pDataBuffer, WORD wDataSize, IServerUserItem * pIServerUserItem)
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
	default:
		return false;
	}

	return false;
}
//框架消息处理
bool CTableFrameSinkCxz::OnFrameMessage(WORD wSubCmdID, VOID * pDataBuffer, WORD wDataSize, IServerUserItem * pIServerUserItem)
{
	return false;
}

//用户断线重连
bool CTableFrameSinkCxz::OnActionUserConnect(WORD wChairID, IServerUserItem * pIServerUserItem)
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
bool CTableFrameSinkCxz::OnActionUserSitDown(WORD wChairID, IServerUserItem * pIServerUserItem, bool bLookonUser)
{
	return true;
}

//游戏中途旁观进入
bool CTableFrameSinkCxz::PerformLookonLogin(IServerUserItem * pIServerUserItem)
{
	CMD_S_PangGuan StatusPlay;
	memset(&StatusPlay, 0, sizeof(StatusPlay));

	//游戏房主基础配置
	CopyMemory(&StatusPlay.gameConfig, &m_gameConfig, sizeof(CMD_S_GameConfig));
	CopyMemory(StatusPlay.lUserTmpScore, m_lGameTatolScore, sizeof(m_lGameTatolScore));
    StatusPlay.cbTotalCardCount = m_CardCount;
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

		WORD wSice = WORD(m_lSiceCount & 0xffff);
		StatusPlay.lSiZi[2] = HIBYTE(wSice);
		StatusPlay.lSiZi[3] = LOBYTE(wSice);

		CopyMemory(StatusPlay.BaoTing, m_BaoTing, sizeof(StatusPlay.BaoTing));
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

		for (BYTE i = 0; i < GAME_PLAYER_3; i++)
		{
			if (bIsTwoPlayer && i == 1)continue;
			StatusPlay.cbCardCount[i] = m_GameLogicCxz.GetCardCount(m_cbCardIndex[i], m_CardIndex);
		}
		//组合扑克
		CopyMemory(StatusPlay.WeaveItemArray, m_WeaveItemArray, sizeof(m_WeaveItemArray));
		CopyMemory(StatusPlay.cbWeaveCount, m_cbWeaveItemCount, sizeof(m_cbWeaveItemCount));
	}
	return m_pITableFrame->SendUserItemData(pIServerUserItem, SUB_S_PANGGUAN, &StatusPlay, sizeof(StatusPlay));
}

//用户起来
bool CTableFrameSinkCxz::OnActionUserStandUp(WORD wChairID, IServerUserItem * pIServerUserItem, bool bLookonUser)
{
	//庄家设置
	if (bLookonUser == false && !QueryUseTemporaryScore())
	{
		m_bTrustee[wChairID]=false;
		CMD_S_Trustee Trustee;
		Trustee.bTrustee=false;
		Trustee.wChairID = wChairID;

		RepayRecord(INVALID_CHAIR, SUB_S_TRUSTEE, &Trustee, sizeof(Trustee));
		m_pITableFrame->SendTableData(INVALID_CHAIR,SUB_S_TRUSTEE,&Trustee,sizeof(Trustee));
		m_pITableFrame->SendLookonData(INVALID_CHAIR,SUB_S_TRUSTEE,&Trustee,sizeof(Trustee));
	}

	return true;
}

//用户出牌
bool CTableFrameSinkCxz::OnUserOutCard(WORD wChairID, BYTE	cbCardData, bool isTing)
{

	//效验状态
	ASSERT(m_pITableFrame->GetGameStatus() == GS_MJ_PLAY);
	if (m_pITableFrame->GetGameStatus() != GS_MJ_PLAY) return true;

	//错误断言
	ASSERT(wChairID == m_wCurrentUser);
	ASSERT(m_GameLogicCxz.IsValidCard(cbCardData) == true);

	//效验参数
	if (bIsTwoPlayer && wChairID == 1)return false;
	if (wChairID != m_wCurrentUser) return false;
	if (m_GameLogicCxz.IsValidCard(cbCardData) == false) return false;
	if ((m_GameLogicCxz.GetCardCount(m_cbCardIndex[wChairID], m_CardIndex) - 2) % 3 != 0)
	{
		return false;
	}
	//删除扑克
	if (m_GameLogicCxz.RemoveCard(m_cbCardIndex[wChairID], cbCardData) == false)
	{
		ASSERT(FALSE);
		return false;
	}
	//清空过胡记录
	ZeroMemory(&m_GuoHu[wChairID], sizeof(m_GuoHu[wChairID]));
	m_GuoHuCount[wChairID] = 0;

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
		m_GuoHu[wChairID][m_GuoHuCount[wChairID]++] = cbCardData; //不能胡的牌

	//构造数据
	CMD_S_OutCard OutCard;
	OutCard.wOutCardUser = wChairID;
	OutCard.cbOutCardData = cbCardData;
	OutCard.bOptType = 0;

	//听牌
	OutTingCard(wChairID, m_GameLogicCxz.SwitchToCardIndex(m_cbOutCardData));

	RepayRecord(INVALID_CHAIR, SUB_S_OUT_CARD, &OutCard, sizeof(OutCard));

	//发送消息
	if (!isTing)
	{
		m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_OUT_CARD, &OutCard, sizeof(OutCard));
		m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_OUT_CARD, &OutCard, sizeof(OutCard));
	}

	m_wProvideUser = wChairID;
	m_cbProvideCard = cbCardData;

	//用户切换
	m_wCurrentUser = (wChairID + 1) % GAME_PLAYER_3;
	if (bIsTwoPlayer && m_wCurrentUser == 1)m_wCurrentUser++;
	//响应判断
	bool bAroseAction = false;

	if (!isTing)
		 bAroseAction = EstimateUserRespond(wChairID, cbCardData, EstimatKind_OutCard);

	//派发扑克
	if (bAroseAction == false)
		DispatchCardData(m_wCurrentUser);
	return true;

}

//用户操作
bool CTableFrameSinkCxz::OnUserOperateCard(WORD wChairID, int cbOperateCode, BYTE cbOperateCard)
{
	//效验状态
	ASSERT(m_pITableFrame->GetGameStatus()==GS_MJ_PLAY);
	if (m_pITableFrame->GetGameStatus()!=GS_MJ_PLAY)
		return true;	
	//效验用户
	if ((wChairID!=m_wCurrentUser)&&(m_wCurrentUser!=INVALID_CHAIR)) 
		return true;

	int FanKuiAction = WIK_NULL;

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
				m_GuoHu[wChairID][m_GuoHuCount[wChairID]++] = m_cbProvideCard;
			}
		}
		//设置变量
		m_bResponse[wChairID] = true;
		m_cbPerformAction[wChairID] = cbOperateCode;
		m_cbOperateCard[wChairID] = cbOperateCard;

		//动作优先级
		WORD TempUser = m_wProvideUser;
		for (WORD j = 0; j < GAME_PLAYER_3; j++)
		{		
			if (bIsTwoPlayer && j == 1)continue;
			TempUser = (TempUser + 1) % GAME_PLAYER_3;
			if (TempUser == wChairID)continue;
			//获取动作
			int cbUserAction = (m_bResponse[TempUser] == false) ? m_cbUserAction[TempUser] : m_cbPerformAction[TempUser];
			//优先级别
			BYTE cbUserActionRank = m_GameLogicCxz.GetUserActionRank(cbUserAction);
			BYTE cbTargetActionRank = m_GameLogicCxz.GetUserActionRank(cbOperateCode);
			//动作判断
			if (cbUserActionRank > cbTargetActionRank)
			{
				wTargetUser = TempUser;
				cbTargetAction = cbUserAction;
			}

			if (cbTargetActionRank == 4 && cbUserActionRank == cbTargetActionRank)
			{
				if (m_gameConfig.playWay & CHK_YING_BA)
				{
					//硬八张没有一炮多响
					//谁更接近供牌者那么目标玩家就是谁
					int a = (TempUser - m_wProvideUser > 0) ? TempUser - m_wProvideUser : TempUser - m_wProvideUser + GAME_PLAYER_3;
					int b = (wTargetUser - m_wProvideUser > 0) ? wTargetUser - m_wProvideUser : wTargetUser - m_wProvideUser + GAME_PLAYER_3;
					if (a < b)
					{
						wTargetUser = TempUser;
						cbTargetAction = cbUserAction;
					}

					if (m_bResponse[wTargetUser] == true)
					{
						break;
					}
					else
					{
						return true;
					}
				}
				else
				{
					if (m_bResponse[wTargetUser] == true)
					{
						wTargetUser = TempUser;
						cbTargetAction = cbUserAction;
					}
					else
					{
						return true;
					}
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
			OperateResult.cbActionMask = CHR_NULL;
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
				for (BYTE i = 0; i < GAME_PLAYER_3; i++)
				{
					if (i == m_wProvideUser)continue;
					if (m_gameConfig.playWay & CHK_YING_BA)
					{
						gs.lGangScore[i] -= m_gameConfig.wDiScore * 1;
					}
					else
					{
						gs.lGangScore[i] -= m_gameConfig.wDiScore * 5;
					}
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

				for (BYTE i = 0; i < GAME_PLAYER_3; i++)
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
		if (cbTargetAction&(WIK_PENG | WIK_MING_GANG))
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
			if (m_cbCardIndex[wTargetUser][m_GameLogicCxz.SwitchToCardIndex(m_cbProvideCard)] < 2)
			{
				return false;
			}
			BYTE cbRemoveCard[] = { m_cbProvideCard, m_cbProvideCard };
			VERIFY(m_GameLogicCxz.RemoveCard(m_cbCardIndex[wTargetUser], cbRemoveCard, 2));
			break;
		}
		case WIK_MING_GANG:		//明杠牌操作
		{
			//用户状态
			ZeroMemory(m_bResponse, sizeof(m_bResponse));
			ZeroMemory(m_cbUserAction, sizeof(m_cbUserAction));
			ZeroMemory(m_cbOperateCard, sizeof(m_cbOperateCard));
			ZeroMemory(m_cbPerformAction, sizeof(m_cbPerformAction));
			if (m_cbCardIndex[wTargetUser][m_GameLogicCxz.SwitchToCardIndex(m_cbProvideCard)] != 3)
			{
				return false;
			}
			BYTE cbRemoveCard[] = { m_cbProvideCard, m_cbProvideCard, m_cbProvideCard };
			VERIFY(m_GameLogicCxz.RemoveCard(m_cbCardIndex[wTargetUser], cbRemoveCard, CountArray(cbRemoveCard)));
			break;
		}
		case WIK_CHI_HU:
		{
			int TempAction;
			CChiHuRight chr[GAME_PLAYER_3];

			CMD_S_ChiHu ChiHu;
			memset(&ChiHu, 0, sizeof(ChiHu));
			BYTE TempCardData = cbTargetCard;
			for (BYTE i = 0; i < GAME_PLAYER_3; i++)
			{
				if (bIsTwoPlayer && i == 1)continue;
				chr[i].SetEmpty();
				if (i == m_wProvideUser)continue;
				//硬八张没有一炮多响
				if (m_gameConfig.playWay & CHK_YING_BA)
				{
					if (i != wTargetUser) continue;
				}
				if (m_cbPerformAction[i] == WIK_CHI_HU)
				{
					//砍胡判断
					BYTE tingCount = m_TingPaiNum[i];
					TempAction |= m_GameLogicCxz.AnalyseChiHuCard(m_cbCardIndex[i], m_CardIndex, m_WeaveItemArray[i],
						m_cbWeaveItemCount[i], m_cbProvideCard, chr[i], bGameType);

					//if (m_gameConfig.playWay & CHK_YING_BA)
					//{
					//	if (tingCount == 1)
					//	{
					//		chr[i] |= CHR_KAN_HU;
					//	}
					//}
					//else
					//{
					//	if (tingCount == 1)
					//	{
					//		if (!(chr[i] & CHR_CHI_HU).IsEmpty())
					//		{
					//			chr[i] = CHR_KAN_HU;
					//		}
					//	}
					//}

					if (TempAction == WIK_NULL)
					{
						ASSERT(false);
						return false;
					}
					m_HuPai[i]++;
					b_HuPai[i] = TRUE;
					m_HuPaiPaiXing[i] = m_GameLogicCxz.GetChiHuActionPaiXing(chr[i]);
					ChiHu.wChiHuUser[i] = m_GameLogicCxz.GetChiHuActionPaiXing(chr[i]);
					if (m_bGangOutStatus)
					{
					//	ChiHu.wChiHuUser[i] |= CHR_QIANG_GANG_HU;
					}
					ChiHu.wProviderUser = m_wProvideUser;
					ChiHu.cbChiHuCard = m_cbProvideCard;
				}
			}
			ZeroMemory(m_bResponse, sizeof(m_bResponse));
			ZeroMemory(m_cbUserAction, sizeof(m_cbUserAction));
			ZeroMemory(m_cbOperateCard, sizeof(m_cbOperateCard));
			ZeroMemory(m_cbPerformAction, sizeof(m_cbPerformAction));

			//RepayRecord(INVALID_CHAIR, SUB_S_CHI_HU, &ChiHu, sizeof(ChiHu));
			//发送消息
			//m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_CHI_HU, &ChiHu, sizeof(ChiHu));
			//m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_CHI_HU, &ChiHu, sizeof(ChiHu));

			//积分变动
			CMD_S_GangScore gs;
			ZeroMemory(&gs, sizeof(gs));
			gs.wChairId = m_wProvideUser;
			gs.cbOperateCode = cbTargetAction;
			BYTE FanShu = 0;

			//分数变动计算
			for (BYTE i = 0; i < GAME_PLAYER_3; i++)
			{
				if (bIsTwoPlayer && i == 1)continue;
				if (ChiHu.wChiHuUser[i] != 0)
				{
					//胡牌人得分
					FanShu = FanHuiBeiShu(i, m_wProvideUser, chr[i], m_bGangOutStatus, false);
					gs.lGangScore[i] += m_gameConfig.wDiScore * FanShu;

					for (int k = 0; k < GAME_PLAYER_3; k++)
					{
						if (bIsTwoPlayer && i == 1)continue;
						if (k == i)continue;
						//其他两家扣分
						//非听牌玩法
						if (!(m_gameConfig.playWay & CHK_BAO_TING))
						{
							if (k == m_wProvideUser)
							{
								gs.lGangScore[m_wProvideUser] -= m_gameConfig.wDiScore * FanShu;

							}
							else
							{
								gs.lGangScore[k] -= 0;
							}
						}
						//听牌玩法
						else
						{
							//如果放炮者已报听
							if (m_BaoTing[m_wProvideUser])
							{
								gs.lGangScore[k] -= m_gameConfig.wDiScore * FanShu / 2;
							}
							else
							{
								if (k == m_wProvideUser)
								{
									gs.lGangScore[k] -= m_gameConfig.wDiScore * FanShu ;
								}
								else
								{
									gs.lGangScore[k] -= 0;
								}
							}
						}

					}
				}
			}

		   //总分数计算
			for (BYTE i = 0; i < GAME_PLAYER_3; i++)
			{
				if (bIsTwoPlayer && i == 1)continue;
				m_lGameScore[i] += gs.lGangScore[i];
				m_lGameTatolScore[i] += gs.lGangScore[i];
				gs.cbWanJiaScore[i] = m_lGameTatolScore[i];
			}

			m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_GANG_SCORE, &gs, sizeof(gs));
			m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_GANG_SCORE, &gs, sizeof(gs));
			for (BYTE i = 0; i < GAME_PLAYER_3; i++)
			{
				if (bIsTwoPlayer && i == 1)continue;
				gs.cbWanJiaScore[i] = m_lGameScore[i];
			}
			RepayRecord(INVALID_CHAIR, SUB_S_GANG_SCORE, &gs, sizeof(gs));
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
		if (OperateResult.cbOperateCode == WIK_PENG)
		{
			//听牌函数
			TingCard(wTargetUser);

			//听有数据发送听牌协议
			if (m_gameConfig.playWay & CHK_BAO_TING)
			{
				if (m_TabbOutCardCout[wTargetUser] > 0)
				{
					//HttpTingCard(wTargetUser);
					m_cbUserAction[wTargetUser] |= WIK_TING;
					OperateResult.cbActionMask |= WIK_TING;
				}
			
			}
			//杠牌分析
			
			tagGangCardResult GangCardResult;
			OperateResult.cbActionMask |= m_GameLogicCxz.AnalyseGangCard(m_cbCardIndex[wTargetUser], m_CardIndex, m_WeaveItemArray[wTargetUser], m_cbWeaveItemCount[wTargetUser], GangCardResult, 0, m_GuoGang[wTargetUser]);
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
			
			//杠牌立即算分
			CMD_S_GangScore gs;
			ZeroMemory(&gs, sizeof(gs));
			gs.wChairId = wTargetUser;
			gs.cbOperateCode = cbTargetAction;
			int TempScore = 0;

			//报听玩法，玩家已经报听
			if ((m_gameConfig.playWay & CHK_BAO_TING) && m_BaoTing[m_wProvideUser])
			{ 
				for (BYTE i = 0; i < GAME_PLAYER_3; i++)
				{
					if (bIsTwoPlayer && i == 1)continue;
					if (i == wTargetUser)continue;
					if (m_gameConfig.playWay & CHK_YING_BA)
					{
						gs.lGangScore[i] -= m_gameConfig.wDiScore * 1;
					}
					else
					{
						gs.lGangScore[i] -= m_gameConfig.wDiScore * 5;
					}
					m_lGameScore[i] += gs.lGangScore[i];
					m_lGameTatolScore[i] += gs.lGangScore[i];
					gs.cbWanJiaScore[i] = m_lGameTatolScore[i];
					TempScore -= gs.lGangScore[i];
				}
			}
			else
			{
				if (m_gameConfig.playWay & CHK_YING_BA)
				{
					gs.lGangScore[m_wProvideUser] -= m_gameConfig.wDiScore * 1 * 2;
				}
				else
				{
					gs.lGangScore[m_wProvideUser] -= m_gameConfig.wDiScore * 5;
				}
				m_lGameScore[m_wProvideUser] += gs.lGangScore[m_wProvideUser];
				m_lGameTatolScore[m_wProvideUser] += gs.lGangScore[m_wProvideUser];
				gs.cbWanJiaScore[m_wProvideUser] = m_lGameTatolScore[m_wProvideUser];
				TempScore -= gs.lGangScore[m_wProvideUser];

				for (BYTE i = 0; i < GAME_PLAYER_3; i++)
				{
					if (bIsTwoPlayer && i == 1)continue;
					if (i == wTargetUser || i == m_wProvideUser)continue;
					gs.lGangScore[i] -= 0;
					m_lGameScore[i] += gs.lGangScore[i];
					m_lGameTatolScore[i] += gs.lGangScore[i];
					gs.cbWanJiaScore[i] = m_lGameTatolScore[i];
					TempScore -= gs.lGangScore[i];
				}
				
			}
			gs.lGangScore[wTargetUser] += TempScore;
			m_lGameScore[wTargetUser] += gs.lGangScore[wTargetUser];
			m_lGameTatolScore[wTargetUser] += gs.lGangScore[wTargetUser];
			gs.cbWanJiaScore[wTargetUser] = m_lGameTatolScore[wTargetUser];

			m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_GANG_SCORE, &gs, sizeof(gs));
			m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_GANG_SCORE, &gs, sizeof(gs));
			for (BYTE i = 0; i < GAME_PLAYER_3; i++)
			{
				if (bIsTwoPlayer && i == 1)continue;
				gs.cbWanJiaScore[i] = m_lGameScore[i];
			}
			RepayRecord(INVALID_CHAIR, SUB_S_GANG_SCORE, &gs, sizeof(gs));				

			m_cbMingGang[wTargetUser]++;
			DispatchCardData(wTargetUser, true);
		}
		if (cbTargetAction == WIK_PENG&&m_TabbOutCardCout[wTargetUser] > 0)
		{
			HttpTingCard(wTargetUser);
		}
		return true;
	}

	//主动动作
	if (m_wCurrentUser==wChairID) //如果是摸牌用户的操作，比如自摸或者自杠,或者报听
	{
		/*
		if (cbOperateCode == WIK_NULL)
		{
			//用户状态
			ZeroMemory(m_bResponse, sizeof(m_bResponse));
			ZeroMemory(m_cbUserAction, sizeof(m_cbUserAction));
			ZeroMemory(m_cbOperateCard, sizeof(m_cbOperateCard));
			ZeroMemory(m_cbPerformAction, sizeof(m_cbPerformAction));
			return true;
		}
		//效验操作
		if ((cbOperateCode==WIK_NULL)||((m_cbUserAction[wChairID]&cbOperateCode)==0))
			return true;	
		*/
		
		if (cbOperateCode == WIK_NULL)
		{
			CMD_S_OperateResult OperateResult = { 0 };
			OperateResult.wOperateUser = wChairID;
			OperateResult.cbOperateCode = WIK_NULL;
			OperateResult.cbActionMask = CHR_NULL;
			RepayRecord(INVALID_CHAIR, SUB_S_OPERATE_RESULT, &OperateResult, sizeof(OperateResult));
		}

		//设置变量
		m_bSendStatus=true;
		//m_bEnjoinChiHu[m_wCurrentUser]=true;
		m_cbUserAction[m_wCurrentUser]=WIK_NULL;
		m_cbPerformAction[m_wCurrentUser]=WIK_NULL;

		bool bPublic=false;

		//执行动作
		switch (cbOperateCode)
		{
		case WIK_NULL:
		{  
			//自摸点过自动出牌
			if ((m_gameConfig.playWay & CHK_BAO_TING) && m_BaoTing[m_wCurrentUser])
				OnUserOutCard(m_wCurrentUser, m_cbSendCardData);
			return true;
		}
		case WIK_AN_GANG:			//暗杠牌操作
		{
			//扑克效验
			ASSERT((cbOperateCode == WIK_AN_GANG) || (m_GameLogicCxz.IsValidCard(cbOperateCard) == true));
			if ((cbOperateCode != WIK_AN_GANG) && (m_GameLogicCxz.IsValidCard(cbOperateCard) == false))
				return false;
			//变量定义
			BYTE cbWeaveIndex = 0xFF;
			BYTE cbCardIndex = m_GameLogicCxz.SwitchToCardIndex(cbOperateCard);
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
			
			CMD_S_GangScore gs;
			ZeroMemory(&gs, sizeof(gs));
			gs.wChairId = wChairID;
			gs.cbOperateCode = cbOperateCode;
			BYTE FanShu = 0;
			int TempScore = 0;
			for (BYTE i = 0; i < GAME_PLAYER_3;i++)
			{
				//if (i == wChairID)continue;
				if (wChairID == i || (i == 1 && bIsTwoPlayer))continue;
				if (m_gameConfig.playWay & CHK_YING_BA)
				{
					gs.lGangScore[i] -= m_gameConfig.wDiScore * 2;
				}
				else
				{
					gs.lGangScore[i] -= m_gameConfig.wDiScore * 10;
				}
				m_lGameScore[i] += gs.lGangScore[i];
				m_lGameTatolScore[i] += gs.lGangScore[i];
				gs.cbWanJiaScore[i] = m_lGameTatolScore[i];
				TempScore -= gs.lGangScore[i];
			}
			gs.lGangScore[wChairID] += TempScore;
			m_lGameScore[wChairID] += gs.lGangScore[wChairID];
			m_lGameTatolScore[wChairID] += gs.lGangScore[wChairID];
			gs.cbWanJiaScore[wChairID] = m_lGameTatolScore[wChairID];

			m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_GANG_SCORE, &gs, sizeof(gs));
			m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_GANG_SCORE, &gs, sizeof(gs));
			for (BYTE i = 0; i < GAME_PLAYER_3; i++)
			{
				if (bIsTwoPlayer && i == 1)continue;
				gs.cbWanJiaScore[i] = m_lGameScore[i];
			}
			RepayRecord(INVALID_CHAIR, SUB_S_GANG_SCORE, &gs, sizeof(gs));
		
			m_cbAnGang[wChairID]++;
			DispatchCardData(wChairID, true);
			return true;
		}
		case WIK_BU_GANG:
		{
			//扑克效验
			ASSERT( (cbOperateCode == WIK_BU_GANG) || (m_GameLogicCxz.IsValidCard(cbOperateCard) == true));
			if ((cbOperateCode != WIK_BU_GANG) && (m_GameLogicCxz.IsValidCard(cbOperateCard) == false))
				return false;
			BYTE cbWeaveIndex = 0xFF;
			BYTE cbCardIndex = m_GameLogicCxz.SwitchToCardIndex(cbOperateCard);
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

			//杠牌立即算分
			CMD_S_GangScore gs;
			ZeroMemory(&gs, sizeof(gs));
			gs.wChairId = wChairID;
			gs.cbOperateCode = cbOperateCode;
			BYTE FanShu = 0;
			int TempScore = 0;
			for (BYTE i = 0; i < GAME_PLAYER_3; i++)
			{
				//if (i == wChairID)continue;
				if (wChairID == i || (i == 1 && bIsTwoPlayer))continue;
				if (m_gameConfig.playWay & CHK_YING_BA)
				{
					gs.lGangScore[i] -= m_gameConfig.wDiScore * 1;
				}
				else
				{
					gs.lGangScore[i] -= m_gameConfig.wDiScore * 5;
				}
				m_lGameScore[i] += gs.lGangScore[i];
				m_lGameTatolScore[i] += gs.lGangScore[i];
				gs.cbWanJiaScore[i] = m_lGameTatolScore[i];
				TempScore -= gs.lGangScore[i];
			}
			gs.lGangScore[wChairID] += TempScore;
			m_lGameScore[wChairID] += gs.lGangScore[wChairID];
			m_lGameTatolScore[wChairID] += gs.lGangScore[wChairID];
			gs.cbWanJiaScore[wChairID] = m_lGameTatolScore[wChairID];

			m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_GANG_SCORE, &gs, sizeof(gs));
			m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_GANG_SCORE, &gs, sizeof(gs));
			for (BYTE i = 0; i < GAME_PLAYER_3; i++)
			{
				if (bIsTwoPlayer && i == 1)continue;
				gs.cbWanJiaScore[i] = m_lGameScore[i];
			}
			RepayRecord(INVALID_CHAIR, SUB_S_GANG_SCORE, &gs, sizeof(gs));
		
			m_cbMingGang[wChairID]++;
			DispatchCardData(wChairID, true);
			return true;
		}		
		case WIK_ZI_MO:
		{
			BYTE TempCardData = m_cbProvideCard;
			int TempAction;
			CChiHuRight chr;

			//测试打出胡牌是听的个数
			BYTE tingCount = m_TingPaiNum[wChairID];
			TempAction |= m_GameLogicCxz.AnalyseChiHuCard(m_cbCardIndex[wChairID], m_CardIndex, m_WeaveItemArray[wChairID],
				m_cbWeaveItemCount[wChairID], 0, chr, bGameType);

			//if (m_gameConfig.playWay & CHK_YING_BA)
			//{
			//	if (tingCount == 1)
			//	{
			//		chr |= CHR_KAN_HU;
			//	}
			//}
			//else
			//{
			//	if (tingCount == 1)
			//	{
			//		if (!(chr & CHR_CHI_HU).IsEmpty())
			//		{
			//			chr = CHR_KAN_HU;
			//		}
			//	}
			//}

			if (TempAction == WIK_NULL)
			{
				ASSERT(false);
				return false;
			}
			m_HuPai[wChairID]++;
			b_HuPai[wChairID] = TRUE;
			m_HuPaiPaiXing[wChairID] = m_GameLogicCxz.GetChiHuActionPaiXing(chr);
			CMD_S_ChiHu ChiHu;
			memset(&ChiHu, 0, sizeof(ChiHu));
			ChiHu.wChiHuUser[wChairID] = m_GameLogicCxz.GetChiHuActionPaiXing(chr);
			if (m_bGangOutStatus)
			{
			//	ChiHu.wChiHuUser[wChairID] |= CHR_GANG_HUA;
			}
			ChiHu.wProviderUser = wChairID;
			ChiHu.cbChiHuCard = m_cbProvideCard;

			RepayRecord(INVALID_CHAIR, SUB_S_CHI_HU, &ChiHu, sizeof(ChiHu));
			//发送消息
			m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_CHI_HU, &ChiHu, sizeof(ChiHu));
			m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_CHI_HU, &ChiHu, sizeof(ChiHu));

			//积分变动
			CMD_S_GangScore gs;			
			ZeroMemory(&gs, sizeof(gs));
			gs.wChairId = wChairID;
			gs.cbOperateCode = cbOperateCode;
			int TempInfoScore = 0;
			BYTE FanShu = 0;
			for (BYTE i = 0; i < GAME_PLAYER_3; i++) //各个玩家游戏积分变动
			{
				//if (i == wChairID)continue;
				if (wChairID == i || (i == 1 && bIsTwoPlayer))continue;
				FanShu = FanHuiBeiShu(wChairID, i, chr, m_bGangOutStatus, true);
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

			m_pITableFrame->SendTableData(INVALID_CHAIR, SUB_S_GANG_SCORE, &gs, sizeof(gs));
			m_pITableFrame->SendLookonData(INVALID_CHAIR, SUB_S_GANG_SCORE, &gs, sizeof(gs));
			for (BYTE i = 0; i < GAME_PLAYER_3; i++)
			{
				if (bIsTwoPlayer && i == 1)continue;
				gs.cbWanJiaScore[i] = m_lGameScore[i];
			}
			RepayRecord(INVALID_CHAIR, SUB_S_GANG_SCORE, &gs, sizeof(gs));
			OnEventGameConclude(wChairID, NULL, GER_NORMAL);
			return true;
		}
		case WIK_TING:
		{
			m_BaoTing[wChairID] = 1;

			CMD_S_OperateResult OperateResult;
			memset(&OperateResult, 0, sizeof(OperateResult));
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

			//出牌
			OnUserOutCard(wChairID, cbOperateCard, true);
			return true;

		}
		}
		return true;
	}
	return false;
}

//发送操作
bool CTableFrameSinkCxz::SendOperateNotify()
{
	//发送提示
	for (WORD i=0;i<GAME_PLAYER_3;i++)
	{
		if (bIsTwoPlayer && i == 1)continue;
		if (m_cbUserAction[i]!=WIK_NULL)
		{
			//构造数据
			CMD_S_OperateNotify OperateNotify;
			OperateNotify.wResumeUser=m_wResumeUser;
			OperateNotify.cbActionCard=m_cbProvideCard;
			OperateNotify.cbActionMask=m_cbUserAction[i];
			//RepayRecord(i, SUB_S_OPERATE_NOTIFY, &OperateNotify, sizeof(OperateNotify));
			//发送数据
			m_pITableFrame->SendTableData(i,SUB_S_OPERATE_NOTIFY,&OperateNotify,sizeof(OperateNotify));			
			OperateNotify.wResumeUser = i;
			RepayRecord(i, SUB_S_OPERATE_NOTIFY, &OperateNotify, sizeof(OperateNotify));
		}
	}
	return true;
}

//派发扑克,wCurrentUser表示给哪个用户 //派发扑克，bTail默认false正常抓牌,bTing false 正常添加丢棋牌
bool CTableFrameSinkCxz::DispatchCardData(WORD wCurrentUser, bool bTail,bool bTing)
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
			m_cbDiscardCard[m_wOutCardUser][m_cbDiscardCount[m_wOutCardUser] - 1] = ( 0x80 | m_cbOutCardData);
		else
			m_cbDiscardCard[m_wOutCardUser][m_cbDiscardCount[m_wOutCardUser] - 1] = m_cbOutCardData;
	}

	//荒庄结束
	if (m_cbLeftCardCount == 0)
	{
		m_wProvideUser = INVALID_CHAIR;
		bIsHuang = true;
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
	
	OutTingCard(wCurrentUser, 0);
	//发送扑克
	m_cbSendCardCount++;
	m_cbSendCardData = m_cbRepertoryCard[--m_cbLeftCardCount];

	//加牌
	m_cbCardIndex[wCurrentUser][m_GameLogicCxz.SwitchToCardIndex(m_cbSendCardData)]++;

	//自摸判断 
	//报听胡牌判断 报听后才可以胡牌
	if (m_gameConfig.playWay & CHK_BAO_TING )
	{ 
		if (m_BaoTing[wCurrentUser])
		{
			CChiHuRight chr;
			m_cbUserAction[wCurrentUser] |= m_GameLogicCxz.AnalyseChiHuCard(m_cbCardIndex[wCurrentUser], m_CardIndex, m_WeaveItemArray[wCurrentUser],
			m_cbWeaveItemCount[wCurrentUser], 0, chr, bGameType);
		}
	}
	else
	{
		CChiHuRight chr;
		if (m_gameConfig.playWay & CHK_YING_BA)
		{
			if (isHasEightCard(wCurrentUser))
			{
				m_cbUserAction[wCurrentUser] |= m_GameLogicCxz.AnalyseChiHuCard(m_cbCardIndex[wCurrentUser], m_CardIndex, m_WeaveItemArray[wCurrentUser],
					m_cbWeaveItemCount[wCurrentUser], 0, chr, bGameType);
			}
		}
		else
		{
			m_cbUserAction[wCurrentUser] |= m_GameLogicCxz.AnalyseChiHuCard(m_cbCardIndex[wCurrentUser], m_CardIndex, m_WeaveItemArray[wCurrentUser],
				m_cbWeaveItemCount[wCurrentUser], 0, chr, bGameType);
		}
		
	}

	//设置变量
	m_wProvideUser = wCurrentUser;
	m_cbProvideCard = m_cbSendCardData;

	//杠牌判断
	if (m_cbLeftCardCount >= 0)
	{
		tagGangCardResult GangCardResult;
		m_cbUserAction[wCurrentUser] |= m_GameLogicCxz.AnalyseGangCard(m_cbCardIndex[wCurrentUser], m_CardIndex,
			m_WeaveItemArray[wCurrentUser], m_cbWeaveItemCount[wCurrentUser], GangCardResult, m_cbSendCardData, m_GuoGang[wCurrentUser]);
		for (BYTE i = 0; i < GangCardResult.cbCardCount; i++)
		{
			ActionCard[i] = GangCardResult.cbCardData[i];
		}
	}

	//构造数据
	//听牌
	//报听玩法
	TingCard(wCurrentUser);
	if (m_gameConfig.playWay & CHK_BAO_TING)
	{  
		//该用户没有报听
		if (!m_BaoTing[wCurrentUser])
		{
			//有数据
			if (m_TabbOutCardCout[wCurrentUser] > 0)
			{  	
				//设置听标志
				m_cbUserAction[wCurrentUser] |= WIK_TING;
			}
		}
	}

	CMD_S_SendCard SendCard;
	ZeroMemory(&SendCard, sizeof(SendCard));
	SendCard.wCurrentUser = wCurrentUser;
	SendCard.bTail = bTail;
	SendCard.bLeftCardCount = m_cbLeftCardCount;
	SendCard.cbCardData = m_cbSendCardData;

	//RepayRecord(INVALID_CHAIR, SUB_S_SEND_CARD, &SendCard, sizeof(SendCard));
	//发送数据
	for (int i = 0; i < GAME_PLAYER_3; i++)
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

	//报听后当没有补杠暗杠操作时自动发牌
	if (m_gameConfig.playWay & CHK_BAO_TING)
	{
		if (m_BaoTing[wCurrentUser] && (!m_cbUserAction[wCurrentUser]))
		{
			//定时器任务
			WPARAM parm = (m_wCurrentUser << 8) | m_cbSendCardData;
			m_pITableFrame->SetGameTimer(1, 500, -1, parm);
		}
	}

	return true;
}

//响应判断
bool CTableFrameSinkCxz::EstimateUserRespond(WORD wCenterUser, BYTE cbCenterCard, enEstimatKind EstimatKind)
{
	//变量定义
	bool bAroseAction=false;
	//用户状态
	ZeroMemory(m_bResponse,sizeof(m_bResponse));
	ZeroMemory(m_cbUserAction,sizeof(m_cbUserAction));
	ZeroMemory(m_cbPerformAction,sizeof(m_cbPerformAction));

	//动作判断
	for (WORD i=0;i<GAME_PLAYER_3;i++)
	{
		bool bguohu = false;
		CChiHuRight chr;
		//用户过滤
		//if (wCenterUser==i) continue;
		if (wCenterUser == i || (i == 1 && bIsTwoPlayer))continue;
		//出牌类型
		if (EstimatKind == EstimatKind_OutCard)
		{
			if (!(m_gameConfig.playWay & CHK_ZHI_MO) && (!m_isDianguo[i]))
			{
				if (m_gameConfig.playWay & CHK_BAO_TING)
				{
					if (m_BaoTing[i])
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
							chr.SetEmpty();
							m_cbUserAction[i] = m_GameLogicCxz.AnalyseChiHuCard(m_cbCardIndex[i], m_CardIndex, m_WeaveItemArray[i], m_cbWeaveItemCount[i], cbCenterCard, chr, bGameType);
							if (m_cbUserAction[i] != NULL)
							{
								m_cbUserAction[i] = WIK_CHI_HU;
							}
						}
					}
				}
				else
				{
					for (int k = 0; k < m_GuoHuCount[i]; k++)
					{
						if (m_GuoHu[i][k] == cbCenterCard)
						{
							bguohu = true;
							break;
						}
					}

					if (!bguohu )
					{
						chr.SetEmpty();
						if (m_gameConfig.playWay & CHK_YING_BA)
						{
							if (isHasEightCard(i, cbCenterCard))
							{
								m_cbUserAction[i] = m_GameLogicCxz.AnalyseChiHuCard(m_cbCardIndex[i], m_CardIndex, m_WeaveItemArray[i], m_cbWeaveItemCount[i], cbCenterCard, chr, bGameType);
							}
						}
						else
						{
							m_cbUserAction[i] = m_GameLogicCxz.AnalyseChiHuCard(m_cbCardIndex[i], m_CardIndex, m_WeaveItemArray[i], m_cbWeaveItemCount[i], cbCenterCard, chr, bGameType);
						}
						
						if (m_cbUserAction[i] != NULL)
						{
							m_cbUserAction[i] = WIK_CHI_HU;
						}
					}
				}
			}

			//碰牌判断			
			//杠牌判断
			if (m_cbLeftCardCount >= 0)
			{
				if (m_gameConfig.playWay & CHK_BAO_TING)
				{
					if (!m_BaoTing[i])
					{
						m_cbUserAction[i] |= m_GameLogicCxz.EstimatePengCard(m_cbCardIndex[i], cbCenterCard);
					}
				}
				else
				{
					m_cbUserAction[i] |= m_GameLogicCxz.EstimatePengCard(m_cbCardIndex[i], cbCenterCard);
				}
				m_cbUserAction[i] |= m_GameLogicCxz.EstimateGangCard(m_cbCardIndex[i], cbCenterCard);
			}
		}

		if (EstimatKind == EstimatKind_GangCard)
		{
			if (!(m_gameConfig.playWay & CHK_ZHI_MO))
			{
				if (m_gameConfig.playWay & CHK_BAO_TING)
				{
					if (m_BaoTing[i])
					{
						chr.SetEmpty();
						m_cbUserAction[i] = m_GameLogicCxz.AnalyseChiHuCard(m_cbCardIndex[i], m_CardIndex, m_WeaveItemArray[i], m_cbWeaveItemCount[i], cbCenterCard, chr, bGameType);
						if (m_cbUserAction[i] != NULL)
						{
							m_cbUserAction[i] = WIK_CHI_HU;
						}
					}
				}
				else
				{
					chr.SetEmpty();
					if (m_gameConfig.playWay & CHK_YING_BA)
					{
						if (isHasEightCard(i, cbCenterCard))
							m_cbUserAction[i] = m_GameLogicCxz.AnalyseChiHuCard(m_cbCardIndex[i], m_CardIndex, m_WeaveItemArray[i], m_cbWeaveItemCount[i], cbCenterCard, chr, bGameType);
					}
					else
					{
						m_cbUserAction[i] = m_GameLogicCxz.AnalyseChiHuCard(m_cbCardIndex[i], m_CardIndex, m_WeaveItemArray[i], m_cbWeaveItemCount[i], cbCenterCard, chr, bGameType);
					}
					if (m_cbUserAction[i] != NULL)
					{
						m_cbUserAction[i] = WIK_CHI_HU;
					}
				}
			}

		}

		//结果判断
		if (m_cbUserAction[i] != WIK_NULL)
		{
			bAroseAction = true;
			
			/*
			if (m_cbUserAction[i]&(WIK_CHI_HU|WIK_PENG))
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
					/*
					else if (!(m_gameConfig.playWay & CHK_ZHI_MO))
					{
						//判断再次吃胡（倍数要大于之前的）
						for (int n = 0; n < m_TabbTingCardCount[i][0]; n++)
						{
							if (m_cbLastDisCardData[i][j] == m_GameLogicCxz.DeCodeCard(m_TabbTingCardData[i][0][n]))//之前可以胡牌但该玩家没胡
							{
								BYTE tingPaiFanShu = m_GameLogicCxz.DeCodeFanshu(m_TabbTingCardData[i][0][n]);//听牌的番数tingPaiFanShu

								BYTE FanShu = (m_gameConfig.IsFanBei) ? m_GameLogicCxz.GetChiHuActionBeiShu(chr) : 1;//响应者胡牌牌型番数
								if (tingPaiFanShu >= FanShu)
								{
									m_cbUserAction[i] = (m_cbUserAction[i] & (~(WIK_CHI_HU | WIK_PENG)));
									if (m_cbUserAction[i] == WIK_NULL)
										bAroseAction = false;
									break;
								}
							}
						}
					}
					
				}
			}*/
		}
	}

	//结果处理
	if (bAroseAction==true) 
	{
		//设置变量
		m_wProvideUser=wCenterUser;
		m_cbProvideCard=cbCenterCard;
		m_wResumeUser=m_wCurrentUser;
		m_wCurrentUser=INVALID_CHAIR;

		//发送提示
		SendOperateNotify();

		return true;
	}
	return false;
}

BYTE CTableFrameSinkCxz::RemainNum(WORD wChairId, const BYTE m_cbCard,BYTE bIndex)
{
	BYTE m_cbNum = 0;
	BYTE mCard[MAX_INDEX] = { 0 };
	BYTE TempIndex = m_GameLogicCxz.SwitchToCardIndex(m_cbCard);
	for (BYTE i = 0; i < GAME_PLAYER_3; i++)
	{
		if (i == wChairId)continue;
		if (i == 1 && bIsTwoPlayer)continue;
		m_cbNum += m_cbCardIndex[i][TempIndex];
	}
	for (BYTE i =0; i< m_cbLeftCardCount;i++)
	{
		if (TempIndex == m_GameLogicCxz.SwitchToCardIndex(m_cbRepertoryCard[i]))
			m_cbNum++;
	}

	//m_cbNum = 4 - mCard[TempIndex];
	ASSERT(m_cbNum >= 0 && m_cbNum <= 4);
	if (m_cbNum < 0 || m_cbNum>4)m_cbNum = 0;
	return m_cbNum;
}

bool CTableFrameSinkCxz::TingCard(WORD wChairID)
{
	m_TabbOutCardCout[wChairID] = 0;													//可以打出的牌就听牌的个数，当打出牌已经完成，默认255不存在
	ZeroMemory(m_TabbOutCardData[wChairID], sizeof(m_TabbOutCardData[wChairID]));		//具体打哪几张牌
	ZeroMemory(m_TabbTingCardCount[wChairID], sizeof(m_TabbTingCardCount[wChairID]));	//相对应打出牌可听牌个数，索引表示第几张，值是对应对应的听牌个数
	ZeroMemory(m_TabbTingCardData[wChairID], sizeof(m_TabbTingCardData[wChairID]));		//具体听牌数据，一维索引表示打出牌的第几个，二维索引表示听牌的第几个，值表示牌数据

	BYTE FanHui[MAX_INDEX] = { 0 };
	m_GameLogicCxz.IsCanChangCardAndCount(m_cbCardIndex[wChairID],m_CardIndex, FanHui);
	for (BYTE i = 0; i < m_CardIndex; i++)
	{
		if (m_cbCardIndex[wChairID][i] == 0)continue;
		if (--m_cbCardIndex[wChairID][i] < 0){ ASSERT(false); return false; }
		m_TabbOutCardData[wChairID][m_TabbOutCardCout[wChairID]] = m_GameLogicCxz.SwitchToCardData(i, m_CardIndex);
		BYTE m_cbTingPai[MAX_INDEX] = { 0 };//听牌数组，听哪个牌就把哪个牌设置为1
		BYTE m_cbTingParCount = 0;			//听牌数据
		if (m_GameLogicCxz.AnalyseTingCard(m_cbCardIndex[wChairID], m_CardIndex, m_WeaveItemArray[wChairID], m_cbWeaveItemCount[wChairID], m_cbTingPai, FanHui, bGameType))
		{
			for (BYTE j = 0; j < m_CardIndex; j++)
			{
				if (m_cbTingPai[j] > 0)
				{
					if (m_cbTingParCount == 9)
					{
						m_cbTingParCount++;
						break;
					}

					if (m_gameConfig.playWay & CHK_YING_BA)
					{
						if (!isHasEightCard(wChairID, m_GameLogicCxz.SwitchToCardData(j, m_CardIndex)))
						{
							continue;
						}
					}

					m_TabbTingCardData[wChairID][m_TabbOutCardCout[wChairID]][m_cbTingParCount++] = m_GameLogicCxz.SwitchToCardData(j, m_CardIndex);
					BYTE num = RemainNum(wChairID, m_TabbTingCardData[wChairID][m_TabbOutCardCout[wChairID]][m_cbTingParCount - 1], i);
					m_TabbTingCardData[wChairID][m_TabbOutCardCout[wChairID]][m_cbTingParCount - 1] = m_GameLogicCxz.GetValue(num, m_cbTingPai[j], m_TabbTingCardData[wChairID][m_TabbOutCardCout[wChairID]][m_cbTingParCount - 1]);
				}
			}
			if (m_cbTingParCount == 10)
			{
				m_TabbTingCardCount[wChairID][m_TabbOutCardCout[wChairID]] = 255;
				ZeroMemory(m_TabbTingCardData[wChairID][m_TabbOutCardCout[wChairID]], m_cbTingParCount);
			}
			else
				m_TabbTingCardCount[wChairID][m_TabbOutCardCout[wChairID]] = m_cbTingParCount;
		}
		if (m_cbTingParCount > 0)
			m_TabbOutCardCout[wChairID]++;
		else{ m_TabbOutCardData[wChairID][m_TabbOutCardCout[wChairID]] = 0; }
		m_cbCardIndex[wChairID][i]++;
	}
	return true;
}

bool CTableFrameSinkCxz::OutTingCard(WORD wChairID, BYTE cardIndex)
{
	m_TabbOutCardCout[wChairID] = 255;													//可以打出的牌就听牌的个数，当打出牌已经完成，默认255不存在
	ZeroMemory(m_TabbOutCardData[wChairID], sizeof(m_TabbOutCardData[wChairID]));		//具体打哪几张牌
	ZeroMemory(m_TabbTingCardCount[wChairID], sizeof(m_TabbTingCardCount[wChairID]));	//相对应打出牌可听牌个数，索引表示第几张，值是对应对应的听牌个数
	ZeroMemory(m_TabbTingCardData[wChairID], sizeof(m_TabbTingCardData[wChairID]));		//具体听牌数据，一维索引表示打出牌的第几个，二维索引表示听牌的第几个，值表示牌数据
	m_TingPaiNum[wChairID] = 0;

	BYTE m_cbTingPai[MAX_INDEX] = { 0 };//听牌数组，听哪个牌就把哪个牌设置为1
	BYTE m_cbTingParCount = 0;//听牌数据
	BYTE FanHui[MAX_INDEX] = { 0 };
	m_GameLogicCxz.IsCanChangCardAndCount(m_cbCardIndex[wChairID],m_CardIndex, FanHui);
	if (m_GameLogicCxz.AnalyseTingCard(m_cbCardIndex[wChairID], m_CardIndex, m_WeaveItemArray[wChairID], m_cbWeaveItemCount[wChairID], m_cbTingPai, FanHui, bGameType))
	{
		for (BYTE j = 0; j < m_CardIndex; j++)
		{
			if (m_cbTingPai[j] > 0)
			{
				if (m_cbTingParCount > 9)
				{
					m_cbTingParCount++;
					break;
				}

				if (m_gameConfig.playWay & CHK_YING_BA)
				{
					if (!isHasEightCard(wChairID, m_GameLogicCxz.SwitchToCardData(j, m_CardIndex)))
					{
						continue;
					}
				}

				m_TabbTingCardData[wChairID][0][m_cbTingParCount++] = m_GameLogicCxz.SwitchToCardData(j, m_CardIndex);
				BYTE num = RemainNum(wChairID, m_TabbTingCardData[wChairID][0][m_cbTingParCount - 1], cardIndex);
				m_TabbTingCardData[wChairID][0][m_cbTingParCount - 1] = m_GameLogicCxz.GetValue(num, m_cbTingPai[j], m_TabbTingCardData[wChairID][0][m_cbTingParCount - 1]);
			}
		}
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
		return true;
	}
	return false;
}

void CTableFrameSinkCxz::HttpTingCard(WORD wChairID)
{
	CMD_S_TingCard strTingCard;
	ZeroMemory(&strTingCard, sizeof(strTingCard));
	strTingCard.bOutCardCout = m_TabbOutCardCout[wChairID];
	CopyMemory(strTingCard.bOutCardData, m_TabbOutCardData[wChairID], sizeof(m_TabbOutCardData[wChairID]));
	CopyMemory(strTingCard.bTingCardCount, m_TabbTingCardCount[wChairID], sizeof(m_TabbTingCardCount[wChairID]));
	CopyMemory(strTingCard.bTingCardData, m_TabbTingCardData[wChairID], sizeof(m_TabbTingCardData[wChairID]));
	m_pITableFrame->SendTableData(wChairID, SUB_S_TING_CARD, &strTingCard, sizeof(strTingCard));
}

bool CTableFrameSinkCxz::isHasEightCard(WORD wChairID,BYTE CenterCard)
{
	int wanCount = 0; 
	int tiaoCount = 0; 
	int tongCount = 0;
	//手牌
	for (int i = 0; i < m_CardIndex; i++)
	{
		if (m_cbCardIndex[wChairID][i] > 0)
		{
			if (i < 9)
				wanCount += m_cbCardIndex[wChairID][i];
			if (i < 18 && i>=9)
				tiaoCount += m_cbCardIndex[wChairID][i];
			if (i < 27 && i>=18)
				tongCount += m_cbCardIndex[wChairID][i];
		}
	}
	//组合
	for (int i = 0; i < m_cbWeaveItemCount[wChairID]; i++)
	{
		BYTE card = m_WeaveItemArray[wChairID][i].cbCenterCard;
		if (m_GameLogicCxz.SwitchToCardIndex(card) < 9)
		{
			if (m_WeaveItemArray[wChairID][i].cbWeaveKind == WIK_AN_GANG || m_WeaveItemArray[wChairID][i].cbWeaveKind == WIK_BU_GANG)
			{
				wanCount += 4;
			}
			else
			{
				wanCount += 3;
			}
		}
		if (m_GameLogicCxz.SwitchToCardIndex(card) >= 9 && m_GameLogicCxz.SwitchToCardIndex(card) <18)
		{
			if (m_WeaveItemArray[wChairID][i].cbWeaveKind == WIK_AN_GANG || m_WeaveItemArray[wChairID][i].cbWeaveKind == WIK_BU_GANG)
			{
				tiaoCount += 4;
			}
			else
			{
				tiaoCount += 3;
			}
		}
		if (m_GameLogicCxz.SwitchToCardIndex(card) >= 18 && m_GameLogicCxz.SwitchToCardIndex(card) < 27)
		{
			if (m_WeaveItemArray[wChairID][i].cbWeaveKind == WIK_AN_GANG || m_WeaveItemArray[wChairID][i].cbWeaveKind == WIK_BU_GANG)
			{
				tongCount += 4;
			}
			else
			{
				tongCount += 3;
			}
		}
	}
	if (CenterCard)
	{
		if (m_GameLogicCxz.GetCardColor(CenterCard) == 0) wanCount++;
		if (m_GameLogicCxz.GetCardColor(CenterCard) == 1) tiaoCount++;
		if (m_GameLogicCxz.GetCardColor(CenterCard) == 2) tongCount++;
	}
	if (wanCount >= 8 || tiaoCount >= 8 || tongCount >= 8)
		return true;
	return false;
}



//返回胡牌牌型倍数,默认false
BYTE CTableFrameSinkCxz::FanHuiBeiShu(WORD winChairID, WORD failChairID, CChiHuRight chr, bool IsGang, bool IsZiMo)
{
	BYTE HuPaiBeiShu = 5;

	//平胡玩法
	if(m_gameConfig.winChoice == 0)
	{
		return HuPaiBeiShu;
	}

	//if (!(chr&CHR_QI_XIAO_DUI).IsEmpty())
	//{
	//	HuPaiBeiShu = 15;
	//	if (!(chr&CHR_HAO_HUA_QI_XIAO_DUI).IsEmpty())
	//	{
	//		HuPaiBeiShu += 15;
	//	}
	//	if (!(chr&CHR_QING_YI_SE).IsEmpty())
	//	{
	//		HuPaiBeiShu += 15;
	//	}
	//	if (m_gameConfig.playWay & CHK_YING_BA)
	//	{
	//		HuPaiBeiShu = 2 * HuPaiBeiShu / 3 ;
	//		if (!(chr&CHR_KAN_HU).IsEmpty())
	//		{
	//			HuPaiBeiShu += 4;
	//		}
	//		else
	//		{
	//			HuPaiBeiShu += 2;
	//		}
	//	}

	//}
	//else if (!(chr&CHR_QING_YI_SE).IsEmpty())
	//{
	//	HuPaiBeiShu = 15;
	//	if (!(chr&CHR_YI_TIAO_LONG).IsEmpty())
	//	{
	//		HuPaiBeiShu = 30;
	//	}
	//	if (m_gameConfig.playWay & CHK_YING_BA)
	//	{
	//		HuPaiBeiShu =2* HuPaiBeiShu / 3;
	//		if (!(chr&CHR_KAN_HU).IsEmpty())
	//		{
	//			HuPaiBeiShu += 4;
	//		}
	//		else
	//		{
	//			HuPaiBeiShu += 2;
	//		}
	//	}
	//}
	//else if (!(chr&CHR_YI_TIAO_LONG).IsEmpty())
	//{
	//	HuPaiBeiShu = 15;
	//	if (!(chr&CHR_QING_YI_SE).IsEmpty())
	//	{
	//		HuPaiBeiShu = 30;
	//	}
	//	if (m_gameConfig.playWay & CHK_YING_BA)
	//	{
	//		HuPaiBeiShu = 2* HuPaiBeiShu / 3;
	//		if (!(chr&CHR_KAN_HU).IsEmpty())
	//		{
	//			HuPaiBeiShu += 4;
	//		}
	//		else
	//		{
	//			HuPaiBeiShu += 2;
	//		}
	//	}
	//}
	////砍胡
	//else if (!(chr&CHR_KAN_HU).IsEmpty())
	//{
	//	HuPaiBeiShu = 10;
	//	if (m_gameConfig.playWay & CHK_YING_BA)
	//	{
	//		HuPaiBeiShu =  (1 + 1) * 2 ;
	//	}
	//}
	////平胡
	//else if (!(chr&CHR_CHI_HU).IsEmpty())
	//{
	//	HuPaiBeiShu = 5;
	//	if (m_gameConfig.playWay & CHK_YING_BA)
	//	{
	//		HuPaiBeiShu = 1 * 2;
	//	}
	//}
	//else
	//{
	//	ASSERT(false);
	//	HuPaiBeiShu = 5;
	//	if (m_gameConfig.playWay & CHK_YING_BA)
	//	{
	//		HuPaiBeiShu = 1 * 2;
	//	}
	//}
	return HuPaiBeiShu;
}
