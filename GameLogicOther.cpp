#include "StdAfx.h"
#include "GameLogicOther.h"
#include "math.h"
#include "TableFrameSinkOther.h"
#include "fstream"
//////////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////////
//静态变量
//扑克数据,一脚癞油的基础数据
const BYTE CGameLogicOther::m_cbCardDataArray[MAX_REPERTORY_JZ]=
{
	0x01,0x02,0x03,0x04,0x05,0x06,0x07,0x08,0x09,						//万子
	0x01,0x02,0x03,0x04,0x05,0x06,0x07,0x08,0x09,						//万子
	0x01,0x02,0x03,0x04,0x05,0x06,0x07,0x08,0x09,						//万子
	0x01,0x02,0x03,0x04,0x05,0x06,0x07,0x08,0x09,						//万子
	0x11,0x12,0x13,0x14,0x15,0x16,0x17,0x18,0x19,						//索子
	0x11,0x12,0x13,0x14,0x15,0x16,0x17,0x18,0x19,						//索子
	0x11,0x12,0x13,0x14,0x15,0x16,0x17,0x18,0x19,						//索子
	0x11,0x12,0x13,0x14,0x15,0x16,0x17,0x18,0x19,						//索子
	0x21,0x22,0x23,0x24,0x25,0x26,0x27,0x28,0x29,						//同子
	0x21,0x22,0x23,0x24,0x25,0x26,0x27,0x28,0x29,						//同子
	0x21,0x22,0x23,0x24,0x25,0x26,0x27,0x28,0x29,						//同子
	0x21,0x22,0x23,0x24,0x25,0x26,0x27,0x28,0x29,						//同子
	0x31,0x32,0x33,0x34,0x35,0x36,0x37,									//字牌
	0x31,0x32,0x33,0x34,0x35,0x36,0x37,									//字牌
	0x31,0x32,0x33,0x34,0x35,0x36,0x37,									//字牌
	0x31,0x32,0x33,0x34,0x35,0x36,0x37,									//字牌
};
//////////////////////////////////////////////////////////////////////////

//构造函数
CGameLogicOther::CGameLogicOther(CTableFrameSinkOther* pTableFramSink)
{
	m_pTableFramSink = pTableFramSink;
}

//析构函数
CGameLogicOther::~CGameLogicOther()
{
}

//混乱扑克
BYTE CGameLogicOther::RandCardData(BYTE cbCardData[], BYTE cbMaxCardCount,int TableID)
{
	BYTE cbCardDataTemp[MAX_REPERTORY_JZ];
	BYTE cbMaxCount = cbMaxCardCount < MAX_REPERTORY_JZ ? cbMaxCardCount : MAX_REPERTORY_JZ;

	//混乱准备
	CopyMemory(cbCardDataTemp, m_cbCardDataArray, cbMaxCardCount);
	
	//混乱扑克
	BYTE cbRandCount = 0, cbPosition = 0;
	srand(time(0) * TableID);
	do
	{
		cbPosition = rand() % (cbMaxCount - cbRandCount);
		cbCardData[cbRandCount++] = cbCardDataTemp[cbPosition];
		cbCardDataTemp[cbPosition] = cbCardDataTemp[cbMaxCount - cbRandCount];
	} while (cbRandCount < cbMaxCount);
	cbRandCount = 0, cbPosition = 0;
	ZeroMemory(cbCardDataTemp, sizeof(cbCardDataTemp));
	CopyMemory(cbCardDataTemp, cbCardData, sizeof(cbCardDataTemp));
	ZeroMemory(cbCardData, sizeof(cbCardData));
	do
	{
		cbPosition = rand() % (cbMaxCount - cbRandCount);
		cbCardData[cbRandCount++] = cbCardDataTemp[cbPosition];
		cbCardDataTemp[cbPosition] = cbCardDataTemp[cbMaxCount - cbRandCount];
	} while (cbRandCount < cbMaxCount);
	return cbMaxCount;
}

//删除扑克
bool CGameLogicOther::RemoveCard(BYTE cbCardIndex[MAX_INDEX],BYTE cbRemoveCard)
{
	//效验扑克
	ASSERT(IsValidCard(cbRemoveCard));
	ASSERT(cbCardIndex[SwitchToCardIndex(cbRemoveCard)]>0);

	//删除扑克
	BYTE cbRemoveIndex = SwitchToCardIndex(cbRemoveCard);
	if (cbCardIndex[cbRemoveIndex]>0)
	{
		cbCardIndex[cbRemoveIndex]--;
		return true;
	}

	//失败效验
	ASSERT(FALSE);

	return false;
}

//删除扑克
bool CGameLogicOther::RemoveCard(BYTE cbCardIndex[MAX_INDEX], const BYTE cbRemoveCard[], BYTE cbRemoveCount)
{
	//删除扑克
	for (BYTE i=0;i<cbRemoveCount;i++)
	{
		//效验扑克
		ASSERT(IsValidCard(cbRemoveCard[i]));
		ASSERT(cbCardIndex[SwitchToCardIndex(cbRemoveCard[i])]>0);

		//删除扑克
		BYTE cbRemoveIndex = SwitchToCardIndex(cbRemoveCard[i]);
		if (cbCardIndex[cbRemoveIndex]==0)
		{
			//错误断言
			ASSERT(FALSE);

			//还原删除
			for (BYTE j=0;j<i;j++) 
			{
				ASSERT(IsValidCard(cbRemoveCard[j]));
				cbCardIndex[SwitchToCardIndex(cbRemoveCard[j])]++;
			}

			return false;
		}
		else 
		{
			//删除扑克
			--cbCardIndex[cbRemoveIndex];
		}
	}

	return true;
}

//删除扑克
bool CGameLogicOther::RemoveCard(BYTE cbCardData[], BYTE cbCardCount, const BYTE cbRemoveCard[], BYTE cbRemoveCount)
{
	//检验数据
	ASSERT(cbCardCount<=14);
	ASSERT(cbRemoveCount<=cbCardCount);

	//定义变量
	BYTE cbDeleteCount=0,cbTempCardData[14];
	if (cbCardCount>CountArray(cbTempCardData))
		return false;
	CopyMemory(cbTempCardData,cbCardData,cbCardCount*sizeof(cbCardData[0]));

	//置零扑克
	for (BYTE i=0;i<cbRemoveCount;i++)
	{
		for (BYTE j=0;j<cbCardCount;j++)
		{
			if (cbRemoveCard[i]==cbTempCardData[j])
			{
				cbDeleteCount++;
				cbTempCardData[j]=0;
				break;
			}
		}
	}

	//成功判断
	if (cbDeleteCount!=cbRemoveCount) 
	{
		ASSERT(FALSE);
		return false;
	}

	//清理扑克
	BYTE cbCardPos=0;
	for (BYTE i=0;i<cbCardCount;i++)
	{
		if (cbTempCardData[i]!=0) 
			cbCardData[cbCardPos++]=cbTempCardData[i];
	}

	return true;
}

//有效判断
bool CGameLogicOther::IsValidCard(BYTE cbCardData)
{
	BYTE cbValue=(cbCardData&MASK_VALUE);
	BYTE cbColor=(cbCardData&MASK_COLOR)>>4;
	return (((cbValue >= 1) && (cbValue <= 9) && (cbColor <= 2)) || ((cbValue >= 1) && (cbValue <= 7) && (cbColor == 3)));
}


//扑克数目
BYTE CGameLogicOther::GetCardCount(const BYTE cbCardIndex[MAX_INDEX], BYTE cbMaxCardIndex)
{
	//数目统计
	BYTE cbMaxIndex = cbMaxCardIndex < MAX_INDEX ? cbMaxCardIndex : MAX_INDEX;
	BYTE cbCardCount=0;
	for (BYTE i = 0; i< cbMaxIndex; i++)
		cbCardCount+=cbCardIndex[i];

	return cbCardCount;
}

