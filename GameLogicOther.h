#ifndef GAME_LOGIC_OTHER_HEAD_FILE
#define GAME_LOGIC_OTHER_HEAD_FILE

#pragma once
#include "Stdafx.h"
#include "data.h"

class CTableFrameSinkOther;

//游戏逻辑类
class CGameLogicOther
{
	//变量定义
protected:
	static const BYTE				m_cbCardDataArray[MAX_REPERTORY_JZ];	//扑克数据
	CTableFrameSinkOther*			m_pTableFramSink;

	//函数定义
public:
	//构造函数
	CGameLogicOther(CTableFrameSinkOther* pTableFramSink);
	//析构函数
	virtual ~CGameLogicOther();

	//控制函数
public:
	//混乱扑克
	BYTE RandCardData(BYTE cbCardData[], BYTE cbMaxCardCount,int TableID);
	//删除扑克
	bool RemoveCard(BYTE cbCardIndex[MAX_INDEX], BYTE cbRemoveCard);
	//删除扑克
	bool RemoveCard(BYTE cbCardIndex[MAX_INDEX], const BYTE cbRemoveCard[], BYTE cbRemoveCount);
	//删除扑克
	bool RemoveCard(BYTE cbCardData[], BYTE cbCardCount, const BYTE cbRemoveCard[], BYTE cbRemoveCount);
	//辅助函数
public:
	//获取麻将花色
	BYTE GetCardColor(BYTE cbCardData) { return (cbCardData&MASK_COLOR) >> 4 ;}
	//有效判断
	bool IsValidCard(BYTE cbCardData);
	//扑克数目
	BYTE GetCardCount(const BYTE cbCardIndex[MAX_INDEX], BYTE cbMaxCardIndex);
	//组合扑克
	BYTE GetWeaveCard(int cbWeaveKind, BYTE cbCenterCard, BYTE cbCardBuffer[4]);

	//等级函数
public:
	//动作等级
	BYTE GetUserActionRank(int cbUserAction);
	//胡牌倍数
	BYTE GetChiHuActionBeiShu(const CChiHuRight & ChiHuRight);
	//胡牌等级
	WORD GetChiHuActionPaiXing(const CChiHuRight & ChiHuRight);
	//动作判断
public:
	//碰牌判断
	int EstimatePengCard(const BYTE cbCardIndex[MAX_INDEX], BYTE cbMaxCardIndex, BYTE cbCurrentCard, BYTE HaoZiCard);
	//杠牌判断
	int EstimateGangCard(const BYTE cbCardIndex[MAX_INDEX], BYTE cbMaxCardIndex, BYTE cbCurrentCard, BYTE HaoZiCard, BYTE GuoGang[MAX_COUNT] = { 0 });

