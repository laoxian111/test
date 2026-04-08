#ifndef GAME_LOGIC_HEAD_FILE
#define GAME_LOGIC_HEAD_FILE

#pragma once
#include "Stdafx.h"
#include "data.h"

class CTableFrameSink;

//游戏逻辑类
class CGameLogic
{
	//变量定义
protected:
	static const BYTE				m_cbCardDataArray[MAX_REPERTORY_MJ];	//扑克数据
	CTableFrameSink*				m_pTableFramSinkCxz;

	//函数定义
public:
	//构造函数
	CGameLogic(CTableFrameSink* pTableFramSink);
	//析构函数
	virtual ~CGameLogic();

	//控制函数
public:
	//混乱扑克
	BYTE RandCardData(BYTE cbCardData[], BYTE cbMaxCardCount, int tableID);
	//删除扑克
	bool RemoveCard(BYTE cbCardIndex[MAX_INDEX], BYTE cbRemoveCard);
	//删除扑克
	bool RemoveCard(BYTE cbCardIndex[MAX_INDEX], const BYTE cbRemoveCard[], BYTE cbRemoveCount);
	//删除扑克
	bool RemoveCard(BYTE cbCardData[], BYTE cbCardCount, const BYTE cbRemoveCard[], BYTE cbRemoveCount);
	//辅助函数
public:
	//获取麻将花色
	BYTE GetCardColor(BYTE cbCardData) { return (cbCardData&MASK_COLOR) >> 4; }
	//有效判断
	bool IsValidCard(BYTE cbCardData);
	//扑克数目
	BYTE GetCardCount(const BYTE cbCardIndex[MAX_INDEX]);
	//组合扑克
	BYTE GetWeaveCard(int cbWeaveKind, BYTE cbCenterCard, BYTE cbCardBuffer[4]);

	//等级函数
public:
	//动作等级
	BYTE GetUserActionRank(int cbUserAction);

	//动作判断
public:
	//chi
	int EstimateEatCard(const BYTE cbCardIndex[MAX_INDEX], BYTE cbCurrentCard, BYTE aJingCardData, BYTE bJiangCardData);
	int EstimateDianPaoEatCard(const BYTE cbCardIndex[MAX_INDEX], BYTE cbCurrentCard);
	bool CanEatWindCard(const BYTE cbCardIndex[MAX_INDEX], BYTE cbCurrentIndex, BYTE cbExcursion);
	//碰牌判断
	int EstimateDianPaoPengCard(const BYTE cbCardIndex[MAX_INDEX], BYTE cbCurrentCard);
	int EstimatePengCard(const BYTE cbCardIndex[MAX_INDEX], BYTE cbCurrentCard, BYTE aJingCardData, BYTE bJiangCardData);
	//杠牌判断
	int EstimateDianPaoGangCard(const BYTE cbCardIndex[MAX_INDEX], BYTE cbCurrentCard);
	int EstimateGangCard(const BYTE cbCardIndex[MAX_INDEX], BYTE cbCurrentCard, BYTE aJingCardData, BYTE bJiangCardData);
	//动作判断
public:
	//杠牌分析
	int AnalyseGangCard(const BYTE cbCardIndex[MAX_INDEX], const tagWeaveItem WeaveItem[], BYTE cbWeaveCount, tagGangCardResult & GangCardResult, BYTE bProvideCard = 0, BYTE GuoGang[MAX_COUNT] = { 0 });

	//特殊杠牌分析
	int AnalyseGangCardEx(const BYTE cbCardIndex[MAX_INDEX], const tagWeaveItem WeaveItem[], BYTE cbWeaveCount, tagGangCardResult & GangCardResult, BYTE bProvideCard = 0, BYTE GuoGang[MAX_COUNT] = { 0 });

	//吃胡分析
	int AnalyseDianPaoChiHuCard(BYTE m_isZiChengShun, const BYTE cbCardIndex[MAX_INDEX], const tagWeaveItem WeaveItem[], BYTE cbWeaveCount, BYTE cbCurrentCard, int &ChiHuRight, bool IsTing = false);

