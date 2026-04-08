#ifndef TABLE_FRAME_SINK_ZHIPAI_HEAD_FILE
#define TABLE_FRAME_SINK_ZHIPAI_HEAD_FILE

#pragma once

#include "Stdafx.h"
#include "data.h"
#include <fstream>
#include <vector>
#include <map>
#include <list>
#include "ReplayRecordManager.h"
#include<algorithm>
#include "CardTool.h"
using namespace std;
// 游戏状态
enum GAME_STATUS_T
{
	GAME_STATUS_NOTSTART_T = 1,       //未开始
	GAME_STATUS_DEALING_T,            //发牌中
	GAME_STATUS_CALLING_T,			//叫地主
	GAME_STATUS_VLEING_T,				//抢地主
	GAME_STATUS_SHOWING_T,			//起底牌
	GAME_STATUS_DOUBLEING_T,			//加倍阶段
	GAME_STATUS_PLAYING_T				//游戏中
};


 //牌型
enum CARD_TYPE_T : BYTE
{
	CARD_TYPE_JOKERS_T = 1,			//大小王对、火箭
	CARD_TYPE_BOMB_T,					//四张同牌、炸弹
	CARD_TYPE_SINGLE_T,				//单张
	CARD_TYPE_PAIR_T,					//对子
	CARD_TYPE_THREE_T,				//三张同牌
	CARD_TYPE_THREE_ONE_T,			//三带一
	CARD_TYPE_THREE_PAIR_T,			//三带一对
	CARD_TYPE_SINGLE_STRAIGHT_T,		//单顺、五张或更多的连续单牌
	CARD_TYPE_PAIR_STRAIGHT_T,		//双顺、三对或更多的连续对牌
	CARD_TYPE_AIRPLANE_T,				//飞机、三顺
	CARD_TYPE_AIRPLANE_ONE_T,			//飞机、三顺＋同数量的单牌
	CARD_TYPE_AIRPLANE_PAIR_T,		//飞机、三顺＋同数量的对牌
	CARD_TYPE_FOUR_ONE_T,				//四带一 不合法
	CARD_TYPE_FOUR_TWO_T,				//四带二、带两张单张或一对
	CARD_TYPE_FOUR_PAIR_T,			//四带二、两队
	CARD_TYPE_ERROR_T,				//硬炸
	CARD_TYPE_ERROR_RUAN_T			//软炸
	//火箭>炸弹>其他牌大
};

// 底牌牌型
enum BOTTOM_CARD_TYPE_T : BYTE
{
	BOTTOM_CARD_TYPE_JOKERS = 1,	//大小王
	BOTTOM_CARD_TYPE_LEOPARD,		//豹子
	BOTTOM_CARD_TYPE_FLUSH,			//同花
	BOTTOM_CARD_TYPE_STRAIGHT,		//顺子
	BOTTOM_CARD_TYPE_JOKER,			//单王
	BOTTOM_CARD_TYPE_NORMAL			//正常
};

// 操作掩码
enum OPERATE_MASK_T : WORD
{
	OPERATE_MASK_NULL = 0x0000,		//默认
	OPERATE_MASK_HINT = 0x0001,		//提示
	OPERATE_MASK_NOOUT = 0x0002,	    //要不起
	OPERATE_MASK_OUT = 0x0004,		//出牌
	OPERATE_MASK_SHOW = 0x0008,		//明牌
	OPERATE_MASK_PASS = 0x0010			//不出
};

 //出牌信息
struct OutCard_T
{
	WORD							wOutCardUser;							//出牌用户
	BYTE							cbOutCardData[MAX_HANDCARD_NUM];		//出牌扑克
	BYTE							cbOutCardCount;							//出牌数目
	BYTE							cbOutCardType;                          //出牌类型
	BYTE							cbOutCardValue;							//牌眼(用于比较大小)
};

// 游戏倍数
struct GameMulriple_T
{
	BYTE							cbMingMulriple[GAME_PLAYER];					//明牌倍数   发牌3-5倍、起底牌2  
	BYTE							cbQiangMulriple;								//抢地主倍数   每“抢地主”一次，游戏倍数 *2 
	BYTE							cbDiPaiMulriple;								//底牌倍数   底牌含有大王小王*2；底牌含有顺子或同花翻*3，底牌含有双王或豹子*4
	BYTE							cbBottomCardType;								//底牌牌型
	BYTE							cbMulriple[GAME_PLAYER];						//自身倍数
	BYTE							cbBombCount[GAME_PLAYER];						//炸弹数   每炸一次，游戏倍数 *2 
	BYTE   							cbSpring;										//是否春天  游戏倍数 *2 
};