//获取组合
BYTE CGameLogicOther::GetWeaveCard(int cbWeaveKind, BYTE cbCenterCard, BYTE cbCardBuffer[4])
{
	//组合扑克
	switch (cbWeaveKind)
	{
	case WIK_LEFT:		//上牌操作
	{
		//设置变量
		cbCardBuffer[0] = cbCenterCard;
		cbCardBuffer[1] = cbCenterCard + 1;
		cbCardBuffer[2] = cbCenterCard + 2;

		return 3;
	}
	case WIK_RIGHT:		//上牌操作
	{
		//设置变量
		cbCardBuffer[0] = cbCenterCard;
		cbCardBuffer[1] = cbCenterCard - 1;
		cbCardBuffer[2] = cbCenterCard - 2;

		return 3;
	}
	case WIK_CENTER:	//上牌操作
	{
		//设置变量
		cbCardBuffer[0] = cbCenterCard;
		cbCardBuffer[1] = cbCenterCard - 1;
		cbCardBuffer[2] = cbCenterCard + 1;

		return 3;
	}
	case WIK_PENG:		//碰牌操作
	{
		//设置变量
		cbCardBuffer[0] = cbCenterCard;
		cbCardBuffer[1] = cbCenterCard;
		cbCardBuffer[2] = cbCenterCard;

		return 3;
	}
	case WIK_MING_GANG:		//明杠牌操作
	{
		//设置变量
		cbCardBuffer[0] = cbCenterCard;
		cbCardBuffer[1] = cbCenterCard;
		cbCardBuffer[2] = cbCenterCard;
		cbCardBuffer[3] = cbCenterCard;

		return 4;
	}
	case WIK_AN_GANG:		//暗杠牌操作
	{
		//设置变量
		cbCardBuffer[0] = cbCenterCard;
		cbCardBuffer[1] = cbCenterCard;
		cbCardBuffer[2] = cbCenterCard;
		cbCardBuffer[3] = cbCenterCard;

		return 4;
	}
	case WIK_BU_GANG:      //补杠牌操作
	{
		cbCardBuffer[0] = cbCenterCard;
		cbCardBuffer[1] = cbCenterCard;
		cbCardBuffer[2] = cbCenterCard;
		cbCardBuffer[3] = cbCenterCard;

		return 4;
	}
	default:
	{
		ASSERT(FALSE);
	}
	}
	return 0;
}

//动作等级,只有碰，杠
BYTE CGameLogicOther::GetUserActionRank(int cbUserAction)
{
	//胡牌等级
	if (cbUserAction&WIK_CHI_HU) { return 4; }

	if (cbUserAction&WIK_DUO_PAO) { return 3; }
	//杠牌等级
	if (cbUserAction&WIK_MING_GANG) { return 2; }

	//碰牌等级
	if (cbUserAction&WIK_PENG) { return 1; }

	//上牌等级
	//if (cbUserAction&(WIK_RIGHT|WIK_CENTER|WIK_LEFT)) { return 1; }

	return 0;
}

//胡牌倍数@yuangjin
BYTE CGameLogicOther::GetChiHuActionBeiShu(const CChiHuRight & ChiHuRight)
{
	BYTE wFanShu = 0;
	/*if (!(ChiHuRight&CHR_QI_XIAO_DUI).IsEmpty())
	{
		wFanShu = 3;
		if (!(ChiHuRight&CHR_HAO_HUA_QI_XIAO_DUI).IsEmpty())
		{
			wFanShu = 6;
			if (!(ChiHuRight&CHR_QING_YI_SE).IsEmpty())
			{
				wFanShu = 9;
			}
		}
		if (!(ChiHuRight&CHR_QING_YI_SE).IsEmpty())
		{
			wFanShu = 6;
		}
	}		
	else if (!(ChiHuRight&CHR_QING_YI_SE).IsEmpty())
	{
		wFanShu = 3;
		if (!(ChiHuRight&CHR_YI_TIAO_LONG).IsEmpty())
		{
			wFanShu = 6;
		}
	}
	else if (!(ChiHuRight&CHR_YI_TIAO_LONG).IsEmpty())
	{
		wFanShu = 3;
		if (!(ChiHuRight&CHR_QING_YI_SE).IsEmpty())
		{
			wFanShu = 6;
		}
	}
	else if (!(ChiHuRight&CHR_CHI_HU).IsEmpty())
		wFanShu = 1;
	else
	{
		ASSERT(FALSE);
		wFanShu = 1;
	}*/
	return wFanShu;
}

//胡牌等级@yuanjing
WORD CGameLogicOther::GetChiHuActionPaiXing(const CChiHuRight & ChiHuRight)
{
	WORD  PaiXing = 0;
	/*if (!(ChiHuRight&CHR_QI_XIAO_DUI).IsEmpty())
	{
		PaiXing = CHR_QI_XIAO_DUI;
		if (!(ChiHuRight&CHR_HAO_HUA_QI_XIAO_DUI).IsEmpty())
		{
			PaiXing = CHR_HAO_HUA_QI_XIAO_DUI;
		}
		if (!(ChiHuRight&CHR_QING_YI_SE).IsEmpty())
		{
			PaiXing |= CHR_QING_YI_SE;
		}
	}
	else if (!(ChiHuRight&CHR_YI_TIAO_LONG).IsEmpty())
	{
		PaiXing = CHR_YI_TIAO_LONG;
		if (!(ChiHuRight&CHR_QING_YI_SE).IsEmpty())
		{
			PaiXing |= CHR_QING_YI_SE;
		}
	}
	else if (!(ChiHuRight&CHR_QING_YI_SE).IsEmpty())
	{
		PaiXing = CHR_QING_YI_SE;
	}
	else if (!(ChiHuRight&CHR_SHI_SAN_YAO).IsEmpty())
	{
		PaiXing = CHR_SHI_SAN_YAO;
	}
	else if (!(ChiHuRight&CHR_CHI_HU).IsEmpty())
		PaiXing = CHR_CHI_HU;
	else
	{
		ASSERT(FALSE);
		PaiXing = CHR_CHI_HU;
	}*/
	return PaiXing;
}

//碰牌判断
int CGameLogicOther::EstimatePengCard(const BYTE cbCardIndex[MAX_INDEX], BYTE cbMaxCardIndex, BYTE cbCurrentCard, BYTE HaoZiCard)
{
	//参数效验
	ASSERT(IsValidCard(cbCurrentCard));
	BYTE cbMaxIndex = cbMaxCardIndex < MAX_INDEX ? cbMaxCardIndex : MAX_INDEX;

	//碰牌判断
	return (cbCardIndex[SwitchToCardIndex(cbCurrentCard)]  >= 2) ? WIK_PENG : WIK_NULL;
}

//杠牌判断
int CGameLogicOther::EstimateGangCard(const BYTE cbCardIndex[MAX_INDEX], BYTE cbMaxCardIndex, BYTE cbCurrentCard, BYTE HaoZiCard,BYTE GuoGang[MAX_COUNT])
{
	//参数效验
	ASSERT(IsValidCard(cbCurrentCard));
	BYTE cbMaxIndex = cbMaxCardIndex < MAX_INDEX ? cbMaxCardIndex : MAX_INDEX;

	for (int i = 0; i < MAX_COUNT; i++)
	{
		if (GuoGang[i] == 0) break;
		if (GuoGang[i] == cbCurrentCard)
			return WIK_NULL;
	}

	BYTE index = SwitchToCardIndex(cbCurrentCard);
	BYTE zhi = cbCardIndex[index];
	//杠牌判断
	return (zhi  == 3) ? WIK_MING_GANG : WIK_NULL;
}

//杠牌分析
int CGameLogicOther::AnalyseGangCard(const BYTE cbCardIndex[MAX_INDEX], BYTE cbMaxCardIndex, const tagWeaveItem WeaveItem[], BYTE cbWeaveCount, tagGangCardResult & GangCardResult, BYTE bProvideCard, BYTE HaoZiCard,BYTE GuoGang[MAX_COUNT])
{
	//设置变量
	BYTE cbMaxIndex = cbMaxCardIndex < MAX_INDEX ? cbMaxCardIndex : MAX_INDEX;
	int cbActionMask = WIK_NULL;
	ZeroMemory(&GangCardResult, sizeof(GangCardResult));

	//手上杠牌
	for (BYTE i = 0; i < cbMaxIndex; i++)
	{
		if (cbCardIndex[i] == 4)
		{
			int  flag = false;
			for (int j = 0; j < MAX_COUNT; j++)
			{
				if (GuoGang[j] == 0) break;
				if (GuoGang[j] == SwitchToCardData(i, cbMaxIndex))
				{
					flag = true; break;
				}

			}
			if (flag == false)
			{
				BYTE cbCardData = SwitchToCardData(i, cbMaxIndex);
				cbActionMask |= WIK_AN_GANG;
				GangCardResult.cbCardData[GangCardResult.cbCardCount++] = cbCardData;
			}
		}
	}

	//组合杠牌
	for (BYTE i = 0; i < cbWeaveCount; i++)
	{
		if (WeaveItem[i].cbWeaveKind == WIK_PENG)
		{
			if (cbCardIndex[SwitchToCardIndex(WeaveItem[i].cbCenterCard)] == 1)
			{
				int flag = false;
				for (int j = 0; j < MAX_COUNT; j++)
				{  
					if (GuoGang[j] == 0) break;
					if (GuoGang[j] == WeaveItem[i].cbCenterCard)
					{
						flag = true; break;
					}

				}
				if (flag == false)
				{
					cbActionMask |= WIK_BU_GANG;
					GangCardResult.cbCardData[GangCardResult.cbCardCount++] = WeaveItem[i].cbCenterCard | 0x40;
				}
			}
		}
	}

	return cbActionMask;
}


