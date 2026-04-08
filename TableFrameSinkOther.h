#ifndef TABLE_FRAME_SINK_OTHER_HEAD_FILE
#define TABLE_FRAME_SINK_OTHER_HEAD_FILE

#pragma once

#include "Stdafx.h"
#include "GameLogicOther.h"
#include "ReplayRecordManager.h"
#include "data.h"
#include "CardTool.h"
#include <vector>
#include <map>

//////////////////////////////////////////////////////////////////////////
// 游戏状态
enum GAME_STATUS
{
	GAME_STATUS_NOTSTART = 1,       //未开始
	GAME_STATUS_DEALING,            //发牌中
	GAME_STATUS_PLAYING,			//游戏中
	GAME_STATUS_LiangZha			//亮炸
};

enum JiaoDuActionMask:BYTE
{
	WIK_NULL0 = 0x0000,       //默认
	WIK_JiaoDu = 0x0001,      //叫独
	WIK_BuJiaoDu = 0x002,      //不叫独
	WIK_BaoBian = 0x0004,    //报边
};

enum PokerType :BYTE
{
	CARD_TYPE_SINGLE = 1,       //单张
	CARD_TYPE_PAIR,             //对子
	CARD_TYPE_THREE,            //三张二
	CARD_TYPE_SINGLE_STRAIGHT,  //单顺、五张或更多的连续单牌
	CARD_TYPE_PAIR_STRAIGHT,    //双顺、两对或更多的连续对牌
	CARD_TYPE_AIRPLANE,         //飞机 不带 三顺、二对或更多的连续对牌
	CARD_TYPE_510K,				//5 10 K 炸弹
	CARD_TYPE_BOMBKING,		    //王炸
	CARD_TYPE_BOMB,             //四张以上同牌、炸弹 轰
	CARD_TYPE_ERROR = 255
};

enum PokerActionMask : short
{
	WIK_NULLPTR = 0x0000,       //默认
	WIK_TISHI = 0x0001,      //提示
	WIK_YAOBUQI = 0x0002,    //要不起
	WIK_CHUPAI = 0x0004,     //出牌
	WIK_PASS = 0x0008,        //不出
	WIK_END=0x0010			//结束
};

// 出牌信息
struct OutCard
{
	WORD							wOutCardUser;							//出牌用户
	BYTE							cbOutCardData[HANDCARD_NUM_DD];			//出牌扑克
	BYTE							cbOutCardCount;							//出牌数目
	BYTE							cbOutCardType;                          //出牌类型
	BYTE							cbOutCardValue;							//牌眼(用于比较大小)
};

//统计炸弹
struct CardAndColor
{
	BYTE	Black;
	BYTE	Red;
	BYTE	Num;
	BYTE	Value;

	BYTE	TX;//红桃
	BYTE	MH;//梅花
	BYTE	HT;//黑体
	BYTE	FK;//放开
	CardAndColor()
		:Black(0), Red(0), Num(0), Value(0), TX(0), MH(0), HT(0), FK(0)
	{

	}

};

struct JiangBoomS
{
	int score;//获奖分数
	BYTE play[4];//向谁收奖

	JiangBoomS()
		:score(0)
	{
		ZeroMemory(play, sizeof(play));
	}
};

class CTableFrameSinkOther : public ITableFrameSink, public ITableUserAction
{
	//游戏变量
private:
	BYTE							m_userCount;						    //玩家数目
	bool							m_twoplay;								//是否为二人玩法
	WORD							m_wBankerUser;							//庄家用户
	WORD							m_wCardUser;							//发牌用户
	WORD							m_wNextBankerUser;						//下一个庄家
	WORD							m_wCurrentOperate;						//当前用户操作类型
	BYTE							m_cbCardNum;							//游戏牌数
	BYTE							m_IsStatus[GAME_PLAYER];				//每局结束选择阶段，时候选择了开始  1已选择
	int								m_nGameStatus;							//游戏状态
	BYTE							m_playGameNum;							//当前局数
	std::list<DWORD>				m_offlineUsers;							//掉线的玩家
	BYTE                            m_niaowang[GAME_PLAYER];				//鸟王玩家
	BYTE							m_JiangPai[4];							//奖牌玩家
	bool							jiangfa;								//是否奖罚
	bool							niaowang;								//是否鸟王
	bool							bIsNiao;								//是否四鸟王
	BYTE							m_cbUserYouShu[4];						//玩家游数
	BYTE							m_cbWinCount[4];						//单局输赢
	int								m_cbYouShu;								//游数统计
	int								m_cbplaynum;							//当前还在游戏的人数

