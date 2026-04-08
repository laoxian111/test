#ifndef TABLE_FRAME_SINKCXZ_HEAD_FILE
#define TABLE_FRAME_SINKCXZ_HEAD_FILE

#pragma once

#include "Stdafx.h"
#include "GameLogicCxz.h"
#include "ReplayRecordManager.h"
#include "data.h"
#include "CardTool.h"
//游戏桌子类
class CTableFrameSinkCxz : public ITableFrameSink, public ITableUserAction
{
	//游戏变量
private:
	bool							bIsTwoPlayer;							//是否二人玩法
	BYTE							bGameType;								//游戏玩法
	BYTE							m_BaoTing[GAME_PLAYER_3];					//单局是否报听
	BYTE							m_CardCount;							//麻将总数108/136
	BYTE							m_CardIndex;							//麻将索引27/34
	LONG							m_lSiceCount;							//骰子点数
	LONG							m_lSiceCount1;							//骰子点数
	WORD							m_wBankerUser;							//庄家用户
	WORD							m_wCardUser;							//发牌用户
	WORD							m_wNextBankerUser;						//下一个庄家
	int								m_lGameScore[GAME_PLAYER_3];				//单局游戏得分
	int								m_lGameTatolScore[GAME_PLAYER_3];			//单轮积分计算
    int								m_lGameTatolScoreSave[GAME_PLAYER_3];		//保存每轮结束得分
	BYTE							m_HuPai[GAME_PLAYER_3];					//玩家胡牌次数
	bool							b_HuPai[GAME_PLAYER_3];					//单局是否胡牌
	WORD							m_HuPaiPaiXing[GAME_PLAYER_3];             //单局胡牌牌型


	BYTE							m_GuoGang[GAME_PLAYER_3][MAX_COUNT];       //过杠牌值
	BYTE							m_GuoGangCount[GAME_PLAYER_3];             //过杠数目
	BYTE							m_GuoHu[GAME_PLAYER_3][MAX_COUNT];         //过胡牌值
	BYTE							m_GuoHuCount[GAME_PLAYER_3];               //过胡数目
	bool							m_isDianguo[GAME_PLAYER_3];				 //玩家是否点过

	BYTE							m_TingPaiNum[GAME_PLAYER_3];				 //记录听牌个数

	int								m_HuPaiLiuShui[16 * GAME_PLAYER];			//流水详情(特殊)

	BYTE							m_cbCardIndex[GAME_PLAYER_3][MAX_INDEX];	//用户扑克
	BYTE							m_bTrustee[GAME_PLAYER_3];				//是否托管
	BYTE							m_bReading[GAME_PLAYER_3];				//是否准备

	BYTE							m_cbQiangGangCardData[GAME_PLAYER_3];		//抢杠的牌
	bool							m_bPlayStatus[GAME_PLAYER_3];				//玩家状态
	std::list<DWORD>				m_offlineUsers;							//掉线的玩家

	BYTE							m_TabbOutCardCout[GAME_PLAYER_3];								//可以打出的牌就听牌的个数
	BYTE							m_TabbOutCardData[GAME_PLAYER_3][MAX_COUNT];					//具体打哪几张牌
	BYTE							m_TabbTingCardCount[GAME_PLAYER_3][MAX_COUNT];				//相对应打出牌可听牌个数，索引表示第几张，值是对应对应的听牌个数
	WORD							m_TabbTingCardData[GAME_PLAYER_3][MAX_COUNT][MAX_TING];		//具体听牌数据，一维索引表示打出牌的第几个，二维索引表示听牌的第几个，值表示牌数据
private:
	CMD_S_GameConfig				m_gameConfig;			//游戏配置
	bool							m_isCanOutCard;			//是否可以出牌
	bool							m_bDelete;				//是否解散房间
	bool							bIsHuang;

	//出牌信息
private:
	WORD							m_wOutCardUser;									//出牌用户
	BYTE							m_cbOutCardData;								//出牌扑克
	BYTE							m_cbOutCardAction;							    //出牌动作
	BYTE							m_cbOutCardCount;								//出牌数目
	BYTE							m_cbDiscardCount[GAME_PLAYER_3];					//丢弃数目
	BYTE							m_cbDiscardCard[GAME_PLAYER_3][40];				//丢弃记录
	BYTE							m_cbLastDisCardData[GAME_PLAYER_3][MAX_COUNT];	//每个玩家得记忆库，用于判断是否可以碰不
	BYTE							m_cbLastDisCount[GAME_PLAYER_3];					//每个玩家记忆库得个数