int CGameLogicOther::AnalyseChiHuCard(const BYTE cbCardIndex[MAX_INDEX], BYTE cbMaxCardIndex, const tagWeaveItem WeaveItem[], BYTE cbWeaveCount, BYTE cbCurrentCard, CChiHuRight &ChiHuRight, BYTE huType,BYTE HaoZiCard,int Mask)
{
	//变量定义
	int cbChiHuKind = WIK_NULL;
	CAnalyseItemArray AnalyseItemArray;

	//设置变量
	AnalyseItemArray.RemoveAll();
	ChiHuRight.SetEmpty();

	//构造扑克
	BYTE cbCardIndexTemp[MAX_INDEX];
	CopyMemory(cbCardIndexTemp, cbCardIndex, sizeof(cbCardIndexTemp));
	if (cbCurrentCard != 0)
	{
		cbCardIndexTemp[SwitchToCardIndex(cbCurrentCard)]++;
	}

	//扣点点添加十三幺
	/*if (Mask == 10 && IsShiSanYao(cbCardIndexTemp, cbMaxCardIndex, WeaveItem, cbWeaveCount, HaoZiCard))
	{
		ChiHuRight |= CHR_SHI_SAN_YAO;
		return WIK_ZI_MO;
	}

	if (IsQiXiaoDui(cbCardIndexTemp, cbMaxCardIndex, WeaveItem, cbWeaveCount, HaoZiCard))
	{
		ChiHuRight |= CHR_QI_XIAO_DUI;
		if (IsHaoHuaQiXiaoDui(cbCardIndexTemp, cbMaxCardIndex, WeaveItem, cbWeaveCount, HaoZiCard))
		{
			ChiHuRight |= CHR_HAO_HUA_QI_XIAO_DUI;
		}
		if (IsQingYiSe(cbCardIndexTemp, cbMaxCardIndex, WeaveItem, cbWeaveCount, HaoZiCard))
		{
			ChiHuRight |= CHR_QING_YI_SE;
		}
		return WIK_ZI_MO;
	}

	AnalyseCard(cbCardIndexTemp, cbMaxCardIndex, WeaveItem, cbWeaveCount, AnalyseItemArray, HaoZiCard);
	if (AnalyseItemArray.GetCount() > 0)
	{
		if (IsQingYiSe(cbCardIndexTemp, cbMaxCardIndex, WeaveItem, cbWeaveCount, HaoZiCard))
		{
			ChiHuRight |= CHR_QING_YI_SE;
			if (IsYiTiaoLong(cbCardIndexTemp, cbMaxCardIndex, WeaveItem, cbWeaveCount, HaoZiCard))
			{
				ChiHuRight |= CHR_YI_TIAO_LONG;
			}
		}
		else if (IsYiTiaoLong(cbCardIndexTemp, cbMaxCardIndex, WeaveItem, cbWeaveCount, HaoZiCard))
		{
			ChiHuRight |= CHR_YI_TIAO_LONG;
		}
		else
		{
			ChiHuRight = CHR_CHI_HU;
		}
		return WIK_ZI_MO;
	}*/
	return WIK_NULL;
}

//听牌分析,
bool CGameLogicOther::AnalyseTingCard(const BYTE cbCardIndex[MAX_INDEX], BYTE cbMaxCardIndex, const tagWeaveItem WeaveItem[], BYTE cbWeaveCount, BYTE *m_cbTingPaiData, BYTE FanHui[MAX_INDEX], BYTE subMit, bool IsFanBei, BYTE HaoZiCard)
{
	BYTE cbMaxIndex = cbMaxCardIndex < MAX_INDEX ? cbMaxCardIndex : MAX_INDEX;

	//复制数据
	BYTE cbCardIndexTemp[MAX_INDEX];
	CopyMemory(cbCardIndexTemp, cbCardIndex, sizeof(cbCardIndexTemp));
	BYTE cbCardCounts = GetCardCount(cbCardIndexTemp, cbMaxIndex);

	if (cbCardCounts > 1 && (cbCardCounts - 1) % 3 != 0)
	{
		ASSERT(false);
		return false;
	}
	CChiHuRight chr;
	bool IsHu = false;
	for (BYTE i = 0; i < cbMaxIndex; i++)
	{
		if (FanHui[i] ==  0)continue;
		BYTE cbCurrentCard = SwitchToCardData(i, cbMaxIndex);
		if (AnalyseChiHuCard(cbCardIndexTemp, cbMaxIndex, WeaveItem, cbWeaveCount, cbCurrentCard, chr, subMit, HaoZiCard))
		{
			if (IsFanBei)
			{
				m_cbTingPaiData[i] = GetChiHuActionBeiShu(chr);
			}
			else
			{
				if (i < 27)
				{
					m_cbTingPaiData[i] =  i % 9 + 1;
				}
				else
				{
					m_cbTingPaiData[i] = 10;
				}
			}			
			IsHu = true;
		}
		else
		{
			m_cbTingPaiData[i] = 0;
		}				
	}
	return IsHu;
}

//扑克转换
BYTE CGameLogicOther::SwitchToCardData(BYTE cbCardIndex, BYTE caMaxCardIndex)
{
	ASSERT(cbCardIndex<caMaxCardIndex);
	return ((cbCardIndex / 9) << 4) | (cbCardIndex % 9 + 1);
}

//扑克转换
BYTE CGameLogicOther::SwitchToCardIndex(BYTE cbCardData)
{
	ASSERT(IsValidCard(cbCardData));
	return ((cbCardData&MASK_COLOR) >> 4) * 9 + (cbCardData&MASK_VALUE) - 1;
}

//扑克转换
BYTE CGameLogicOther::SwitchToCardData(const BYTE cbCardIndex[MAX_INDEX], BYTE cbMaxCardIndex, BYTE cbCardData[MAX_COUNT])
{   
	//转换扑克
	BYTE cbMaxIndex = cbMaxCardIndex < MAX_INDEX ? cbMaxCardIndex : MAX_INDEX;
	BYTE cbPosition = 0;
	for (BYTE i = 0; i < cbMaxCardIndex; i++)
	{
		if (cbCardIndex[i] != 0)
		{
			for (BYTE j = 0; j < cbCardIndex[i]; j++)
			{
				ASSERT(cbPosition < cbMaxIndex);
				cbCardData[cbPosition++] = SwitchToCardData(i, cbMaxIndex);
			}
		}
	}
	return cbPosition;
}

//扑克转换
BYTE CGameLogicOther::SwitchToCardIndex(const BYTE cbCardData[], BYTE cbCardCount, BYTE cbCardIndex[MAX_INDEX])
{
	//设置变量
	ZeroMemory(cbCardIndex, sizeof(BYTE)*MAX_INDEX);
	//转换扑克
	for (BYTE i = 0; i<cbCardCount; i++)
	{
		ASSERT(IsValidCard(cbCardData[i]));
		cbCardIndex[SwitchToCardIndex(cbCardData[i])]++;
	}
	return cbCardCount;
}