	//动作判断
public:
	//杠牌分析
	int AnalyseGangCard(const BYTE cbCardIndex[MAX_INDEX], BYTE cbMaxCardIndex, const tagWeaveItem WeaveItem[], BYTE cbWeaveCount, tagGangCardResult & GangCardResult, BYTE bProvideCard = 0, BYTE HaoZiCard = 0, BYTE GuoGang[MAX_COUNT] = { 0 });
	//吃胡分析
	int AnalyseChiHuCard(const BYTE cbCardIndex[MAX_INDEX], BYTE cbMaxCardIndex, const tagWeaveItem WeaveItem[], BYTE cbWeaveCount, BYTE cbCurrentCard, CChiHuRight &ChiHuRight, BYTE bSubMit, BYTE HaoZiCard = 0,int Mask = 10);
	//听牌分析
	bool AnalyseTingCard(const BYTE cbCardIndex[MAX_INDEX], BYTE cbMaxCardIndex, const tagWeaveItem WeaveItem[], BYTE cbWeaveCount, BYTE *m_cbTingPaiData, BYTE FanHui[MAX_INDEX], BYTE subMit, bool IsFanBei = false, BYTE HaoZiCard = 0);
	//关联牌扫描
	void IsCanChangCardAndCount(const BYTE cbCardIndex[MAX_INDEX],BYTE cbMaxCoutIndex, BYTE Fanhui[MAX_INDEX]);
	//转换函数
public:
	//扑克转换
	BYTE SwitchToCardData(BYTE cbCardIndex,BYTE caMaxCardIndex);
	//扑克转换
	BYTE SwitchToCardIndex(BYTE cbCardData);
	//扑克转换
	BYTE SwitchToCardData(const BYTE cbCardIndex[MAX_INDEX], BYTE cbMaxCardIndex, BYTE cbCardData[MAX_COUNT]);
	//扑克转换
	BYTE SwitchToCardIndex(const BYTE cbCardData[], BYTE cbCardCount, BYTE cbCardIndex[MAX_INDEX]);
	//获取牌个数
	WORD GetValue(BYTE uNum, BYTE fanshu, WORD PaiZhi);
	//解码加密的牌
	BYTE DeCodeCard(const WORD cbCardData);
	//解码翻数
	BYTE DeCodeFanshu(const WORD cbCardData);
	//获取手牌最后牌值
	BYTE GetEndCard(const BYTE cbCardIndex[MAX_INDEX], BYTE cbMaxCardIndex);
	//配牌方法
	bool PeiPai(BYTE cbCardData[MAX_REPERTORY_JZ], BYTE cbMaxCardCount);
	//胡法分析
protected:
	//碰碰胡
	bool IsPengPeng(const BYTE cbCardIndex[MAX_INDEX], BYTE cbMaxCardIndex, const tagWeaveItem WeaveItem[], const BYTE cbItemCount);
	//清一色牌
	bool IsQingYiSe(const BYTE cbCardIndex[MAX_INDEX], BYTE cbMaxCardIndex, const tagWeaveItem WeaveItem[], const BYTE cbItemCount, BYTE HaoZiCard);
	//十三幺
	bool IsShiSanYao(const BYTE cbCardIndex[MAX_INDEX], BYTE cbMaxCardIndex, const tagWeaveItem WeaveItem[], const BYTE cbItemCount, BYTE HaoZiCard);
	//一条龙
	bool IsYiTiaoLong(const BYTE cbCardIndex[MAX_INDEX], BYTE cbMaxCardIndex, const tagWeaveItem WeaveItem[], const  BYTE cbItemCount, BYTE HaoZiCard);
	//亲一色一条龙
	bool IsQingYiSeAndYiTiaoLong(const BYTE cbCardIndex[MAX_INDEX], BYTE cbMaxCardIndex, const tagWeaveItem WeaveItem[], const  BYTE cbItemCount, BYTE HaoZiCard);
	//七小对牌
	bool IsQiXiaoDui(const BYTE cbCardIndex[MAX_INDEX], BYTE cbMaxCardIndex, const tagWeaveItem WeaveItem[], const  BYTE cbWeaveCount, BYTE HaoZiCard);
	//豪华清一色
	bool IsHaoHuaQiXiaoDui(const BYTE cbCardIndex[MAX_INDEX], BYTE cbMaxCardIndex, const tagWeaveItem WeaveItem[], const BYTE cbWeaveCount,BYTE  HaoZiCard);

	//内部函数
private:
	//分析扑克
	bool AnalyseCard(const BYTE cbCardIndex[MAX_INDEX], BYTE cbMaxCardIndex, const tagWeaveItem WeaveItem[], BYTE cbWeaveCount, CAnalyseItemArray & AnalyseItemArray, BYTE HaoZiCard = 0);
	//排序,根据牌值排序
	bool SortCardList( BYTE cbCardData[MAX_COUNT], BYTE cbCardCount );
	//递归函数
	bool FindZuHe(BYTE cbCardData[MAX_INDEX], BYTE cbMaxCardIndex, BYTE HaoZiCard, BYTE HaoZiCount, tagAnalyseItem & AnalyseItem, BYTE &cbWeaveCount);
};

//////////////////////////////////////////////////////////////////////////

#endif