	bool                            m_IsStart;								//是否开始

	WORD							m_CurrentJiaoDu;						//当前叫独玩家
	WORD							m_NextJiaoDu;							//下一个叫独玩家
	WORD                            m_cbActionMask;							//断线重连用，角度状态下的按钮

	BYTE                            m_IsJiaoDu[4];							//每个人的叫独状态
	int								m_IsJiaoDuNum;							//叫独完成进度
	bool                            m_IsJiaoDuPlay;							//有人叫独，游戏立马开始

	BYTE							m_Fenzu[4];								//玩家分组(四人不打独模式下才有用)

	bool							m_IsNew;								//有人出完牌了

	BYTE							m_LiangZha[50 * 4];						//炸牌

	BYTE							m_cbCardData[GAME_PLAYER][HANDCARD_NUM_DD];		//玩家手牌
	BYTE							m_cbCardIndex[GAME_PLAYER][CardType_DD];	//玩家手牌索引
	// 要牌状态
	BYTE							m_cbResponse[GAME_PLAYER];              //1:要不起|2:要了|0:未操作  出牌判定时需要：如果两家要不起，随意出牌；如果某家要了，需接上次出牌
	BYTE							m_cbOutCardUserFlag[GAME_PLAYER];		//玩家在本轮操作出牌或不出、要不起标识 默认0
	// 出牌信息
	OutCard                         m_struOutCard;							//上家出牌
	std::list<OutCard>				m_listOutCard;							//出牌记录
	BYTE                            m_cbOutCount[GAME_PLAYER];				//每个玩家出牌次数

	bool							m_isJieFeng[GAME_PLAYER];				//是否已经出现了一次接风
	// 出牌提示	--用于判断要不要的起
	BYTE							m_cbHintNum;							//提示数目
	BYTE							m_cbCurrentHintNum;						//当前提示数目
	BYTE							m_cbHintCard[MAX_HINT_NUM_Poker][HANDCARD_NUM_DD];		//提示记录

	// 出牌提示 --实际显示给前端的提示
	BYTE							m_cbHintNum_Show;							//提示数目
	BYTE							m_cbCurrentHintNum_Show;					//当前提示数目
	BYTE							m_cbHintCard_Show[MAX_HINT_NUM_Poker][HANDCARD_NUM_DD];	//提示记录
	//BYTE							m_cbHintCardType[300];					//提示记录对应牌型
	//// 发牌信息
	//BYTE							m_cbLeftCardCount;						//剩余数目
	//BYTE							m_cbRepertoryCard[MAX_REPERTORY_GT];	//库存扑克

	//分数计算
	int								m_TanPai[GAME_PLAYER];					//510k分数
	int								m_Niao[GAME_PLAYER];					//鸟分
	int								m_Jiang[GAME_PLAYER];					//奖罚分
	int								m_Bomb[GAME_PLAYER];					//炸弹分
	int								m_PaiMing[GAME_PLAYER];					//排名分
	int								m_Tong[GAME_PLAYER];					//筒数(单局)
	int                             m_GameTong[GAME_PLAYER];				//总计筒数
	int								m_IGameScoureDetail[4 * 16];			//流水详情

	//游戏模式
	bool							m_CardPlay;								//是否打牌
	bool							m_Wuwang;								//五王
	bool                            m_Jiangfen;								//一奖几分
	bool							m_Fafen;								//罚分模式 

	//打盾
	bool m_jiesansuanjiang;//解散算将
	bool m_wuzhabuda;//无炸不打
	bool m_dingjubuda;//定局不打
	bool m_mingduiyou;//明队友
	bool m_andu;//暗独
	bool m_Quankai;//0 全开炸弹 1 半开炸弹
	bool m_fengding;//0 无封顶  1十个将封顶
	bool m_Bajiang;//霸奖
	bool m_jiefeng;//0下家接风 1队友接风
	int  m_ma;//马数
	bool m_yuanzha;//原炸

	int m_boom[4][3];//每个玩家的炸弹数 0存炸弹 1存510k炸弹 2存王炸
	std::vector<std::vector<std::vector<BYTE>>> m_WuJiangBoom{ 4, std::vector<std::vector<BYTE>>() };//无奖炸弹
	std::vector<std::vector<std::vector<BYTE>>> m_JiangBoom{ 4, std::vector<std::vector<BYTE>>() };//有奖炸弹
	bool m_is510kboom[4];//玩家是否打出过510k炸弹
	bool m_isbajiang;//是否触发霸奖
	bool m_bajiang[4];//霸奖玩家