//递归算法
bool CGameLogicOther::FindZuHe(BYTE cbCardData[MAX_INDEX], BYTE cbMaxCardIndex, BYTE HaoZiCard, BYTE  HaoZiCount, tagAnalyseItem & AnalyseItem, BYTE  &cbWeaveCount)
{

	BYTE cbMaxIndex = cbMaxCardIndex < MAX_INDEX ? cbMaxCardIndex : MAX_INDEX;
	//变量定义
	BYTE cbKindItemCount = 0;
	tagKindItem KindItem[27 * 2 + 7 + 14];
	ZeroMemory(KindItem, sizeof(KindItem));

	
	BYTE cbCardCounts = GetCardCount(cbCardData, cbMaxIndex);
	BYTE cbLessKindItem = (cbCardCounts + HaoZiCount - 2) / 3;
	if (cbCardCounts>14) return false;
	//没有数据
	if (cbCardCounts == 0 || HaoZiCount > cbCardCounts)
	{
		AnalyseItem.cbCardEye = HaoZiCard;
		return true;
	}

	//总共剩下两个数据
	if (cbCardCounts + HaoZiCount == 2 )
	{
		for (BYTE i = 0; i < cbMaxIndex; i++)
		{
			if (cbCardData[i] == 2 || (cbCardData[i] == 1 && HaoZiCount ==1))
			{
				//变量定义;
				AnalyseItem.cbCardEye = SwitchToCardData(i, cbMaxIndex);
				return true;

			}
		}
		return false;
	}

	for (BYTE i = 0; i < cbMaxIndex; i++)
	{
		//同牌判断
		if (cbCardData[i] >= 3)
		{
			KindItem[cbKindItemCount].cbCardIndex[0] = i;
			KindItem[cbKindItemCount].cbCardIndex[1] = i;
			KindItem[cbKindItemCount].cbCardIndex[2] = i;
			KindItem[cbKindItemCount].cbWeaveKind = WIK_PENG;
			KindItem[cbKindItemCount].cbCenterCard = SwitchToCardData(i, cbMaxIndex);
			KindItem[cbKindItemCount].cbValidIndex[0] = i;
			KindItem[cbKindItemCount].cbValidIndex[1] = i;
			KindItem[cbKindItemCount].cbValidIndex[2] = i;
			cbKindItemCount++;
		}

		//连牌判断
		if ((i < (27 - 2)) && ((i % 9) < 7))
		{
			if (cbCardData[i] + cbCardData[i + 1] + cbCardData[i + 2] >= 3)
			{
				BYTE cbIndex[3] = { cbCardData[i], cbCardData[i + 1], cbCardData[i + 2] };
				int nMagicCountTemp = 0;
				BYTE cbValidIndex[3];

				while (nMagicCountTemp + cbIndex[0] + cbIndex[1] + cbIndex[2] >= 3)
				{

					for (BYTE j = 0; j < CountArray(cbIndex); j++)
					{
						if (cbIndex[j] > 0)
						{
							cbIndex[j]--;
							cbValidIndex[j] = i + j;
						}
						else
						{

							nMagicCountTemp--;
						}
					}
					if (nMagicCountTemp >= 0)
					{
						ASSERT(cbKindItemCount < CountArray(KindItem));
						KindItem[cbKindItemCount].cbCardIndex[0] = i;
						KindItem[cbKindItemCount].cbCardIndex[1] = i + 1;
						KindItem[cbKindItemCount].cbCardIndex[2] = i + 2;
						KindItem[cbKindItemCount].cbWeaveKind = WIK_LEFT;
						KindItem[cbKindItemCount].cbCenterCard = SwitchToCardData(i, cbMaxIndex);
						CopyMemory(KindItem[cbKindItemCount].cbValidIndex, cbValidIndex, sizeof(cbValidIndex));
						cbKindItemCount++;

					}
					else break;
				}
			}
		}
	}

	//耗子数目弥补不了缺的组合数
	if (cbKindItemCount + HaoZiCount < cbLessKindItem)
	{
		return false;
	}

	//补一个耗子
	if (HaoZiCount >= 1 && cbKindItemCount< cbLessKindItem)
	{
		for (BYTE i = 0; i < cbMaxIndex; i++)
		{
			//补同
			if (cbCardData[i] == 2)
			{
				KindItem[cbKindItemCount].cbCardIndex[0] = i;
				KindItem[cbKindItemCount].cbCardIndex[1] = i;
				KindItem[cbKindItemCount].cbCardIndex[2] = SwitchToCardIndex(HaoZiCard);
				KindItem[cbKindItemCount].cbWeaveKind = WIK_PENG;
				KindItem[cbKindItemCount].cbCenterCard = SwitchToCardData(i, cbMaxIndex);
				KindItem[cbKindItemCount].cbValidIndex[0] = i;
				KindItem[cbKindItemCount].cbValidIndex[1] = i;
				KindItem[cbKindItemCount].cbValidIndex[2] = SwitchToCardIndex(HaoZiCard);
				cbKindItemCount++;
			}

			//连牌判断
			if ((i < (27 - 2)) && ((i % 9) < 7))
			{
				if (cbCardData[i]==0 && cbCardData[i + 1] && cbCardData[i + 2])
				{
					KindItem[cbKindItemCount].cbCardIndex[0] = SwitchToCardIndex(HaoZiCard);
					KindItem[cbKindItemCount].cbCardIndex[1] = i + 1;
					KindItem[cbKindItemCount].cbCardIndex[2] = i + 2;
					KindItem[cbKindItemCount].cbWeaveKind = WIK_LEFT;
					KindItem[cbKindItemCount].cbCenterCard = SwitchToCardData(i, cbMaxIndex);
					KindItem[cbKindItemCount].cbValidIndex[0] = SwitchToCardIndex(HaoZiCard);
					KindItem[cbKindItemCount].cbValidIndex[1] = i + 1;
					KindItem[cbKindItemCount].cbValidIndex[2] = i + 2;
					cbKindItemCount++;

				}

				if (cbCardData[i] && cbCardData[i + 1] == 0 && cbCardData[i + 2])
				{

					KindItem[cbKindItemCount].cbCardIndex[0] = i;
					KindItem[cbKindItemCount].cbCardIndex[1] = SwitchToCardIndex(HaoZiCard);
					KindItem[cbKindItemCount].cbCardIndex[2] = i + 2;
					KindItem[cbKindItemCount].cbWeaveKind = WIK_LEFT;
					KindItem[cbKindItemCount].cbCenterCard = SwitchToCardData(i, cbMaxIndex);
					KindItem[cbKindItemCount].cbValidIndex[0] = i;
					KindItem[cbKindItemCount].cbValidIndex[1] = SwitchToCardIndex(HaoZiCard);
					KindItem[cbKindItemCount].cbValidIndex[2] = i + 2;
					cbKindItemCount++;

				}

				if (cbCardData[i] && cbCardData[i + 1] && cbCardData[i + 2] == 0 && i % 9 == 0)
				{
					KindItem[cbKindItemCount].cbCardIndex[0] = i;
					KindItem[cbKindItemCount].cbCardIndex[1] = i + 1;
					KindItem[cbKindItemCount].cbCardIndex[2] = SwitchToCardIndex(HaoZiCard);
					KindItem[cbKindItemCount].cbWeaveKind = WIK_LEFT;
					KindItem[cbKindItemCount].cbCenterCard = SwitchToCardData(i, cbMaxIndex);
					KindItem[cbKindItemCount].cbValidIndex[0] = i;
					KindItem[cbKindItemCount].cbValidIndex[1] = i + 1;
					KindItem[cbKindItemCount].cbValidIndex[2] = SwitchToCardIndex(HaoZiCard);
					cbKindItemCount++;

				}
			}
		}
	}
	////补两个耗子
	//if (cbKindItemCount == 0 && HaoZiCount>=2)
	//{
	//	//补同
	//	for (BYTE i = 0; i < cbMaxIndex; i++)
	//	{
	//		if (cbCardData[i] == 1)
	//		{
	//			KindItem[cbKindItemCount].cbCardIndex[0] = i;
	//			KindItem[cbKindItemCount].cbCardIndex[1] = SwitchToCardIndex(HaoZiCard);
	//			KindItem[cbKindItemCount].cbCardIndex[2] = SwitchToCardIndex(HaoZiCard);
	//			KindItem[cbKindItemCount].cbWeaveKind = WIK_PENG;
	//			KindItem[cbKindItemCount].cbCenterCard = SwitchToCardData(i, cbMaxIndex);
	//			KindItem[cbKindItemCount].cbValidIndex[0] = i;
	//			KindItem[cbKindItemCount].cbValidIndex[1] = SwitchToCardIndex(HaoZiCard);
	//			KindItem[cbKindItemCount].cbValidIndex[2] = SwitchToCardIndex(HaoZiCard);
	//			cbKindItemCount++;
	//		}
	//	}
	//}
	//没找到组合
	if (cbKindItemCount == 0)
	{
		return false;
	}
	else
	{
		bool result = false;
		BYTE cbMagicCardIndex[MAX_INDEX] = { 0 };
		for (int i = 0; i < cbKindItemCount; i++)
		{
			ZeroMemory(cbMagicCardIndex, sizeof(cbMagicCardIndex));
			CopyMemory(cbMagicCardIndex, cbCardData, sizeof(cbMagicCardIndex));

			//去掉一个组合

			BYTE count = HaoZiCount;
			if (HaoZiCard && count>0 && KindItem[i].cbCardIndex[0] == SwitchToCardIndex(HaoZiCard))
			{
				count--;
				
			}
			else
			{
				cbMagicCardIndex[KindItem[i].cbCardIndex[0]]--;
			}

			if (HaoZiCard && count>0 && KindItem[i].cbCardIndex[1] == SwitchToCardIndex(HaoZiCard))
			{
				count--;

			}
			else
			{
				cbMagicCardIndex[KindItem[i].cbCardIndex[1]]--;
			}

			if (HaoZiCard && count>0 && KindItem[i].cbCardIndex[2] == SwitchToCardIndex(HaoZiCard))
			{
				count--;

			}
			else
			{
				cbMagicCardIndex[KindItem[i].cbCardIndex[2]]--;
			}



			result = FindZuHe(cbMagicCardIndex, cbMaxCardIndex, HaoZiCard, count, AnalyseItem, cbWeaveCount);
			if (result == true)
			{
				char temp1[10], temp2[10], temp3[10];
				itoa(KindItem[i].cbValidIndex[0], temp1, 10);
				itoa(KindItem[i].cbValidIndex[1], temp2, 10);
				itoa(KindItem[i].cbValidIndex[2], temp3, 10);


				AnalyseItem.cbWeaveKind[cbWeaveCount] = KindItem[i].cbWeaveKind;
				AnalyseItem.cbCenterCard[cbWeaveCount] = KindItem[i].cbCenterCard;
				AnalyseItem.cbCardData[cbWeaveCount][0] = SwitchToCardData(KindItem[i].cbValidIndex[0], cbMaxIndex);
				AnalyseItem.cbCardData[cbWeaveCount][1] = SwitchToCardData(KindItem[i].cbValidIndex[1], cbMaxIndex);
				AnalyseItem.cbCardData[cbWeaveCount][2] = SwitchToCardData(KindItem[i].cbValidIndex[2], cbMaxIndex);
				cbWeaveCount++;
				break;
			}	
		}
		return result;
	}
	return false;
}