struct CardAndColor_T
{
	BYTE	Black;
	BYTE	Red;
	BYTE	Num;
	BYTE	Value;

	CardAndColor_T()
		:Black(0), Red(0), Num(0), Value(0)
	{

	}
};

//游戏桌子类
class TableFrameSinkZhiPai : public ITableFrameSink, public ITableUserAction
{
	//游戏变量
private:
	ITableFrame*				    m_pITableFrame;						    //框架接口
	const tagGameServiceOption*     m_pGameServiceOption;					//配置参数
	CMD_S_GameConfig				m_gameConfig;							//房间配置

	BYTE							g_cbValueIndex[MAX_HANDVALUE_NUM];		//牌值数组

	// 游戏标识
	BYTE							m_cbGameType;							//大众斗地主
	BYTE							m_cbPlayerNum;							//游戏人数
	bool							m_bIsTwoPlayer;							//是否二人玩法
	BYTE							m_cbCardNum;							//游戏牌数
	BYTE							m_wFengding;							//封顶分
	BYTE							m_MingState[GAME_PLAYER];				//是否明牌  1为明
	BYTE							m_Ming[GAME_PLAYER];					//是否选择了明牌  1为选择   
	bool							m_Mings;								//是否选择完毕 
	BYTE							m_IsStatus[GAME_PLAYER];				//每局结束选择阶段，时候选择了开始  1已选择
	BYTE							m_cbHuiTiCount;							//回踢结束标识，false未结束，true表示结束 次数

	// 用户状态
	BYTE							m_cbOffline[GAME_PLAYER];				//是否断线 0正常 1断线
	BYTE							m_cbTrustee[GAME_PLAYER];				//是否托管 0正常 1托管
	BYTE							m_cbTimeOutCount[GAME_PLAYER];			//超时次数 连续两次触发托管

	// 玩家分数
	int								m_lGameTatolScore[GAME_PLAYER];			//单轮积分计算
	LONGLONG						m_lUserTmpScore[GAME_PLAYER];           //临时分（未使用）
	int								m_HuPaiLiuShui[16 * GAME_PLAYER];		//流水详情
	BYTE							m_cbVictories[GAME_PLAYER];				//胜利次数

	// 游戏回放
	bool							m_bReplayRecordStart;					//是否开始录像
	vector<GameRecordPacket>		m_UserReplayRecord;						//对四个位置用户的数据的记录，用于回放。


	/*
	单局 ----------------------------------------------------------------------------
	*/
	// 游戏标识
	WORD							m_wBankerUser;									//庄家用户
	int								m_nGameStatus;									//游戏状态
	int								m_lGameScore[GAME_PLAYER];						//单局积分计算

	// 开局状态
	vector<WORD>					m_wMingStatus;									//明牌序列 
	BYTE							m_cbJiaoStatus[GAME_PLAYER];					//叫地主状态   未操作 0、不叫地主 1、叫地主 2
	BYTE							m_cbQiangStatus[GAME_PLAYER];					//抢地主状态   未操作 0、不抢地主 1、抢地主 2
	BYTE							m_cbDoubleStatus[GAME_PLAYER];					//加倍状态   未操作 0、不加倍 1、加倍 2
	BYTE                            m_cbOutCount[GAME_PLAYER];						//每个玩家出牌次数，检测春天

	// 倍数
	GameMulriple_T                    m_struGameMulriple;								//游戏倍数

	// 发牌信息
	BYTE							m_cbLeftCardCount;						//剩余数目
	BYTE							m_cbRepertoryCard[MAX_REPERTORY_FD];		//库存扑克


	/*
	单步 ----------------------------------------------------------------------------
	*/
	// 运行变量
	WORD							m_wCurrentUser;							//当前用户
	WORD							m_wCurrentOperate;						//当前用户操作类型
	list<BYTE>						m_cbCardIndex[GAME_PLAYER];				//用户扑克

										//翻蹲
	BYTE							m_cbCardIndexFD[GAME_PLAYER][HANDCARD_NUM_FD];			//翻蹲用户扑克
	BYTE							m_cbZhongJiangCardData[GAME_PLAYER][HANDCARD_NUM_FD];	//中奖牌
	BYTE							m_cbZhongJiangGroup[GAME_PLAYER][20];					//中奖牌分组
	int								m_cbCurrScore[4];										//单局输赢