	//发牌信息
private:
	BYTE							m_cbSendCardData;						//发牌扑克
	BYTE							m_cbSendCardCount;						//发牌数目
	BYTE							m_cbLeftCardCount;						//剩余数目
	BYTE							m_cbRepertoryCard[MAX_REPERTORY_JZ1];	//库存扑克

	//运行变量
private:
	WORD							m_wResumeUser;							//还原用户（下一个用户？）
	WORD							m_wCurrentUser;							//当前用户
	WORD							m_wProvideUser;							//供应用户
	BYTE							m_cbProvideCard;						//供应扑克

	//状态变量
private:
	bool							m_bSendStatus;							//发牌状态
	WORD							m_wDianGangUser;						//点杠用户（如果是自己，表示暗杠，他人表示点杠）

	bool							m_bGangOutStatus;						//杠后炮
	BYTE							m_cbMingGang[GAME_PLAYER_3];			//明杠次数
	BYTE							m_cbAnGang[GAME_PLAYER_3];				//暗杠次数

	//用户状态
private:
	bool							m_bResponse[GAME_PLAYER_3];				//响应标志
	INT								m_cbUserAction[GAME_PLAYER_3];			//用户动作
	BYTE							m_cbOperateCard[GAME_PLAYER_3];			//操作扑克
	INT								m_cbPerformAction[GAME_PLAYER_3];		//执行动作

	//组合扑克
private:
	BYTE							m_cbWeaveItemCount[GAME_PLAYER_3];		//组合数目
	tagWeaveItem					m_WeaveItemArray[GAME_PLAYER_3][MAX_WEAVE];//组合扑克

	//组件变量
private:
	CGameLogicCxz					m_GameLogicCxz;						//游戏逻辑
	ITableFrame						* m_pITableFrame;						//框架接口
	const tagGameServiceOption		* m_pGameServiceOption;					//配置参数

	bool							m_bReplayRecordStart;					//是否开始录像
	std::vector<GameRecordPacket>	m_UserReplayRecord;						//对四个位置用户的数据的记录，用于回放。
	//bool							m_bReduceBean;							//是否已扣房卡（游戏豆）
	LONGLONG						m_lUserTmpScore[GAME_PLAYER_3];

	//函数定义
public:
	//构造函数
	CTableFrameSinkCxz();
	//析构函数
	virtual ~CTableFrameSinkCxz();

	//void ReduceBean();

	//基础接口
public:
	//释放对象
	virtual VOID Release() { delete this; }
	//接口查询
	virtual void * QueryInterface(const IID & Guid, DWORD dwQueryVer);

	//管理接口
public:
	//初始化
	virtual bool Initialization(IUnknownEx * pIUnknownEx);
	//复位桌子
	virtual VOID RepositionSink();

	//查询接口
public:
	virtual void DeletePrivateTable(bool bSendState = false);
	virtual bool ConcludeGame(BYTE cbGameStatus, bool bSendState = false)
	{
		//结束记录回放数据
		auto dataPair = RepayRecordEnd();
		//结束游戏
		m_pITableFrame->ConcludeGame(cbGameStatus, bSendState);
		return true;
	}
	//查询限额
	virtual SCORE QueryConsumeQuota(IServerUserItem * pIServerUserItem){  return 0; };
	//最少积分
	virtual SCORE QueryLessEnterScore(WORD wChairID, IServerUserItem * pIServerUserItem){ return 0; };
	//查询是否扣服务费
	virtual bool QueryBuckleServiceCharge(WORD wChairID){return true;}

	//查询总得分
	virtual int QueryTatolScore(WORD wChairID){ if (wChairID >= GAME_PLAYER || wChairID<0) ASSERT(false); return m_lGameTatolScore[wChairID]; }
	//查询单局得分
	virtual int QuerySingleScore(WORD wChairID){ if (wChairID >= GAME_PLAYER || wChairID < 0) ASSERT(false); return m_lGameScore[wChairID]; }
	//查询是否使用临时积分
	virtual bool QueryUseTemporaryScore() {
		return (0!=lstrlen(m_gameConfig.sPrivateTableID)); //私有房间私用临时积分
	}	
	//比赛接口
public:
	//设置基数
	virtual void SetGameBaseScore(LONG lBaseScore){};