//分析扑克
bool CGameLogicOther::AnalyseCard(const BYTE cbCardIndex[MAX_INDEX], BYTE cbMaxCardIndex, const tagWeaveItem WeaveItem[], BYTE cbWeaveCount, CAnalyseItemArray & AnalyseItemArray, BYTE HaoZiCard)
{
	//计算数目
	BYTE cbMaxIndex = cbMaxCardIndex < MAX_INDEX ? cbMaxCardIndex : MAX_INDEX;
	BYTE cbCardCounts = GetCardCount(cbCardIndex, cbMaxIndex);

	//效验数目
	if ((cbCardCounts<2) || (cbCardCounts>MAX_COUNT) || ((cbCardCounts - 2) % 3 != 0))
		return false;

	//确定耗子数目
	int HaoZiCount = 0;
	if (HaoZiCard)
	{
		HaoZiCount = cbCardIndex[SwitchToCardIndex(HaoZiCard)];
	}

	//变量定义
	BYTE cbKindItemCount = 0;
	tagKindItem KindItem[27 * 2 + 7 + 14];
	ZeroMemory(KindItem, sizeof(KindItem));

	//需求判断
	BYTE cbLessKindItem = (cbCardCounts - 2) / 3;
	//ASSERT((cbLessKindItem + cbWeaveCount) == 4);

	//单吊判断
	if (cbLessKindItem == 0)
	{
		//效验参数
		//ASSERT((cbCardCounts == 2) && (cbWeaveCount == 4));

		//牌眼判断
		for (BYTE i = 0; i < cbMaxIndex; i++)
		{
			if (cbCardIndex[i] == 2 || (HaoZiCard && cbCardIndex[SwitchToCardIndex(HaoZiCard)]))
			{
				//变量定义
				tagAnalyseItem AnalyseItem;
				ZeroMemory(&AnalyseItem, sizeof(AnalyseItem));

				//设置结果
				for (BYTE j = 0; j < cbWeaveCount; j++)
				{
					AnalyseItem.cbWeaveKind[j] = WeaveItem[j].cbWeaveKind;
					AnalyseItem.cbCenterCard[j] = WeaveItem[j].cbCenterCard;
					GetWeaveCard(WeaveItem[j].cbWeaveKind, WeaveItem[j].cbCenterCard, AnalyseItem.cbCardData[j]);
				}
				AnalyseItem.cbCardEye = SwitchToCardData(i, cbMaxIndex);
				//插入结果
				AnalyseItemArray.Add(AnalyseItem);

				return true;
			}
		}
		return false;
	}

	//拆分分析，用户手上的临时牌变量
	BYTE cbMagicCardIndex[MAX_INDEX];
	CopyMemory(cbMagicCardIndex, cbCardIndex, sizeof(cbMagicCardIndex));


	if (cbCardCounts >= 3)
	{
		//有无耗子
		if (true)
		{
			tagAnalyseItem AnalyseItem;
			ZeroMemory(&AnalyseItem, sizeof(AnalyseItem));

			if (HaoZiCard > 0)
			{
				cbMagicCardIndex[SwitchToCardIndex(HaoZiCard)] = 0;
			}
			
			BYTE cbCardCounts = GetCardCount(cbMagicCardIndex, cbMaxIndex);
			bool result = FindZuHe(cbMagicCardIndex, cbMaxIndex, HaoZiCard, HaoZiCount, AnalyseItem, cbWeaveCount);
			if (result)
			{
				AnalyseItemArray.Add(AnalyseItem);
				return true;
			}
			return false;
		}

		for (BYTE i = 0; i < cbMaxIndex; i++)
		{
			//同牌判断
			if (cbMagicCardIndex[i] >= 3)
			{
				KindItem[cbKindItemCount].cbCardIndex[0] = i;
				KindItem[cbKindItemCount].cbCardIndex[1] = i;
				KindItem[cbKindItemCount].cbCardIndex[2] = i;
				KindItem[cbKindItemCount].cbWeaveKind = WIK_PENG;
				KindItem[cbKindItemCount].cbCenterCard = SwitchToCardData(i, cbMaxIndex);
				KindItem[cbKindItemCount].cbValidIndex[0] = i;
				KindItem[cbKindItemCount].cbValidIndex[1] = i;
				KindItem[cbKindItemCount].cbValidIndex[2] = i;
				cbKindItemCount++;
			}

			//连牌判断
			if ((i < (27 - 2)) && ((i % 9) < 7))
			{
				if (cbMagicCardIndex[i] + cbMagicCardIndex[i + 1] + cbMagicCardIndex[i + 2] >= 3)
				{
					BYTE cbIndex[3] = { cbMagicCardIndex[i], cbMagicCardIndex[i + 1], cbMagicCardIndex[i + 2] };
					int nMagicCountTemp = 0;
					BYTE cbValidIndex[3];

					while (nMagicCountTemp + cbIndex[0] + cbIndex[1] + cbIndex[2] >= 3)
					{

						for (BYTE j = 0; j < CountArray(cbIndex); j++)
						{
							if (cbIndex[j] > 0)
							{
								cbIndex[j]--;
								cbValidIndex[j] = i + j;
							}
							else
							{

								nMagicCountTemp--;
							}
						}
						if (nMagicCountTemp >= 0)
						{

							ASSERT(cbKindItemCount < CountArray(KindItem));
							KindItem[cbKindItemCount].cbCardIndex[0] = i;
							KindItem[cbKindItemCount].cbCardIndex[1] = i + 1;
							KindItem[cbKindItemCount].cbCardIndex[2] = i + 2;
							KindItem[cbKindItemCount].cbWeaveKind = WIK_LEFT;
							KindItem[cbKindItemCount].cbCenterCard = SwitchToCardData(i, cbMaxIndex);
							CopyMemory(KindItem[cbKindItemCount].cbValidIndex, cbValidIndex, sizeof(cbValidIndex));
							cbKindItemCount++;

						}
						else break;
					}
				}
			}
		}
	}

	if (cbKindItemCount + HaoZiCount < cbLessKindItem) return false;
	//补牌判断
	if (HaoZiCount)
	{
		for(BYTE i = 0; i < cbMaxIndex; i++)
		{
			//补同
			if (cbMagicCardIndex[i] == 2)
			{
				KindItem[cbKindItemCount].cbCardIndex[0] = i;
				KindItem[cbKindItemCount].cbCardIndex[1] = i;
				KindItem[cbKindItemCount].cbCardIndex[2] = SwitchToCardIndex(HaoZiCard);
				KindItem[cbKindItemCount].cbWeaveKind = WIK_PENG;
				KindItem[cbKindItemCount].cbCenterCard = SwitchToCardData(i, cbMaxIndex);
				KindItem[cbKindItemCount].cbValidIndex[0] = i;
				KindItem[cbKindItemCount].cbValidIndex[1] = i;
				KindItem[cbKindItemCount].cbValidIndex[2] = SwitchToCardIndex(HaoZiCard);
				cbKindItemCount++;
			}

			//连牌判断
			if ((i < (27 - 2)) && ((i % 9) < 7))
			{
				int num1 = cbMagicCardIndex[i];
				int num2 = cbMagicCardIndex[i + 1];
				int num3 = cbMagicCardIndex[i + 2];
				int minnum = num1 < num2 ? num1 : num2;
				minnum = num3 < minnum ? num3 : minnum;

				if (num1 - minnum == 0 && num2 - minnum>0 && num3 - minnum>0)
				{
					int MinNum = num2 - minnum<num3 - minnum ? num2 - minnum : num3 - minnum;
					while (MinNum)
					{
						KindItem[cbKindItemCount].cbCardIndex[0] = SwitchToCardIndex(HaoZiCard);
						KindItem[cbKindItemCount].cbCardIndex[1] = i + 1;
						KindItem[cbKindItemCount].cbCardIndex[2] = i + 2;
						KindItem[cbKindItemCount].cbWeaveKind = WIK_LEFT;
						KindItem[cbKindItemCount].cbCenterCard = SwitchToCardData(i, cbMaxIndex);
						KindItem[cbKindItemCount].cbValidIndex[0] = SwitchToCardIndex(HaoZiCard);
						KindItem[cbKindItemCount].cbValidIndex[1] = i + 1;
						KindItem[cbKindItemCount].cbValidIndex[2] = i + 2;
						cbKindItemCount++;
						MinNum--;
					}

				}

				if (num1 - minnum > 0 && num2 - minnum== 0 && num3 - minnum>0)
				{
					int MinNum = num1 - minnum < num3 - minnum ? num1 - minnum : num3 - minnum;
					while (MinNum)
					{
						KindItem[cbKindItemCount].cbCardIndex[0] = i;
						KindItem[cbKindItemCount].cbCardIndex[1] = SwitchToCardIndex(HaoZiCard);
						KindItem[cbKindItemCount].cbCardIndex[2] = i + 2;
						KindItem[cbKindItemCount].cbWeaveKind = WIK_LEFT;
						KindItem[cbKindItemCount].cbCenterCard = SwitchToCardData(i, cbMaxIndex);
						KindItem[cbKindItemCount].cbValidIndex[0] = i;
						KindItem[cbKindItemCount].cbValidIndex[1] = SwitchToCardIndex(HaoZiCard);
						KindItem[cbKindItemCount].cbValidIndex[2] = i + 2;
						cbKindItemCount++;
						MinNum--;
					}

				}

				if (num1 - minnum > 0 && num2 - minnum > 0 && num3 - minnum == 0 && i %9 == 0)
				{
					int MinNum = num1 - minnum  < num2 - minnum ? num1 - minnum : num2 - minnum;
					while (MinNum)
					{
						KindItem[cbKindItemCount].cbCardIndex[0] = i;
						KindItem[cbKindItemCount].cbCardIndex[1] = i + 1;
						KindItem[cbKindItemCount].cbCardIndex[2] = SwitchToCardIndex(HaoZiCard);
						KindItem[cbKindItemCount].cbWeaveKind = WIK_LEFT;
						KindItem[cbKindItemCount].cbCenterCard = SwitchToCardData(i, cbMaxIndex);
						KindItem[cbKindItemCount].cbValidIndex[0] = i;
						KindItem[cbKindItemCount].cbValidIndex[1] = i + 1;
						KindItem[cbKindItemCount].cbValidIndex[2] = SwitchToCardIndex(HaoZiCard);
						cbKindItemCount++;
						MinNum--;
					}
				}
			}
		}
	}
	//组合分析
	if (cbKindItemCount >= cbLessKindItem )
	{
		//变量定义
		BYTE cbCardIndexTemp[MAX_INDEX];
		ZeroMemory(cbCardIndexTemp, sizeof(cbCardIndexTemp));
		

		//变量定义
		BYTE cbIndex[4] = { 0, 1, 2, 3 };
		tagKindItem * pKindItem[4];
		ZeroMemory(&pKindItem, sizeof(pKindItem));


		//开始组合
		do
		{
			//设置变量
			CopyMemory(cbCardIndexTemp, cbCardIndex, sizeof(cbCardIndexTemp));
			int tempCount = HaoZiCount;
			for (BYTE i = 0; i < cbLessKindItem; i++)
			{
				pKindItem[i] = &KindItem[cbIndex[i]];
			}

			//数量判断
			bool bEnoughCard = true;
			for (BYTE i = 0; i < cbLessKindItem * 3; i++)
			{
				//存在判断
				BYTE cbCardIndex = pKindItem[i / 3]->cbValidIndex[i % 3];
				if (cbCardIndexTemp[cbCardIndex] == 0)
				{
						bEnoughCard = false;
						break;
				}
				else
				{
					cbCardIndexTemp[cbCardIndex]--;
				}
			}

			//胡牌判断
			if (bEnoughCard == true)
			{
				//牌眼判断
				BYTE cbCardEye = 0;
				bool bMagicEye = false;
				for (BYTE i = 0; i < cbMaxIndex; i++)
				{
					if (cbCardIndexTemp[i] == 2 || (cbCardIndexTemp[i] == 1 && HaoZiCard &&cbCardIndexTemp[SwitchToCardIndex(HaoZiCard)] == 1))
					{
						cbCardEye = SwitchToCardData(i, cbMaxIndex);
						break;
					}
				}

				//组合类型
				if (cbCardEye != 0)
				{
					//变量定义
					tagAnalyseItem AnalyseItem;
					ZeroMemory(&AnalyseItem, sizeof(AnalyseItem));

					//设置组合
					for (BYTE i = 0; i < cbWeaveCount; i++)
					{
						AnalyseItem.cbWeaveKind[i] = WeaveItem[i].cbWeaveKind;
						AnalyseItem.cbCenterCard[i] = WeaveItem[i].cbCenterCard;
						GetWeaveCard(WeaveItem[i].cbWeaveKind, WeaveItem[i].cbCenterCard,
							AnalyseItem.cbCardData[i]);
					}

					//设置牌型
					for (BYTE i = 0; i < cbLessKindItem; i++)
					{
						AnalyseItem.cbWeaveKind[i + cbWeaveCount] = pKindItem[i]->cbWeaveKind;
						AnalyseItem.cbCenterCard[i + cbWeaveCount] = pKindItem[i]->cbCenterCard;
						AnalyseItem.cbCardData[cbWeaveCount + i][0] = SwitchToCardData(pKindItem[i]->cbValidIndex[0], cbMaxIndex);
						AnalyseItem.cbCardData[cbWeaveCount + i][1] = SwitchToCardData(pKindItem[i]->cbValidIndex[1], cbMaxIndex);
						AnalyseItem.cbCardData[cbWeaveCount + i][2] = SwitchToCardData(pKindItem[i]->cbValidIndex[2], cbMaxIndex);
					}

					//设置牌眼
					AnalyseItem.cbCardEye = cbCardEye;

					//插入结果
					AnalyseItemArray.Add(AnalyseItem);
				}
			}

			//设置索引
			if (cbIndex[cbLessKindItem - 1] == (cbKindItemCount - 1))
			{
				BYTE i = cbLessKindItem - 1;
				for (; i > 0; i--)
				{
					if ((cbIndex[i - 1] + 1) != cbIndex[i])
					{
						BYTE cbNewIndex = cbIndex[i - 1];
						for (BYTE j = (i - 1); j < cbLessKindItem; j++)
							cbIndex[j] = cbNewIndex + j - i + 2;
						break;
					}
				}
				if (i == 0)
					break;
			}
			else
				cbIndex[cbLessKindItem - 1]++;
		} while (true);

	}
	return (AnalyseItemArray.GetCount() > 0);
}