	std::vector<std::vector<JiangBoomS>> BaJiangBoom{ 4 };//有人霸奖或者中马之后用来翻倍分数的记录

	BYTE m_friendCard;//队友牌

	BYTE maCard[4];//马牌
	int	 maSoure[4][4];//中马奖分

	BYTE m_IsWin[4];//输赢统计

	BYTE temp_yuan[4];//原炸

	BYTE PlayGameType[4];//玩家状态

	bool TempWin[4];//刚赢，还没有收取510k分数
	bool TempWinnum[4];//刚赢，只持续一回合

	int playerbomb[4];//玩家出炸弹对应的奖励

	//是否触发定局不打
	bool IsDingJu;
	//定局不打类型  1.+4 2.+3 3.-3 4.-4
	BYTE DingPlay[4];

	//保存玩家操作，当有人拒绝定局不打时恢复用
	CMD_S_GT_OperateNotify_DD m_OperateResult;

	//定局不打需要同意的人数
	int DingJuCount;

	//断线重连弹窗信息
	BYTE DXoverOptions[4];

	//无炸不打结束
	bool WuzhaOver;

	//触发无炸不打的人
	BYTE WuZhaPlay[4]; //1无炸
private:
	CMD_S_GameConfig				m_gameConfig;			//游戏配置
	bool							m_isCanOutCard;			//是否可以出牌
	bool							m_bDelete;				//是否解散房间

	//出牌信息
private:
	WORD							m_wOutCardUser;									//出牌用户
	BYTE							m_cbOutCardData;								//出牌扑克
	BYTE							m_cbOutCardAction;							    //出牌动作
	BYTE							m_cbOutCardCount;								//出牌数目
	BYTE							m_cbDiscardCount[GAME_PLAYER];					//丢弃数目
	BYTE							m_cbDiscardCard[GAME_PLAYER][27];				//丢弃记录
	BYTE							m_cbLastDisCardData[GAME_PLAYER][MAX_COUNT];	//每个玩家得记忆库，用于判断是否可以碰不
	BYTE							m_cbLastDisCount[GAME_PLAYER];					//每个玩家记忆库得个数

	BYTE                            m_CardDataNum[4];								//玩家手牌数
	std::unordered_map<BYTE, BYTE>	m_Card510k;										//一轮5 10 k的牌数
	std::vector<std::vector<CardAndColor>> TempMap{ 4, std::vector<CardAndColor>(16) };
	//发牌信息
private:
	BYTE							m_cbSendCardData;						//发牌扑克
	BYTE							m_cbSendCardCount;						//发牌数目
	BYTE							m_cbLeftCardCount;						//剩余数目
	BYTE							m_cbRepertoryCard[MAX_REPERTORY_DD];	//库存扑克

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

	bool							m_bGangOutStatus;						//杠状态
	BYTE							m_cbMingGang[GAME_PLAYER];				//明杠次数
	BYTE							m_cbAnGang[GAME_PLAYER];				//暗杠次数

	//用户状态
private:
	bool							m_bResponse[GAME_PLAYER];				//响应标志
	INT								m_cbUserAction[GAME_PLAYER];			//用户动作
	BYTE							m_cbOperateCard[GAME_PLAYER];			//操作扑克
	INT								m_cbPerformAction[GAME_PLAYER];			//执行动作

	//组合扑克
private:
	BYTE							m_cbWeaveItemCount[GAME_PLAYER];		//组合数目
	tagWeaveItem					m_WeaveItemArray[GAME_PLAYER][MAX_WEAVE];//组合扑克

	//组件变量
private:
	ITableFrame						* m_pITableFrame;						//框架接口
	const tagGameServiceOption		* m_pGameServiceOption;					//配置参数

	bool							m_bReplayRecordStart;					//是否开始录像
	std::vector<GameRecordPacket>	m_UserReplayRecord;						//对四个位置用户的数据的记录，用于回放。
	
	LONGLONG						m_lUserTmpScore[GAME_PLAYER];			

	SYSTEMTIME						m_sysStartTime;							//操作开始时间
	//函数定义
public:
	//构造函数
	CTableFrameSinkOther();
	//析构函数
	virtual ~CTableFrameSinkOther();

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
	virtual SCORE QueryConsumeQuota(IServerUserItem * pIServerUserItem){ return 0; };
	//最少积分
	virtual SCORE QueryLessEnterScore(WORD wChairID, IServerUserItem * pIServerUserItem){ return 0; };
	//查询是否扣服务费
	virtual bool QueryBuckleServiceCharge(WORD wChairID){ return true; }