	int                             m_cbDao[4];												//玩家刀数
	int								m_cbWanJiaTotalScore[4];								//总积分
	BYTE							m_cbWinCount[4];										//赢的局数
	BYTE							m_bFinish;												//是否结束本轮  1 是  0 否
	BYTE							m_playGameNum;											//当前局数
	int								m_IGameScoureDetail[4*16];								//流水详情

	BYTE							m_WinPlayNum;											//最高分的玩家个数
	BYTE							m_wNextBankerUser;										//下一局庄家

	//=====================================================================================================//

	SYSTEMTIME						m_sysStartTime;							//操作开始时间
	SYSTEMTIME						m_sysEndTime;							//操作结束时间

	// 要牌状态
	BYTE							m_cbResponse[GAME_PLAYER];              //1:要不起|2:要了|0:未操作  出牌判定时需要：如果两家要不起，随意出牌；如果某家要了，需接上次出牌

	// 出牌信息
	OutCard_T                         m_struOutCard;							//上家出牌
	list<OutCard_T>					m_listOutCard;							//出牌记录

	// 出牌提示
	BYTE							m_cbHintNum;										//提示数目
	BYTE							m_cbCurrentHintNum;									//当前提示数目
	BYTE							m_cbHintCard[MAX_HANDCARD_NUM][MAX_HANDVALUE_NUM];	//提示记录

private:
	CString mTableDatastrPath;//tabledata 所在路径
	BOOL							mBWriteTableData;

	/*
	基础函数定义 ----------------------------------------------------------------------------
	*/
public:
	//构造函数
	TableFrameSinkZhiPai();
	//析构函数
	virtual ~TableFrameSinkZhiPai();
	//释放对象
	virtual VOID Release() { delete this; }
	//接口查询
	virtual void * QueryInterface(const IID & Guid, DWORD dwQueryVer);

	//初始化
	virtual bool Initialization(IUnknownEx * pIUnknownEx);
	//复位桌子
	virtual VOID RepositionSink();
	//删除桌子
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
	virtual int QueryTatolScore(WORD wChairID){ if (wChairID > GAME_PLAYER || wChairID<0) ASSERT(false); return m_cbWanJiaTotalScore[wChairID]; }
	//查询单局得分
	virtual int QuerySingleScore(WORD wChairID){ if (wChairID > GAME_PLAYER || wChairID < 0) ASSERT(false); return m_cbCurrScore[wChairID]; }
	//查询是否使用临时积分
	virtual bool QueryUseTemporaryScore() {
		return (0 != lstrlen(m_gameConfig.sPrivateTableID)); //私有房间私用临时积分
	}
	//设置基数
	virtual void SetGameBaseScore(LONG lBaseScore){};


	/*
	用户事件 ----------------------------------------------------------------------------
	*/
public:
	//用户断线
	virtual bool OnActionUserOffLine(WORD wChairID, IServerUserItem * pIServerUserItem);
	//用户重入	需要处理重新发送指令
	virtual bool OnActionUserConnect(WORD wChairID, IServerUserItem * pIServerUserItem);
	//用户坐下
	virtual bool OnActionUserSitDown(WORD wChairID, IServerUserItem * pIServerUserItem, bool bLookonUser);
	//用户起立
	virtual bool OnActionUserStandUp(WORD wChairID, IServerUserItem * pIServerUserItem, bool bLookonUser);
	//用户同意
	virtual bool OnActionUserOnReady(WORD wChairID, IServerUserItem * pIServerUserItem, void * pData, WORD wDataSize);
	//游戏中途旁观进入
	virtual bool PerformLookonLogin(IServerUserItem * pIServerUserItem);
	//获取玩家托管状态
	virtual bool GetGameUserTrusteeStatus(WORD wChairID){ return false; }
	//获取桌子是否有托管机制
	virtual int GetGameTrustee(){ return 0; }
	//获取桌子是否当前局解散
	virtual bool GetGameDiss(){ return false; }

	/*
	游戏事件 ----------------------------------------------------------------------------
	*/
public:
	//设置游戏配置
	virtual void SetGameConfig(VOID * pDataBuffer, WORD wDataSize, std::wstring sPrivateRoomId);
	//游戏开始事件
	virtual bool OnEventGameStart();
	//游戏消息处理
	virtual bool OnGameMessage(WORD wSubCmdID, VOID * pDataBuffer, WORD wDataSize, IServerUserItem * pIServerUserItem);
	//框架消息处理
	virtual bool OnFrameMessage(WORD wSubCmdID, VOID * pDataBuffer, WORD wDataSize, IServerUserItem * pIServerUserItem);
	//发送场景 断线重连
	virtual bool OnEventSendGameScene(WORD wChiarID, IServerUserItem * pIServerUserItem, BYTE cbGameStatus, bool bSendSecret);
	//游戏结束事件
	virtual bool OnEventGameConclude(WORD wChairID, IServerUserItem * pIServerUserItem, BYTE cbReason, bool bSendState = false);