//排序,根据牌值排序
bool CGameLogicOther::SortCardList( BYTE cbCardData[MAX_COUNT], BYTE cbCardCount )
{
	//数目过虑
	if (cbCardCount==0||cbCardCount>MAX_COUNT) return false;

	//排序操作
	bool bSorted=true;
	BYTE cbSwitchData=0,cbLast=cbCardCount-1;
	do
	{
		bSorted=true;
		for (BYTE i=0;i<cbLast;i++)
		{
			if (cbCardData[i]>cbCardData[i+1])
			{
				//设置标志
				bSorted=false;

				//扑克数据
				cbSwitchData=cbCardData[i];
				cbCardData[i]=cbCardData[i+1];
				cbCardData[i+1]=cbSwitchData;
			}	
		}
		cbLast--;
	} while(bSorted==false);

	return true;
}

//编码@yuanjing
WORD CGameLogicOther::GetValue(BYTE uNum, BYTE uFanShu, WORD PaiZhi)
{
	WORD mcd = PaiZhi | (uFanShu << 6) | (uNum << 13);
	return mcd;
}
//解码
BYTE CGameLogicOther::DeCodeCard(const WORD cbCardData)
{
	BYTE TempCardData = cbCardData & 0x003F;
	return TempCardData;
}
//解码番数
BYTE CGameLogicOther::DeCodeFanshu(const WORD cbCardData)
{
	BYTE fanshu = (cbCardData & 0x07C0) >> 6;
	return fanshu;
}