	int AnalyseChiHuCard(const BYTE cbCardIndex[MAX_INDEX], const tagWeaveItem WeaveItem[], BYTE cbWeaveCount, BYTE cbCurrentCard, int &ChiHuRight, BYTE aJingCardData, BYTE bJiangCardData, bool &JingDiao,bool IsZiMo,bool TingNum);
	//听牌分析
	bool AnalyseTingCard(BYTE m_isZiChengShun, const BYTE cbCardIndex[MAX_INDEX], const tagWeaveItem WeaveItem[], BYTE cbWeaveCount, BYTE *m_cbTingPaiData, BYTE *m_cbTingPaiData_Send, int &ChiHuRight, BYTE Gametype, BYTE aJingCardData, BYTE bJiangCardData, bool &JingDiao, bool IsZiMo, bool TingNum);
	//转换函数
public:
	//扑克转换
	BYTE SwitchToCardData(BYTE cbCardIndex);
	//扑克转换
	BYTE SwitchToCardIndex(BYTE cbCardData);
	//扑克转换
	BYTE SwitchToCardData(const BYTE cbCardIndex[MAX_INDEX], BYTE cbCardData[MAX_COUNT]);
	//扑克转换
	BYTE SwitchToCardIndex(const BYTE cbCardData[], BYTE cbCardCount, BYTE cbCardIndex[MAX_INDEX]);
	//获取牌个数
	WORD GetValue(BYTE uNum, BYTE fanshu, WORD PaiZhi);
	//解码加密的牌
	BYTE DeCodeCard(const WORD cbCardData);
	//解码翻数
	BYTE DeCodeFanshu(const WORD cbCardData);
	//获取手牌最后牌值
	BYTE GetEndCard(const BYTE cbCardIndex[MAX_INDEX]);
	//胡法分析
protected:
	//碰碰胡
	bool IsPengPeng(const BYTE cbCardIndex[MAX_INDEX], const tagWeaveItem WeaveItem[], const BYTE cbItemCount, BYTE aJingCardData, BYTE bJiangCardData, int &ChiHuRight, bool &JingDiao, BYTE TempCard, bool IsZiMo);
	//清一色牌
	bool IsQingYiSe(const BYTE cbCardIndex[MAX_INDEX], const tagWeaveItem WeaveItem[], const BYTE cbItemCount, BYTE aJingCardData, BYTE bJiangCardData);
	//字一色
	bool IsZiYiSe(const BYTE cbCardIndex[MAX_INDEX], const tagWeaveItem WeaveItem[], const  BYTE cbItemCount, BYTE aJingCardData, BYTE bJiangCardData);
	//混一色
	bool IsHunYiSe(const BYTE cbCardIndex[MAX_INDEX], const tagWeaveItem WeaveItem[], const  BYTE cbItemCount, BYTE aJingCardData, BYTE bJiangCardData);
	//七小对牌
	bool IsQiXiaoDui(const BYTE cbCardIndex[MAX_INDEX], const tagWeaveItem WeaveItem[], const  BYTE cbWeaveCount, BYTE aJingCardData, BYTE bJiangCardData, int &ChiHuRight, bool &JingDiao, BYTE TempCard, bool IsZiMo);
	//十三烂
	bool IsShiSanLan(const BYTE cbCardIndex[MAX_INDEX], const tagWeaveItem WeaveItem[], const BYTE cbItemCount, BYTE aJingCardData, BYTE bJiangCardData,BYTE TempCard);
	//七星十三烂
	bool IsQiXingShiSanLan(const BYTE cbCardIndex[MAX_INDEX], const tagWeaveItem WeaveItem[], const BYTE cbItemCount, BYTE aJingCardData, BYTE bJiangCardData,BYTE TempCard);

	//碰碰胡
	bool IsDianPaoPengPeng(const BYTE cbCardIndex[MAX_INDEX], const tagWeaveItem WeaveItem[], const BYTE cbItemCount);
	//清一色牌
	bool IsDianPaoQingYiSe(const BYTE cbCardIndex[MAX_INDEX], const tagWeaveItem WeaveItem[], const BYTE cbItemCount);
	//字一色
	bool IsDianPaoZiYiSe(const BYTE cbCardIndex[MAX_INDEX], const tagWeaveItem WeaveItem[], const  BYTE cbItemCount);
	//混一色
	bool IsDianPaoHunYiSe(const BYTE cbCardIndex[MAX_INDEX], const tagWeaveItem WeaveItem[], const  BYTE cbItemCount);
	//七小对牌
	bool IsDianPaoQiXiaoDui(const BYTE cbCardIndex[MAX_INDEX], const tagWeaveItem WeaveItem[], const  BYTE cbWeaveCount);
	//十三烂
	bool IsDianPaoShiSanLan(const BYTE cbCardIndex[MAX_INDEX], const tagWeaveItem WeaveItem[], const BYTE cbItemCount);
	//七星十三烂
	bool IsDianPaoQiXingShiSanLan(const BYTE cbCardIndex[MAX_INDEX], const tagWeaveItem WeaveItem[], const BYTE cbItemCount);
	//七星
	bool IsDianPaoQiXing(const BYTE cbCardIndex[MAX_INDEX], const tagWeaveItem WeaveItem[], const BYTE cbItemCount);
	//归一
	int IsGUIYI(const BYTE cbCardIndex[MAX_INDEX], const tagWeaveItem WeaveItem[], const BYTE cbItemCount);

	//内部函数
private:
	//分析扑克
	bool AnalyseCard(BYTE m_isZiChengShun, const BYTE cbCardIndex[MAX_INDEX], const tagWeaveItem WeaveItem[], BYTE cbWeaveCount, CAnalyseItemArray & AnalyseItemArray);
	//排序,根据牌值排序
	bool SortCardList(BYTE cbCardData[MAX_COUNT], BYTE cbCardCount);
	//递归算法
	bool AnalyseJingCard(const BYTE cbCardIndex[MAX_INDEX], BYTE aJingCardData, BYTE bJiangCardData, const tagWeaveItem WeaveItem[], BYTE cbWeaveCount, CAnalyseItemArray & AnalyseItemArray, int& chr, BYTE TempCard, bool IsZiMo, bool &JingDiao, bool TingNum);
	bool FindZuHe(BYTE cbCardData[MAX_INDEX], BYTE aJingCardData, BYTE bJiangCardData, BYTE cbMaxCardIndex, BYTE HaoZiCard, BYTE  HaoZiCount, tagAnalyseItem & AnalyseItem, BYTE  &cbWeaveCount, int& chr, bool IsZiMo, bool &JingDiao);
	BYTE SetKindItemCount(tagKindItem KindItem[], BYTE cbKindItemCount, INT WeaKind, BYTE i, BYTE cbMaxIndex, BYTE HaoZiCard, BYTE bType);
	
public:
	
};

//////////////////////////////////////////////////////////////////////////

#endif