	//定时器事件
	virtual bool OnTimerMessage(DWORD wTimerID, WPARAM wBindParam);
	//数据事件
	virtual bool OnDataBaseMessage(WORD wRequestID, VOID * pData, WORD wDataSize) { return false; }
	//积分事件
	virtual bool OnUserScroeNotify(WORD wChairID, IServerUserItem * pIServerUserItem, BYTE cbReason) { return false; }

protected:
	//用户明牌
	bool OnUserShowCard(WORD wChairID, CMD_C_MING_CALLBACK* pMingCallback);
	//用户叫地主
	bool OnUserCallLord(WORD wChairID, CMD_C_CALL_CALLBACK* pCallCallback);
	//用户抢地主
	bool OnUserVieLord(WORD wChairID, CMD_C_VIE_CALLBACK* pVieCallback);
	//用户加倍
	bool OnUserDouble(WORD wChairID, CMD_C_DOUBLE_CALLBACK* pDoubleCallback);
	//用户操作
	bool OnUserOperate(WORD wChairID, CMD_C_OPERATE_CALLBACK_DDZ* pOperateCallback, BYTE cbType = 0);
	//出牌
	bool OnUserOut(WORD wChairID, BYTE cbCardData[], BYTE cbCardCount, BYTE cbCardType, BYTE cbType = 0);
	//提示
	bool OnUserHint(WORD wChairID);
	//用户获取倍数
	bool OnUserMulriple(WORD wChairID);

	//下家叫地主
	bool NextCallLord(WORD wChairID);
	//下家抢地主
	bool NextVieLord(WORD wChairID);
	//起底牌
	bool ShowBottomCard();
	void AnalyzeBottomCard(BYTE* CardData);
	//地主操作
	bool LordOperate();
	//下家操作
	bool NextOperate(WORD wChairID);

	//托管操作
	bool TrusteeOperate(WORD wChairID);
	//托管出牌
	bool TrusteeOut(WORD wChairID);



	/*
	辅助函数 ----------------------------------------------------------------------------
	*/
private:
	//洗牌
	BYTE RandCardData(BYTE* CardData, WORD wRoomId);
	bool setCardData(BYTE* CardData);
	//删除扑克
	bool RemoveCard(WORD wChairId, const BYTE cbCardData[], BYTE cbCardCount);
	//牌值转换
	void SwitchCardData(list<BYTE> list, BYTE* ByteArray);
	//计算牌数
	BYTE GetCardCount(BYTE* cbHandCard, BYTE maxNum);
	//去花色排序
	void SortCard(BYTE cbCardData[], BYTE cbCardCount);
	void SortCard(vector<BYTE>& vec);

	//玩家分数计算
	void CalculateScore(WORD wChairId);
	int GetPersonalScore(WORD wChairId, int BeiShu);
	//计算公共倍数
	int MutualMulriple();
	//计算个人倍数
	int PersonMulriple(WORD wChairID, int nMutualMulriple);
	//加倍类型
	WORD GetDoubleType(WORD wChairID);
	//检测春天
	bool CheckSpring(WORD wChairId);

	//校验牌型
	bool CheckCardType(OutCard_T& struOutCard);
	//判断是否为自由出牌
	bool BeOutCardFree(WORD wChairID);
	//判断能否接牌
	bool CanPickUp(OutCard_T& struOutCard);
	//判断牌种类数
	int GetCardTypeCount(const BYTE cbCardData[], BYTE cbCardCount, map<BYTE, BYTE>& map);
	//玩家可操作类型判断
	WORD JudgeOperateType(WORD wChairID);

	//判断牌眼
	BYTE GetCardValue(int nCardType, map<BYTE, BYTE>& map);
	BYTE CalculateCardValue(int tmp, map<BYTE, BYTE>& map);
	BYTE CalculateCardValue(int tmp, int tmp2, map<BYTE, BYTE>& map);
	BYTE CalculateCardValueEx(int tmp, int tmp2, map<BYTE, BYTE>& map);
	BYTE CardValue(BYTE Card);
	BYTE CardValueEx(BYTE Card);