bool CGameLogicOther::PeiPai(BYTE ParZhi[MAX_REPERTORY_JZ], BYTE cbMaxCardCount)
{
	BYTE MaxCount = (cbMaxCardCount < MAX_REPERTORY_JZ) ? cbMaxCardCount : MAX_REPERTORY_JZ;
	std::ifstream in;
	std::string filename = "zuopai.dat";
	in.open(filename);
	if (!in.is_open())
	{
		return false;
	}
	static BYTE TempCardData[MAX_REPERTORY_JZ];
	ZeroMemory(TempCardData, sizeof(TempCardData));
	BYTE tempCount = 0;
	char ch[1];
	while (!in.eof())
	{
		in.read(ch, 1);
		TempCardData[tempCount++] = ch[0];
	}
	in.close(); 

	for (BYTE i = 0; i < MaxCount; i++)
	{
		if (TempCardData[MaxCount - i - 1] == 0)return false;
		ParZhi[i] = TempCardData[MaxCount - i - 1];
	}
	return true;
}
BYTE CGameLogicOther::GetEndCard(const BYTE cbCardIndex[MAX_INDEX], BYTE cbMaxCardIndex)
{
	BYTE cbMaxIndex = cbMaxCardIndex < MAX_INDEX ? cbMaxCardIndex : MAX_INDEX;
	for (int i = cbMaxIndex - 1; i >= 0; i--)
	{
		if (cbCardIndex[i] > 0)
		{
			return SwitchToCardData(i, cbMaxIndex);
		}
	}
	ASSERT(false);
	return 1;
}

//七小对牌
bool CGameLogicOther::IsQiXiaoDui(const BYTE cbCardIndex[MAX_INDEX], BYTE cbMaxCardIndex, const tagWeaveItem WeaveItem[], const BYTE cbWeaveCount, BYTE HaoZiCard)
{
	//组合判断
	if (cbWeaveCount!=0) return false;
	//单牌数目
	if (GetCardCount(cbCardIndex, cbMaxCardIndex) != 14) return false;
	//临时数据
	BYTE cbMaxIndex = cbMaxCardIndex < MAX_INDEX ? cbMaxCardIndex : MAX_INDEX;
	BYTE cbCardIndexTemp[MAX_INDEX];
	CopyMemory(cbCardIndexTemp,cbCardIndex,sizeof(cbCardIndexTemp));

	int HaoZiCount = 0;
	if (HaoZiCard)
	{
		HaoZiCount = cbCardIndexTemp[SwitchToCardIndex(HaoZiCard)];
	}
	//计算单牌
	for (BYTE i = 0; i<cbMaxIndex; i++)
	{
		if (HaoZiCard && i == SwitchToCardIndex(HaoZiCard)) continue;

		BYTE cbCardCount=cbCardIndexTemp[i];
		//单牌统计
		if (HaoZiCard)
		{ 
			if ((cbCardCount == 1 || cbCardCount == 3))
			{
				HaoZiCount--;
			}
			if (HaoZiCount < 0)
			{
				return false;
			}
		}
		else
		{
			if (cbCardCount == 1 || cbCardCount == 3) return false;
		}
	}
	return true;
}

//豪华七小对
bool CGameLogicOther::IsHaoHuaQiXiaoDui(const BYTE cbCardIndex[MAX_INDEX], BYTE cbMaxCardIndex, const tagWeaveItem WeaveItem[], const BYTE cbWeaveCount, BYTE HaoZiCard)
{
	if (IsQiXiaoDui(cbCardIndex, cbMaxCardIndex, WeaveItem, cbWeaveCount, HaoZiCard))
	{
		BYTE cbCardIndexTemp[MAX_INDEX];
		CopyMemory(cbCardIndexTemp, cbCardIndex, sizeof(cbCardIndexTemp));
		BYTE cbMaxIndex = cbMaxCardIndex < MAX_INDEX ? cbMaxCardIndex : MAX_INDEX;

		int HaoZiCount = 0;
		if (HaoZiCard)
		{
			HaoZiCount = cbCardIndexTemp[SwitchToCardIndex(HaoZiCard)];
		}

		if (HaoZiCount)
		{
			//计算四张
			int DuiZiCount = 0;
			for (BYTE i = 0; i < cbMaxIndex; i++)
			{
				if (SwitchToCardIndex(HaoZiCard) == i) continue;
				BYTE cbCardCount = cbCardIndexTemp[i];
				if (cbCardCount >= 3) return true;
				if (cbCardCount == 2) DuiZiCount++;
			}

			if (HaoZiCount == 4 && DuiZiCount >= 4) return true;
			if (HaoZiCount == 3 && DuiZiCount >= 5) return true;
			if (HaoZiCount == 2 && DuiZiCount == 6) return true;
		}
		else
		{
			//计算四张
			for (BYTE i = 0; i < cbMaxIndex; i++)
			{
				BYTE cbCardCount = cbCardIndexTemp[i];
				if (cbCardCount == 4) return true;
			}
		}
		return false;

	}
	return false;
}

//是否碰碰胡
bool CGameLogicOther::IsPengPeng(const BYTE cbCardIndex[MAX_INDEX], BYTE cbMaxCardIndex, const tagWeaveItem WeaveItem[], const BYTE cbItemCount)
{
	for (BYTE i = 0; i < cbItemCount; i++)
	{
		if (WeaveItem[i].cbWeaveKind != WIK_PENG)
		{
			return false;
		}
	}
	BYTE cbMaxIndex = cbMaxCardIndex < MAX_INDEX ? cbMaxCardIndex : MAX_INDEX;
	BYTE cbCardCounts = GetCardCount(cbCardIndex, cbMaxIndex);
	BYTE DanCount = 0;
	BYTE DuiZiCount = 0;
	for (BYTE i = 0; i < cbMaxIndex; i++)
	{
		if (cbCardIndex[i] == 3)
		{
			DuiZiCount++;
		}
		if (cbCardIndex[i] == 2)
		{
			DanCount++;
		}
	}
	switch (cbCardCounts)
	{
	case 2:
		if (DanCount == 1)
			return true;
	case 5:
		if (DuiZiCount == 1 && DanCount == 1)
			return true;
	case 8:
		if (DuiZiCount == 2 && DanCount == 1)
			return true;
	case 11:
		if (DuiZiCount == 3 && DanCount == 1)
			return true;
	case 14:
		if (DuiZiCount == 4 && DanCount == 1)
			return true;
	default:
		return false;
	}
	return false;
}

//清一色牌
bool CGameLogicOther::IsQingYiSe(const BYTE cbCardIndex[MAX_INDEX], BYTE cbMaxCardIndex, const tagWeaveItem WeaveItem[], const BYTE cbItemCount, BYTE HaoZiCard)
{
	//胡牌判断
	BYTE cbCardColor = 0xFF;
	BYTE cbMaxIndex = cbMaxCardIndex < MAX_INDEX ? cbMaxCardIndex : MAX_INDEX;

	//校验
	if ((GetCardCount(cbCardIndex, cbMaxIndex) - 2) / 3 + cbItemCount != 4) return false;

	for (BYTE i = 0; i < cbMaxIndex; i++)
	{
		if (HaoZiCard && i == SwitchToCardIndex(HaoZiCard)) continue;
		if (cbCardIndex[i] != 0 )
		{
			//花色判断
			if (cbCardColor != 0xFF)
				return false;
			//设置花色
			cbCardColor = (SwitchToCardData(i, cbMaxIndex)&MASK_COLOR);
			//设置索引
			i = (i / 9 + 1) * 9 - 1;
			
		}
	}
	//组合判断
	for (BYTE i = 0; i < cbItemCount; i++)
	{
		BYTE cbCenterCard = WeaveItem[i].cbCenterCard;
		if (HaoZiCard && cbCenterCard == HaoZiCard) continue;
		if ((cbCenterCard&MASK_COLOR) != cbCardColor)	return false;
	}
	return true;
}