	//查询总得分
	virtual int QueryTatolScore(WORD wChairID){ if (wChairID >= GAME_PLAYER || wChairID<0) ASSERT(false); return m_GameTong[wChairID]; }
	//查询单局得分
	virtual int QuerySingleScore(WORD wChairID){ if (wChairID >= GAME_PLAYER || wChairID < 0) ASSERT(false); return m_Tong[wChairID]; }
	//查询是否使用临时积分
	virtual bool QueryUseTemporaryScore() {
		return (0 != lstrlen(m_gameConfig.sPrivateTableID)); //私有房间私用临时积分
	}
	//比赛接口
public:
	//设置基数
	virtual void SetGameBaseScore(LONG lBaseScore){};

	virtual void SetGameConfig(VOID * pDataBuffer, WORD wDataSize, std::wstring sPrivateRoomId);
	//获取玩家托管状态
	virtual bool GetGameUserTrusteeStatus(WORD wChairID){ return false; }
	//获取桌子是否有托管机制
	virtual int GetGameTrustee(){ return 0; }
	//获取桌子是否当前局解散
	virtual bool GetGameDiss(){ return false; }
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
	virtual bool OnActionUserOffLine(WORD wChairID, IServerUserItem * pIServerUserItem) { return true; }
	//用户重入	需要处理重新发送指令
	virtual bool OnActionUserConnect(WORD wChairID, IServerUserItem * pIServerUserItem);
	//用户坐下
	virtual bool OnActionUserSitDown(WORD wChairID, IServerUserItem * pIServerUserItem, bool bLookonUser);
	//用户起立
	virtual bool OnActionUserStandUp(WORD wChairID, IServerUserItem * pIServerUserItem, bool bLookonUser);
	//用户同意
	virtual bool OnActionUserOnReady(WORD wChairID, IServerUserItem * pIServerUserItem, void * pData, WORD wDataSize) { return true; }
	//用户准备
	//virtual bool OnActionUserReading(WORD wChairID);
	//游戏中途旁观进入
	virtual bool PerformLookonLogin(IServerUserItem * pIServerUserItem);

	//游戏事件
protected:
	//用户出牌
	bool OnUserOutCard(WORD wChairID, BYTE cbCardData[], BYTE cbCardType);
	//用户操作
	bool OnUserOperateCard(WORD wChairID, int cbOperateCode, BYTE cbOperateCard);
	//提示
	bool OnUserHint(WORD wChairID);


	//辅助函数
protected:

	//发送操作
	bool SendOperateNotify();
	//派发扑克，bTail默认false正常抓牌
	bool DispatchCardData(WORD wCurrentUser, bool bTail = false, bool bTing = false);
	//响应判断
	bool EstimateUserRespond(WORD wCenterUser, BYTE cbCenterCard, enEstimatKind EstimatKind);
	//剩余数目
	BYTE RemainNum(WORD wChairId, const BYTE m_cbCard, BYTE bIndex);


	//======================箍筒==========================//
	//混乱扑克
	BYTE RandCardData(BYTE cbCardData[], BYTE cbMaxCardCount, int tableID);

	//组炸弹
	void Transformation(std::vector<std::vector<CardAndColor>>& Temp);

	//鸟王算分
	void NiaoWangNum();

	//炸弹比较
	int ComparingBombs(int index);

	//奖罚算分
	void JiangfaNum(int index,int Soure);

	//判断牌是否有效
	bool IsValidCard(BYTE Card);

	//计算牌数
	int GetCardCount(BYTE* cbHandCard);

	//判断手牌是否存在
	bool IsCunzaiCardData(WORD wChairID, BYTE cbCardData[],int num);

	//判断是否自由出牌
	bool BeOutCardFree(WORD wChairID);

	//校验牌型
	bool CheckCardType(CMD_S_GT_OperateResult_CHU_DD& struOutCard, BYTE cbColorCardData[], BYTE CardCount, BYTE& MaxCard);

	//获取牌的大小
	BYTE CardPoint(BYTE cardValue);

	//三带二
	BYTE CardThree(BYTE cbColorCardData[], BYTE CardCount);

	//判断顺子,连对,三连对
	BYTE CardNums(BYTE cbColorCardData[], BYTE CardCount,int num);

	//判断炸弹
	BYTE CardBomb(BYTE cbColorCardData[], BYTE CardCount);

	//判断能否接住对方的牌
	bool CanPickUp(CMD_S_GT_OperateResult_CHU_DD& struOutCard, BYTE CardCount, BYTE SpecialCard);

	//获取牌眼
	BYTE GetSpecialCard(BYTE cbCardData[], int cbCardCount, BYTE cbCardType);