	//校验牌型
	bool VerifySingle(const BYTE cbCardData[], BYTE cbCardCount);
	bool VerifyPair(const BYTE cbCardData[], BYTE cbCardCount);
	bool VerifyThree(const BYTE cbCardData[], BYTE cbCardCount);
	bool VerifyAirplane(map<BYTE, BYTE>& map);
	bool VerifyAirplaneEx(map<BYTE, BYTE>& map);
	BYTE VerifyMap(map<BYTE, BYTE>& map, int tmp);
	BYTE VerifyMap(map<BYTE, BYTE>& map, int tmp, int tmp2);

	//出牌提示
	void HintSignle(BYTE* cbHandCard, int tmp);  // tmp代表优先级，若透tmp=2则优先在对子里作提示，下面雷同
	void HintPair(BYTE* cbHandCard, int tmp);
	void HintThree(BYTE* cbHandCard, int tmp);
	void HintBomb(BYTE* cbHandCard, int tmp);
	void HintBomb(BYTE* cbHandCard);
	void HintSignleStraight(BYTE* cbHandCard, int tmp);
	void HintPairStraight(BYTE* cbHandCard, int tmp);
	void HintThreeStraight(BYTE* cbHandCard, int tmp);
	void HintThreeOne(BYTE* cbHandCard, int tmp);
	void HintThreePair(BYTE* cbHandCard, int tmp);
	void HintFourOne(BYTE* cbHandCard);
	void HintFourTwo(BYTE* cbHandCard);
	void HintFourPair(BYTE* cbHandCard);
	void HintAirplaneOne(BYTE* cbHandCard, int tmp);
	void HintAirplanePair(BYTE* cbHandCard, int tmp);

	//找特定牌
	bool FindCard(BYTE* cbHandCard, BYTE* result, int tmp, BYTE excpet); // tmp：找的级别   excpet：不包括
	bool FindCard(BYTE* cbHandCard, BYTE num, BYTE* result, int tmp, BYTE excpet);
	BYTE FindCardALL(BYTE* cbHandCard, BYTE num, BYTE* result, int tmp, BYTE excpet);
	BYTE FindCardALLPair(BYTE* cbHandCard, BYTE num, BYTE* result, int tmp, BYTE excpet);

	//翻蹲

	//翻蹲转换牌值
	void Transformation(std::vector<std::vector<CardAndColor_T>>& Temp);

	//N炸算分
	int NBombSoure(std::vector<CardAndColor_T> Temp, BYTE Player, bool DaiDao, std::vector<BYTE>& TempCard, std::vector<BYTE>& TempCombination);

	//5,10,K算分
	int K105Soure(std::vector<CardAndColor_T> Temp, BYTE Player, bool DaiDao, std::vector<BYTE>& TempCard, std::vector<BYTE>& TempCombination);

	//5,10,K分组
	void K105Grouping(BYTE Num,BYTE Player, std::vector<BYTE>& TempCard, std::vector<BYTE>& TempCombination);

	//翻蹲计算分数
	void CalculateScore(bool IsDaiDao, BYTE Player, std::vector<CardAndColor_T> Temp);

	void FinalResult();
	/*
	回放纪录 ----------------------------------------------------------------------------
	*/
public:
	//开始纪录回放数据
	bool RepayRecordStart();
	//纪录回放数据
	bool RepayRecord(WORD wChairID, WORD wSubCmdId, void* pData, WORD wSize);
	//上传回放数据到数据库
	bool RepayRecordEnd();



};

//////////////////////////////////////////////////////////////////////////

#endif

/*
#
#                       _oo0oo_
#                      o8888888o
#                      88" . "88
#                      (| -_- |)
#                      0\  =  /0
#                    ___/`---'\___
#                  .' \\|     |# '.
#                 / \\|||  :  |||# \
#                / _||||| -:- |||||- \
#               |   | \\\  -  #/ |   |
#               | \_|  ''\---/''  |_/ |
#               \  .-\__  '-'  ___/-. /
#             ___'. .'  /--.--\  `. .'___
#          ."" '<  `.___\_<|>_/___.' >' "".
#         | | :  `- \`.;`\ _ /`;.`/ - ` : | |
#         \  \ `_.   \_ __\ /__ _/   .-` /  /
#     =====`-.____`.___ \_____/___.-`___.-'=====
#                       `=---='
#
#
#
#     ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
#                    Buddha bless
#
#
*/