//十三幺
bool CGameLogicOther::IsShiSanYao(const BYTE cbCardIndex[MAX_INDEX], BYTE cbMaxCardIndex, const tagWeaveItem WeaveItem[], const BYTE cbItemCount, BYTE HaoZiCard)
{

	//胡牌判断
	BYTE cbMaxIndex = cbMaxCardIndex < MAX_INDEX ? cbMaxCardIndex : MAX_INDEX;

	//校验
	if ((GetCardCount(cbCardIndex, cbMaxIndex) != 14)) return false;
	int duiziCount = 0;

	for (BYTE i = 0; i < cbMaxIndex; i++)
	{
		if (HaoZiCard && i == SwitchToCardIndex(HaoZiCard)) continue;
		if (cbCardIndex[i] != 0 && (i<27 && i % 9 != 0 && i % 9 != 8))
		{
			return false;
		}

		if (cbCardIndex[i] > 2)
		{
			return false;
		}

		if (cbCardIndex[i] == 2)
		{
			duiziCount++;
			if (duiziCount >= 2)
			{
				return false;
			}
		}
		
	}

	if (duiziCount != 1)
	{
		return false;
	}

	return true;
}


//一条龙
bool CGameLogicOther::IsYiTiaoLong(const BYTE cbCardIndex[MAX_INDEX], BYTE cbMaxCardIndex, const tagWeaveItem WeaveItem[], const BYTE cbItemCount, BYTE HaoZiCard)
{
	//胡牌判断
	BYTE maxIndex = (cbMaxCardIndex < MAX_INDEX) ? cbMaxCardIndex : MAX_INDEX;
	bool flag = false;

	//校验
	if (GetCardCount(cbCardIndex, maxIndex) < 11) return false;

	if (HaoZiCard)
	{
		int HaoZiCount = 0;
		int WanCount = 0;
		int TiaoCount = 0;
		int TongCount = 0;
		int StartPoint[3] = { -1, -1, -1 };
		HaoZiCount = cbCardIndex[SwitchToCardIndex(HaoZiCard)];
		for (int i = 0; i < 27; i++)
		{
			if (cbCardIndex[i] > 0)
			{
				if (i == SwitchToCardIndex(HaoZiCard)) continue;
				else if (GetCardColor(SwitchToCardData(i, maxIndex)) == 0)
				{
					WanCount += cbCardIndex[i];
				}
				else if (GetCardColor(SwitchToCardData(i, maxIndex)) == 1)
				{
					TiaoCount += cbCardIndex[i];
				}
				else if (GetCardColor(SwitchToCardData(i, maxIndex)) == 2)
				{
					TongCount += cbCardIndex[i];
				}
			}
		}

		if (WanCount + HaoZiCount >= 9) StartPoint[0] = 0;
		if (TiaoCount + HaoZiCount >= 9) StartPoint[1] = 9;
		if (TongCount + HaoZiCount >= 9) StartPoint[2] = 18;

		for (int i = 0; i < 3; i++)
		{
			int startIndex = StartPoint[i];
			if (startIndex >= 0)
			{
				int HaoZiCountTemp = HaoZiCount;
				BYTE cbCardIndexTemp[MAX_INDEX] = { 0 };
				CopyMemory(cbCardIndexTemp, cbCardIndex, sizeof(cbCardIndexTemp));
				cbCardIndexTemp[SwitchToCardIndex(HaoZiCard)] = 0;
				bool TempFlag = false;
				for (int m = startIndex; m < startIndex + 9; m++)
				{
					if (cbCardIndexTemp[m] == 0)
					{
						if (HaoZiCountTemp)
						{
							HaoZiCountTemp--;
						}
						else
						{
							TempFlag = true;
							break;
							//return false;
						}
					}
					else
					{
						cbCardIndexTemp[m]--;
					}
				}
				if (TempFlag)continue;
				//配置组合
				tagAnalyseItem AnalyseItem;
				ZeroMemory(&AnalyseItem, sizeof(AnalyseItem));
				BYTE cbWeaveCount = 0;
				if (FindZuHe(cbCardIndexTemp, cbMaxCardIndex, HaoZiCard, HaoZiCountTemp, AnalyseItem, cbWeaveCount))
				{
					return true;
				}
				else
				{
					continue;
					//return false;
				}
			}
		}
		return false;
	}

	for (BYTE i = 0; i < 27; i = i + 9)
	{

		if (cbCardIndex[i] != 0)
		{
			int m = i;
			for (int k = m + 1; k < m + 9; k++)
			{
				if (cbCardIndex[k] == 0)
				{
					break;
				}
				if (k == m + 8)
				{
					BYTE cbCardIndexTemp[MAX_INDEX] = { 0 };
					CopyMemory(cbCardIndexTemp, cbCardIndex, sizeof(cbCardIndexTemp));
					for (int j = m; j < m + 9; j++)
					{
						cbCardIndexTemp[j]--;
					}
					if (GetCardCount(cbCardIndexTemp, cbMaxCardIndex) == 5)
					{
						for (int a = 0; a < cbMaxCardIndex; a++)
						{
							if (a < 27 && a % 9 < 7 && cbCardIndexTemp[a] >= 1 && cbCardIndexTemp[a + 1] >= 1 && cbCardIndexTemp[a + 2] >= 1)
							{
								if (cbCardIndexTemp[a + 3] > 0 && (a + 3) % 9 >(a + 2) % 9)
								{
									if (cbCardIndexTemp[a + 3] == 2 || cbCardIndexTemp[a] == 2)
									{
										flag = true;
										break;
									}
								}
								else
								{
									cbCardIndexTemp[a] -= 1;
									cbCardIndexTemp[a + 1] -= 1;
									cbCardIndexTemp[a + 2] -= 1;
									break;
								}
							}
							if (cbCardIndexTemp[a] >= 3)
							{
								cbCardIndexTemp[a] -= 3;
								break;
							}
						}
					}
					if (GetCardCount(cbCardIndexTemp, cbMaxCardIndex) == 2)
					{
						for (int a = 0; a < cbMaxCardIndex; a++)
						{
							if (cbCardIndexTemp[a] == 2)
							{
								flag = true; break;
							}
						}
					}

				}
			}
		}
	}
	return flag;
}

//清一色一条龙
bool CGameLogicOther::IsQingYiSeAndYiTiaoLong(const BYTE cbCardIndex[MAX_INDEX], BYTE cbMaxCardIndex, const tagWeaveItem WeaveItem[], const BYTE cbItemCount, BYTE HaoZiCard)
{
	if (IsYiTiaoLong(cbCardIndex, cbMaxCardIndex, WeaveItem, cbItemCount, HaoZiCard) && IsQingYiSe(cbCardIndex, cbMaxCardIndex, WeaveItem, cbItemCount, HaoZiCard))
	{
		return true;
	}
	return false;
}

//关联牌扫描
void CGameLogicOther::IsCanChangCardAndCount(const BYTE cbCardIndex[MAX_INDEX], BYTE cbMaxCoutIndex, BYTE Fanhui[MAX_INDEX])
{
	ZeroMemory(Fanhui, MAX_INDEX);
	BYTE cbMaxIndex = cbMaxCoutIndex < MAX_INDEX ? cbMaxCoutIndex : MAX_INDEX;

	for (int i = 0; i < cbMaxIndex; i++)
	{
		if (cbCardIndex[i] != 0)
		{
			if (i < 27)
			{
				if ((i % 9) > 2 && (i % 9) < 7)
				{
					for (int j = i - 2; j <= i + 2; j++)
					{
						Fanhui[j] = 1;
					}
				}
				else if ((i % 9) <= 2)
				{
					BYTE GaoWei = i / 9;
					for (int j = 9 * GaoWei; j <= i + 2; j++)
					{
						Fanhui[j] = 1;
					}
				}
				else
				{
					for (int j = i - 2; j < (1 + i / 9) * 9; j++)
					{
						Fanhui[j] = 1;
					}
				}
			}
			else
			{
				Fanhui[i] = 1;
			}
		}
		else if (i >= 27)
		{
			Fanhui[i] = 1;
		}
	}
}

//////////////////////////////////////////////////////////////////////////