	virtual void SetGameConfig(VOID * pDataBuffer, WORD wDataSize, std::wstring sPrivateRoomId);
	//游戏事件
public:
	bool RepayRecordStart();
	bool RepayRecordEnd();
	bool RepayRecord(WORD wChairID, WORD wSubCmdId, void* pData, WORD wSize);

//	bool CheckGameConclude();
public:
	//游戏开始
	virtual bool OnEventGameStart();
	//游戏结束
	virtual bool OnEventGameConclude(WORD wChairID, IServerUserItem * pIServerUserItem, BYTE cbReason, bool bSendState = false);
	//发送场景
	virtual bool OnEventSendGameScene(WORD wChiarID, IServerUserItem * pIServerUserItem, BYTE cbGameStatus, bool bSendSecret);

	//事件接口
public:
	//定时器事件
	virtual bool OnTimerMessage(DWORD wTimerID, WPARAM wBindParam);
	//数据事件
	virtual bool OnDataBaseMessage(WORD wRequestID, VOID * pData, WORD wDataSize) { return false; }
	//积分事件
	virtual bool OnUserScroeNotify(WORD wChairID, IServerUserItem * pIServerUserItem, BYTE cbReason) { return false; }

	//网络接口
public:
	//游戏消息处理
	virtual bool OnGameMessage(WORD wSubCmdID, VOID * pDataBuffer, WORD wDataSize, IServerUserItem * pIServerUserItem);
	//框架消息处理
	virtual bool OnFrameMessage(WORD wSubCmdID, VOID * pDataBuffer, WORD wDataSize, IServerUserItem * pIServerUserItem);

	//用户事件
public:
	//用户断线
	virtual bool OnActionUserOffLine(WORD wChairID,IServerUserItem * pIServerUserItem) { return true; }
	//用户重入	需要处理重新发送指令
	virtual bool OnActionUserConnect(WORD wChairID, IServerUserItem * pIServerUserItem);
	//用户坐下
	virtual bool OnActionUserSitDown(WORD wChairID,IServerUserItem * pIServerUserItem, bool bLookonUser);
	//用户起立
	virtual bool OnActionUserStandUp(WORD wChairID,IServerUserItem * pIServerUserItem, bool bLookonUser);
	//用户同意
	virtual bool OnActionUserOnReady(WORD wChairID,IServerUserItem * pIServerUserItem, void * pData, WORD wDataSize) { return true; }
	//用户准备
	//virtual bool OnActionUserReading(WORD wChairID);
	//游戏中途旁观进入
	virtual bool PerformLookonLogin(IServerUserItem * pIServerUserItem);
	//获取玩家托管状态
	virtual bool GetGameUserTrusteeStatus(WORD wChairID){ return false; }
	//获取桌子是否有托管机制
	virtual int GetGameTrustee(){ return 0; }
	//获取桌子是否当前局解散
	virtual bool GetGameDiss(){ return false; }

	//游戏事件
protected:
	//用户出牌
	bool OnUserOutCard(WORD wChairID, BYTE cbCardData, bool bTing = false);
	//用户操作
	bool OnUserOperateCard(WORD wChairID, int cbOperateCode, BYTE cbOperateCard);

	//辅助函数
protected:

	//发送操作
	bool SendOperateNotify();
	//派发扑克，bTail默认false正常抓牌
	bool DispatchCardData(WORD wCurrentUser,bool bTail=false,bool bTing= false);
	//响应判断
	bool EstimateUserRespond(WORD wCenterUser, BYTE cbCenterCard, enEstimatKind EstimatKind);
	//剩余数目
	BYTE RemainNum(WORD wChairId, const BYTE m_cbCard,BYTE bIndex);
	//听牌数据函数
	bool TingCard(WORD wChairID);
	//打出牌时固定听牌数据
	bool OutTingCard(WORD wChairID, BYTE cardIndex);
	//发送听牌协议
	void HttpTingCard(WORD wChairID);
	//返回胡牌牌型倍数,false表示正常胡，true表示杠上花
	BYTE FanHuiBeiShu(WORD wChairID, WORD failChairID, CChiHuRight chr, bool IsGang = false,bool IsZiMo = true);
	//是否有八个一样的牌
	bool isHasEightCard(WORD wChairID,BYTE CenterCard = 0);
};

//////////////////////////////////////////////////////////////////////////

#endif