	//删除手牌
	bool RemoveCard(WORD wChairId,BYTE cbCardData[], BYTE cbCardCount);

	//下家操作
	bool NextOperate(WORD wChairId, WORD wCahirGiveID = INVALID_CHAIR);

	//算炸弹分
	void BombScore(WORD wChairId, BYTE CardCount, WORD Type, BYTE cbCardData[]);

	//算原炸分数
	void YuanzhaEnd();

	//算5 10 k 分数
	void Score510K(WORD wChairId);

	//场上第一次出牌
	bool Nofirst();

	//将出的牌加入510k牌库
	void AddCard(BYTE cbCardData[], BYTE CardCount);

	//提示
	//出什么类型牌就先提示对应牌数的牌，不能把对子拆了当单牌做最优先提示。只能说没有单牌了再拆对子作为单牌。
	bool JudgeOperateType(WORD wChairID);

	//传入一张(一组)牌面值，从手牌中找出一张(一组)真值
	std::vector<BYTE> FindCard(WORD wChairID, std::vector<BYTE>& Value);

	//提示算法
	//单张
	void HintSignle(WORD wChairID, BYTE tmp);

	//顺子
	void HintSignleStraight(WORD wChairID, BYTE tmp);

	//炸弹
	void HintBomb(WORD wChairID, BYTE tmp);
	void HintBomb510K(WORD wChairID, BYTE tmp);
	void HintBombKing(WORD wChairID, BYTE tmp);
	void HintBombYuan(WORD wChairID, BYTE tmp);

	//自由出牌提示算法
	bool FreePromptAlgorithm(WORD wChairID);

	//单张
	void HintSignleFree(WORD wChairID, BYTE tmp);

	//顺子
	void HintSignleStraightFree_1(WORD wChairID, BYTE tmp, BYTE num);

	void HintSignleStraightFree_2(WORD wChairID, BYTE tmp, BYTE num);

	//手牌是否只剩王和癞子
	bool OnlyKing(WORD wChairID);

	//手牌只剩王和来自一手打出
	bool OutOnlyCard(WORD wChairID);

	//打不牌，直接对比炸弹分
	void GameBombScore(std::vector<std::vector<CardAndColor>>& Temp);

	//结束时计算510k分数
	void calculate510k();

	//亮牌
	void ShowCard();

	//==================================================按照牌乐门或者别的竞品提示法显示
	void HintSignle_PLM(WORD wChairID, BYTE tmp);

	void HintSignle_There_PLM(WORD wChairID, BYTE tmp);

	void HintSignleStraight_PLM(WORD wChairID, BYTE tmp);

	void HintSignleStraight_There_PLM(WORD wChairID, BYTE tmp);

	bool FreePromptAlgorithm_PLM(WORD wChairID);

	void HintBomb_PLM(WORD wChairID, BYTE tmp);

	void HintBomb_DD(WORD wChairID, BYTE tmp=0);

	void HintBomb_510K(WORD wChairID, BYTE tmp=0);

	void HintBomb_King(WORD wChairID, BYTE tmp=0);

	void FindCols510k(WORD wChairID, int colos);//寻找同花色510k

	//补炸弹牌
	void Bu_PLM(WORD wChairID, BYTE tmp);

	std::vector<BYTE> FindCard_PLM(WORD wChairID, std::vector<BYTE>& Value);

	//=======================================================接牌判断
	bool JudgeOperate(WORD wChairID);

	bool CardIsBoom(WORD wChairID);//牌里是否有炸弹

	bool CradIsValue(WORD wChairID,BYTE num);//单张判断牌眼

	bool CradIsValueList(WORD wChairID, BYTE num);//顺子判断

	bool CardIsBombValue(PokerType Type, WORD wChairID);

	//=========================================================
	void Bajiang();//开局霸奖
	void BajiangEnd(int arr[]);//结束霸奖

	bool FriendCard(BYTE cbCardData[], BYTE CardCount);//查找队友牌

	void Zhongma();

	bool Wuzhabuda();

	void MoveTripleToFront(BYTE cbCardData[], int count);

	void MoveTripleToFrontS(BYTE cbCardData[], int count);

	BYTE GetCardValue(BYTE card);

	bool IsOne(BYTE Card);

	void JiangType(int Jiang[]);

	void JieSanSuanJiang(int JiangJS[], int IsJiang[]);

	bool Find510k(WORD i, std::vector<BYTE>& Value, int min);

	std::vector<BYTE> FindCard_All(WORD wChairID, std::vector<BYTE>& Value);
};
#endif
