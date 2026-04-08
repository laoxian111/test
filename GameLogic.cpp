#include "StdAfx.h"
#include "GameLogic.h"
#include "math.h"
#include "TableFrameSink.h"
#include "fstream"
//////////////////////////////////////////////////////////////////////////

//静态变量
//扑克数据,一脚癞油的基础数据
const BYTE CGameLogic::m_cbCardDataArray[MAX_REPERTORY_MJ] =
{
	0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09,						//万子
	0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09,						//万子
	0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09,						//万子
	0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07, 0x08, 0x09,						//万子
	0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19,						//索子
	0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19,						//索子
	0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19,						//索子
	0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17, 0x18, 0x19,						//索子
	0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29,						//同子
	0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29,						//同子
	0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29,						//同子
	0x21, 0x22, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29,						//同子
	0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37,									//字牌	（东南西北中发白）
	0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37,									//字牌
	0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37,									//字牌
	0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37,									//字牌
};
//////////////////////////////////////////////////////////////////////////

//构造函数
CGameLogic::CGameLogic(CTableFrameSink* pTableFramSink)
{
	m_pTableFramSinkCxz = pTableFramSink;
}

//析构函数
CGameLogic::~CGameLogic()
{
}

//混乱扑克
BYTE CGameLogic::RandCardData(BYTE cbCardData[], BYTE cbMaxCardCount, int tableID)
{
	BYTE cbCardDataTemp[MAX_REPERTORY_MJ];
	BYTE cbMaxCount = cbMaxCardCount < MAX_REPERTORY_MJ ? cbMaxCardCount : MAX_REPERTORY_MJ;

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

	BYTE cbSafeCount = min(cbMaxCardCount, MAX_REPERTORY_MJ);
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

//删除扑克
bool CGameLogic::RemoveCard(BYTE cbCardIndex[MAX_INDEX], BYTE cbRemoveCard)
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
bool CGameLogic::RemoveCard(BYTE cbCardIndex[MAX_INDEX], const BYTE cbRemoveCard[], BYTE cbRemoveCount)
{
	//删除扑克
	for (BYTE i = 0; i<cbRemoveCount; i++)
	{
		//效验扑克
		ASSERT(IsValidCard(cbRemoveCard[i]));
		ASSERT(cbCardIndex[SwitchToCardIndex(cbRemoveCard[i])]>0);

		//删除扑克
		BYTE cbRemoveIndex = SwitchToCardIndex(cbRemoveCard[i]);
		if (cbCardIndex[cbRemoveIndex] == 0)
		{
			//错误断言
			ASSERT(FALSE);

			//还原删除
			for (BYTE j = 0; j<i; j++)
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
bool CGameLogic::RemoveCard(BYTE cbCardData[], BYTE cbCardCount, const BYTE cbRemoveCard[], BYTE cbRemoveCount)
{
	//检验数据
	ASSERT(cbCardCount <= 14);
	ASSERT(cbRemoveCount <= cbCardCount);

	//定义变量
	BYTE cbDeleteCount = 0, cbTempCardData[14];
	if (cbCardCount>CountArray(cbTempCardData))
		return false;
	CopyMemory(cbTempCardData, cbCardData, cbCardCount*sizeof(cbCardData[0]));

	//置零扑克
	for (BYTE i = 0; i<cbRemoveCount; i++)
	{
		for (BYTE j = 0; j<cbCardCount; j++)
		{
			if (cbRemoveCard[i] == cbTempCardData[j])
			{
				cbDeleteCount++;
				cbTempCardData[j] = 0;
				break;
			}
		}
	}

	//成功判断
	if (cbDeleteCount != cbRemoveCount)
	{
		ASSERT(FALSE);
		return false;
	}

	//清理扑克
	BYTE cbCardPos = 0;
	for (BYTE i = 0; i<cbCardCount; i++)
	{
		if (cbTempCardData[i] != 0)
			cbCardData[cbCardPos++] = cbTempCardData[i];
	}

	return true;
}

//有效判断
bool CGameLogic::IsValidCard(BYTE cbCardData)
{
	BYTE cbValue = (cbCardData&MASK_VALUE);
	BYTE cbColor = (cbCardData&MASK_COLOR) >> 4;
	return (((cbValue >= 1) && (cbValue <= 9) && (cbColor <= 2)) || ((cbValue >= 1) && (cbValue <= 7) && (cbColor == 3)));
}


//扑克数目
BYTE CGameLogic::GetCardCount(const BYTE cbCardIndex[MAX_INDEX])
{
	//数目统计
	BYTE cbMaxIndex = MAX_INDEX;
	BYTE cbCardCount = 0;
	for (BYTE i = 0; i< cbMaxIndex; i++)
		cbCardCount += cbCardIndex[i];

	return cbCardCount;
}

//获取组合
BYTE CGameLogic::GetWeaveCard(int cbWeaveKind, BYTE cbCenterCard, BYTE cbCardBuffer[4])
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
BYTE CGameLogic::GetUserActionRank(int cbUserAction)
{
	//胡牌等级
	if (cbUserAction&WIK_CHI_HU) { return 5; }

	if (cbUserAction&WIK_DUO_PAO) { return 4; }
	//杠牌等级
	if (cbUserAction&WIK_MING_GANG) { return 3; }

	//碰牌等级
	if (cbUserAction&WIK_PENG) { return 2; }

	//吃牌等级
	if(cbUserAction&(WIK_RIGHT|WIK_CENTER|WIK_LEFT)) { return 1; }

	return 0;
}

//吃牌判断
/*
int CGameLogic::EstimateEatCard(const BYTE cbCardIndex[MAX_INDEX], BYTE cbCurrentCard, BYTE aJingCardData, BYTE bJiangCardData)
{
	//参数效验
	ASSERT(IsValidCard(cbCurrentCard));
	if (!IsValidCard(cbCurrentCard))
	{
		return WIK_NULL;//返回零值
	}

	//变量定义
	BYTE cbExcursion[3] = { 0, 1, 2 };
	BYTE cbItemKind[3] = { WIK_LEFT, WIK_CENTER, WIK_RIGHT };

	//吃牌判断
	BYTE cbEatKind = 0, cbFirstIndex = 0;
	BYTE cbCurrentIndex = SwitchToCardIndex(cbCurrentCard);
	for (BYTE i = 0; i<CountArray(cbItemKind); i++)
	{
		BYTE cbValueIndex = cbCurrentIndex % 9;
		if ((cbValueIndex >= cbExcursion[i]) && ((cbValueIndex - cbExcursion[i]) <= 6))
		{
			//吃牌判断
			cbFirstIndex = cbCurrentIndex - cbExcursion[i];

			//吃牌不能包含有财神
			//if (m_cbMagicIndex != MAX_INDEX  &&
			//	m_cbMagicIndex >= cbFirstIndex && m_cbMagicIndex <= cbFirstIndex + 2) continue;

			if ((cbCurrentIndex != cbFirstIndex) && (cbCardIndex[cbFirstIndex] == 0))
				continue;
			if ((cbCurrentIndex != (cbFirstIndex + 1)) && (cbCardIndex[cbFirstIndex + 1] == 0))
				continue;
			if ((cbCurrentIndex != (cbFirstIndex + 2)) && (cbCardIndex[cbFirstIndex + 2] == 0))
				continue;

			//设置类型
			cbEatKind |= cbItemKind[i];
		}
	}

	return cbEatKind;
}
*/
int CGameLogic::EstimateEatCard(const BYTE cbCardIndex[MAX_INDEX], BYTE cbCurrentCard, BYTE aJingCardData, BYTE bJiangCardData)
{
	// 参数效验
	ASSERT(IsValidCard(cbCurrentCard));
	if (!IsValidCard(cbCurrentCard))
	{
		return WIK_NULL; // 返回零值
	}

	// 变量定义
	BYTE cbExcursion[3] = { 0, 1, 2 };
	BYTE cbItemKind[3] = { WIK_LEFT, WIK_CENTER, WIK_RIGHT };

	// 吃牌判断
	BYTE cbEatKind = 0, cbFirstIndex = 0;
	BYTE cbCurrentIndex = SwitchToCardIndex(cbCurrentCard);

	// 检查牌类型：风牌(东南西北)、中发白、数字牌
	bool isDragonCard = (cbCurrentIndex >= 31 && cbCurrentIndex <= 33);


	// 检查是否是东南西北字牌（索引27-30）
	bool isWindCard = (cbCurrentIndex >= 27 && cbCurrentIndex <= 30);

	//中发白判断
	if (isDragonCard)
	{
		const BYTE DRAGON_INDEX[3] = { 31, 32, 33 };
		int currentPos = -1;

		// 寻找当前牌在中发白中的位置（使用j作为循环变量，避免与外部i冲突）
		for (int j = 0; j < 3; j++)
		{
			if (DRAGON_INDEX[j] == cbCurrentIndex)
			{
				currentPos = j;
				break;
			}
		}

		if (currentPos != -1)
		{
			switch (currentPos)
			{
			case 0: // 当前牌是"中"(31)
				// 需要"发"(32)和"白"(33)才能吃，属于左吃
				if (cbCardIndex[DRAGON_INDEX[1]] > 0 && cbCardIndex[DRAGON_INDEX[2]] > 0)
				{
					cbEatKind = WIK_LEFT;
				}
				break;

			case 1: // 当前牌是"发"(32)
				// 需要"中"(31)和"白"(33)才能吃，属于中吃
				if (cbCardIndex[DRAGON_INDEX[0]] > 0 && cbCardIndex[DRAGON_INDEX[2]] > 0)
				{
					cbEatKind = WIK_CENTER;
				}
				break;

			case 2: // 当前牌是"白"(33)
				// 需要"中"(31)和"发"(32)才能吃，属于右吃
				if (cbCardIndex[DRAGON_INDEX[0]] > 0 && cbCardIndex[DRAGON_INDEX[1]] > 0)
				{
					cbEatKind = WIK_RIGHT;
				}
				break;
			}
		}
		return cbEatKind; // 中发白判断完成后直接返回，不执行后续逻辑
	}

	for (BYTE i = 0; i < CountArray(cbItemKind); i++)
	{
		BYTE cbValueIndex = cbCurrentIndex % 9;

		// 特殊处理东南西北的吃牌规则
		if (isWindCard)
		{
			// 东南西北的特殊顺子组合
			if (CanEatWindCard(cbCardIndex, cbCurrentIndex, cbExcursion[i]))
			{
				cbEatKind |= cbItemKind[i];
			}
		}
		else
		{
			// 原有的数字牌吃牌逻辑
			if ((cbValueIndex >= cbExcursion[i]) && ((cbValueIndex - cbExcursion[i]) <= 6))
			{
				// 吃牌判断
				cbFirstIndex = cbCurrentIndex - cbExcursion[i];

				// 吃牌不能包含有财神
				// if (m_cbMagicIndex != MAX_INDEX  &&
				//     m_cbMagicIndex >= cbFirstIndex && m_cbMagicIndex <= cbFirstIndex + 2) continue;

				if ((cbCurrentIndex != cbFirstIndex) && (cbCardIndex[cbFirstIndex] == 0))
					continue;
				if ((cbCurrentIndex != (cbFirstIndex + 1)) && (cbCardIndex[cbFirstIndex + 1] == 0))
					continue;
				if ((cbCurrentIndex != (cbFirstIndex + 2)) && (cbCardIndex[cbFirstIndex + 2] == 0))
					continue;

				// 设置类型
				cbEatKind |= cbItemKind[i];
			}
		}
	}

	return cbEatKind;
}
/*
int CGameLogic::EstimateDianPaoEatCard(const BYTE cbCardIndex[MAX_INDEX], BYTE cbCurrentCard)
{
	//参数效验
	ASSERT(IsValidCard(cbCurrentCard));
	if (!IsValidCard(cbCurrentCard))
	{
		return WIK_NULL;//返回零值
	}

	//变量定义
	BYTE cbExcursion[3] = { 0, 1, 2 };
	BYTE cbItemKind[3] = { WIK_LEFT, WIK_CENTER, WIK_RIGHT };

	//吃牌判断
	BYTE cbEatKind = 0, cbFirstIndex = 0;
	BYTE cbCurrentIndex = SwitchToCardIndex(cbCurrentCard);
	for (BYTE i = 0; i<CountArray(cbItemKind); i++)
	{
		BYTE cbValueIndex = cbCurrentIndex % 9;
		if ((cbValueIndex >= cbExcursion[i]) && ((cbValueIndex - cbExcursion[i]) <= 6))
		{
			//吃牌判断
			cbFirstIndex = cbCurrentIndex - cbExcursion[i];

			////吃牌不能包含有财神
			//if (m_cbMagicIndex != MAX_INDEX  &&
			//	m_cbMagicIndex >= cbFirstIndex && m_cbMagicIndex <= cbFirstIndex + 2) continue;

			if ((cbCurrentIndex != cbFirstIndex) && (cbCardIndex[cbFirstIndex] == 0))
				continue;
			if ((cbCurrentIndex != (cbFirstIndex + 1)) && (cbCardIndex[cbFirstIndex + 1] == 0))
				continue;
			if ((cbCurrentIndex != (cbFirstIndex + 2)) && (cbCardIndex[cbFirstIndex + 2] == 0))
				continue;

			//设置类型
			cbEatKind |= cbItemKind[i];
		}


	}

	return cbEatKind;
}
*/

/*
int CGameLogic::EstimateDianPaoEatCard(const BYTE cbCardIndex[MAX_INDEX], BYTE cbCurrentCard)
{
	// 参数效验
	ASSERT(IsValidCard(cbCurrentCard));
	if (!IsValidCard(cbCurrentCard))
	{
		return WIK_NULL; // 返回零值
	}

	// 变量定义
	BYTE cbExcursion[3] = { 0, 1, 2 };
	BYTE cbItemKind[3] = { WIK_LEFT, WIK_CENTER, WIK_RIGHT };

	// 吃牌判断
	BYTE cbEatKind = 0, cbFirstIndex = 0;
	BYTE cbCurrentIndex = SwitchToCardIndex(cbCurrentCard);

	// 检查是否是东南西北字牌（索引27-30）
	bool isWindCard = (cbCurrentIndex >= 27 && cbCurrentIndex <= 30);

	for (BYTE i = 0; i < CountArray(cbItemKind); i++)
	{
		BYTE cbValueIndex = cbCurrentIndex % 9;

		// 特殊处理东南西北的吃牌规则
		if (isWindCard)
		{
			// 东南西北的特殊顺子组合
			if (CanEatWindCard(cbCardIndex, cbCurrentIndex, cbExcursion[i]))
			{
				cbEatKind |= cbItemKind[i];
			}
		}
		else
		{
			// 原有的数字牌吃牌逻辑
			if ((cbValueIndex >= cbExcursion[i]) && ((cbValueIndex - cbExcursion[i]) <= 6))
			{
				// 吃牌判断
				cbFirstIndex = cbCurrentIndex - cbExcursion[i];

				// 吃牌不能包含有财神
				// if (m_cbMagicIndex != MAX_INDEX  &&
				//     m_cbMagicIndex >= cbFirstIndex && m_cbMagicIndex <= cbFirstIndex + 2) continue;

				if ((cbCurrentIndex != cbFirstIndex) && (cbCardIndex[cbFirstIndex] == 0))
					continue;
				if ((cbCurrentIndex != (cbFirstIndex + 1)) && (cbCardIndex[cbFirstIndex + 1] == 0))
					continue;
				if ((cbCurrentIndex != (cbFirstIndex + 2)) && (cbCardIndex[cbFirstIndex + 2] == 0))
					continue;

				// 设置类型
				cbEatKind |= cbItemKind[i];
			}
		}
	}

	return cbEatKind;
}
*/
int CGameLogic::EstimateDianPaoEatCard(const BYTE cbCardIndex[MAX_INDEX], BYTE cbCurrentCard)
{
	// 参数效验
	ASSERT(IsValidCard(cbCurrentCard));
	if (!IsValidCard(cbCurrentCard))
	{
		return WIK_NULL; // 返回零值
	}

	// 变量定义
	BYTE cbExcursion[3] = { 0, 1, 2 };
	BYTE cbItemKind[3] = { WIK_LEFT, WIK_CENTER, WIK_RIGHT };

	// 吃牌判断
	BYTE cbEatKind = 0, cbFirstIndex = 0;
	BYTE cbCurrentIndex = SwitchToCardIndex(cbCurrentCard);

	// 检查牌类型：风牌(东南西北)、中发白、数字牌
	bool isDragonCard = (cbCurrentIndex >= 31 && cbCurrentIndex <= 33);


	// 检查是否是东南西北字牌（索引27-30）
	bool isWindCard = (cbCurrentIndex >= 27 && cbCurrentIndex <= 30);

	//中发白判断
	if (isDragonCard)
	{
		const BYTE DRAGON_INDEX[3] = { 31, 32, 33 };
		int currentPos = -1;

		// 寻找当前牌在中发白中的位置（使用j作为循环变量，避免与外部i冲突）
		for (int j = 0; j < 3; j++)
		{
			if (DRAGON_INDEX[j] == cbCurrentIndex)
			{
				currentPos = j;
				break;
			}
		}

		if (currentPos != -1)
		{
			switch (currentPos)
			{
			case 0: // 当前牌是"中"(31)
				// 需要"发"(32)和"白"(33)才能吃，属于左吃
				if (cbCardIndex[DRAGON_INDEX[1]] > 0 && cbCardIndex[DRAGON_INDEX[2]] > 0)
				{
					cbEatKind = WIK_LEFT;
				}
				break;

			case 1: // 当前牌是"发"(32)
				// 需要"中"(31)和"白"(33)才能吃，属于中吃
				if (cbCardIndex[DRAGON_INDEX[0]] > 0 && cbCardIndex[DRAGON_INDEX[2]] > 0)
				{
					cbEatKind = WIK_CENTER;
				}
				break;

			case 2: // 当前牌是"白"(33)
				// 需要"中"(31)和"发"(32)才能吃，属于右吃
				if (cbCardIndex[DRAGON_INDEX[0]] > 0 && cbCardIndex[DRAGON_INDEX[1]] > 0)
				{
					cbEatKind = WIK_RIGHT;
				}
				break;
			}
		}
		return cbEatKind; // 中发白判断完成后直接返回，不执行后续逻辑
	}

	for (BYTE i = 0; i < CountArray(cbItemKind); i++)
	{
		BYTE cbValueIndex = cbCurrentIndex % 9;

		// 特殊处理东南西北的吃牌规则
		if (isWindCard)
		{
			// 东南西北的特殊顺子组合
			if (CanEatWindCard(cbCardIndex, cbCurrentIndex, cbExcursion[i]))
			{
				cbEatKind |= cbItemKind[i];
			}
		}
		else
		{
			// 原有的数字牌吃牌逻辑
			if ((cbValueIndex >= cbExcursion[i]) && ((cbValueIndex - cbExcursion[i]) <= 6))
			{
				// 吃牌判断
				cbFirstIndex = cbCurrentIndex - cbExcursion[i];

				// 吃牌不能包含有财神
				// if (m_cbMagicIndex != MAX_INDEX  &&
				//     m_cbMagicIndex >= cbFirstIndex && m_cbMagicIndex <= cbFirstIndex + 2) continue;

				if ((cbCurrentIndex != cbFirstIndex) && (cbCardIndex[cbFirstIndex] == 0))
					continue;
				if ((cbCurrentIndex != (cbFirstIndex + 1)) && (cbCardIndex[cbFirstIndex + 1] == 0))
					continue;
				if ((cbCurrentIndex != (cbFirstIndex + 2)) && (cbCardIndex[cbFirstIndex + 2] == 0))
					continue;

				// 设置类型
				cbEatKind |= cbItemKind[i];
			}
		}
	}

	return cbEatKind;
}


bool CGameLogic::CanEatWindCard(const BYTE cbCardIndex[MAX_INDEX], BYTE cbCurrentIndex, BYTE cbExcursion)
{
	// 东南西北的索引：东=27, 南=28, 西=29, 北=30
	static const BYTE WIND_INDEX[4] = { 27, 28, 29, 30 };

	BYTE cbCurrentWindIndex = cbCurrentIndex - 27; // 转换为0-3的索引

	// 定义东南西北的特殊顺子组合
	static const BYTE WIND_COMBINATIONS[4][3] = {
			{ 0, 1, 2 }, // 东南西 (东=0,南=1,西=2)
			{ 1, 2, 3 }, // 南西北 (南=1,西=2,北=3)
			{ 2, 3, 0 }, // 西北东 (西=2,北=3,东=0)
			{ 3, 0, 1 }  // 北东西 (北=3,东=0,南=1)
	};

	// 检查每种顺子组合
	for (int combo = 0; combo < 4; combo++)
	{
		// 找到当前牌在组合中的位置
		int pos = -1;
		for (int j = 0; j < 3; j++)
		{
			if (WIND_COMBINATIONS[combo][j] == cbCurrentWindIndex)
			{
				pos = j;
				break;
			}
		}

		if (pos == -1) continue; // 当前牌不在此组合中

		// 根据偏移量确定吃牌类型
		if (cbExcursion == pos) // 偏移量匹配当前位置
		{
			// 检查手牌是否包含组合中的其他两张牌
			bool canEat = true;
			for (int j = 0; j < 3; j++)
			{
				if (j != pos) // 跳过当前打出的牌
				{
					BYTE requiredIndex = WIND_INDEX[WIND_COMBINATIONS[combo][j]];
					if (cbCardIndex[requiredIndex] == 0)
					{
						canEat = false;
						break;
					}
				}
			}

			if (canEat)
			{
				return true;
			}
		}
	}

	return false;
}

//碰牌判断
int CGameLogic::EstimatePengCard(const BYTE cbCardIndex[MAX_INDEX], BYTE cbCurrentCard, BYTE aJingCardData, BYTE bJiangCardData)
{
	//参数效验
	ASSERT(IsValidCard(cbCurrentCard));

	//碰牌判断
	return (cbCardIndex[SwitchToCardIndex(cbCurrentCard)] >= 2) ? WIK_PENG : WIK_NULL;
}

//杠牌判断
int CGameLogic::EstimateGangCard(const BYTE cbCardIndex[MAX_INDEX], BYTE cbCurrentCard, BYTE aJingCardData, BYTE bJiangCardData)
{
	//参数效验
	ASSERT(IsValidCard(cbCurrentCard));

	BYTE index = SwitchToCardIndex(cbCurrentCard);
	BYTE zhi = cbCardIndex[index];
	//杠牌判断
	return (zhi == 3) ? WIK_MING_GANG : WIK_NULL;
}
//碰牌判断
int CGameLogic::EstimateDianPaoPengCard(const BYTE cbCardIndex[MAX_INDEX], BYTE cbCurrentCard)
{
	//参数效验
	ASSERT(IsValidCard(cbCurrentCard));

	//碰牌判断
	return (cbCardIndex[SwitchToCardIndex(cbCurrentCard)] >= 2) ? WIK_PENG : WIK_NULL;
}

//杠牌判断
int CGameLogic::EstimateDianPaoGangCard(const BYTE cbCardIndex[MAX_INDEX], BYTE cbCurrentCard)
{
	//参数效验
	ASSERT(IsValidCard(cbCurrentCard));

	BYTE index = SwitchToCardIndex(cbCurrentCard);
	BYTE zhi = cbCardIndex[index];
	//杠牌判断
	return (zhi == 3) ? WIK_MING_GANG : WIK_NULL;
}

//杠牌分析
int CGameLogic::AnalyseGangCard(const BYTE cbCardIndex[MAX_INDEX], const tagWeaveItem WeaveItem[], BYTE cbWeaveCount, tagGangCardResult & GangCardResult, BYTE bProvideCard, BYTE GuoGang[MAX_COUNT])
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
			BYTE cbCardData = SwitchToCardData(i);
			cbActionMask |= WIK_AN_GANG;
			GangCardResult.cbCardData[GangCardResult.cbCardCount++] = cbCardData;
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


//特殊杠牌分析
int CGameLogic::AnalyseGangCardEx(const BYTE cbCardIndex[MAX_INDEX], const tagWeaveItem WeaveItem[], BYTE cbWeaveCount, tagGangCardResult & GangCardResult, BYTE bProvideCard, BYTE GuoGang[MAX_COUNT])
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
			BYTE cbCardData = SwitchToCardData(i);
			cbActionMask |= WIK_AN_GANG;
			GangCardResult.cbCardData[GangCardResult.cbCardCount++] = cbCardData;
		}
	}

	//组合杠牌
	for (BYTE i = 0; i < cbWeaveCount; i++)
	{
		if (WeaveItem[i].cbWeaveKind == WIK_PENG)
		{
			if (cbCardIndex[SwitchToCardIndex(WeaveItem[i].cbCenterCard)] == 1)
			{
				cbActionMask |= WIK_BU_GANG;
				GangCardResult.cbCardData[GangCardResult.cbCardCount++] = WeaveItem[i].cbCenterCard | 0x40;
			}
		}
	}

	return cbActionMask;
}



int CGameLogic::AnalyseDianPaoChiHuCard(BYTE m_isZiChengShun, const BYTE cbCardIndex[MAX_INDEX], const tagWeaveItem WeaveItem[], BYTE cbWeaveCount, BYTE cbCurrentCard, int &ChiHuRight, bool IsTing)
{
	//变量定义
	int cbChiHuKind = WIK_NULL;
	CAnalyseItemArray AnalyseItemArray;
	//设置变量
	AnalyseItemArray.RemoveAll();

	//构造扑克
	BYTE cbCardIndexTemp[MAX_INDEX];
	CopyMemory(cbCardIndexTemp, cbCardIndex, sizeof(cbCardIndexTemp));
	if (cbCurrentCard != 0)
	{
		cbCardIndexTemp[SwitchToCardIndex(cbCurrentCard)]++;
	}

	/*BYTE cbCardCount = GetCardCount(cbCardIndexTemp);*/


	//是否十三烂
	if (IsDianPaoShiSanLan(cbCardIndexTemp, WeaveItem, cbWeaveCount))
	{
		ChiHuRight |= CHR_SHISAN_LAN;
		if (IsDianPaoQiXingShiSanLan(cbCardIndexTemp, WeaveItem, cbWeaveCount))//是否七星十三烂
		{
			ChiHuRight |= CHR_QIXING;
			return WIK_ZI_MO;
		}
		else
		{
			//ChiHuRight = CHR_SHISAN_LAN;
			return WIK_ZI_MO;
		}
	}
	if (IsDianPaoQiXiaoDui(cbCardIndexTemp, WeaveItem, cbWeaveCount))
	{
		ChiHuRight |= CHR_XIAO_QI_DUI;
		if (IsDianPaoZiYiSe(cbCardIndexTemp, WeaveItem, cbWeaveCount))
		{
			ChiHuRight |= CHR_ZI_YISE;
		}
		else if (IsDianPaoQingYiSe(cbCardIndexTemp, WeaveItem, cbWeaveCount))
		{
			ChiHuRight |= CHR_QING_YISE;
		}
		else if (IsDianPaoHunYiSe(cbCardIndexTemp, WeaveItem, cbWeaveCount))
		{
			ChiHuRight |= CHR_HUN_YISE;
		}
		if (IsDianPaoQiXing(cbCardIndexTemp, WeaveItem, cbWeaveCount))
			ChiHuRight |= CHR_QIXING;

		int Temp = IsGUIYI(cbCardIndexTemp, WeaveItem, cbWeaveCount);
		if (Temp)
		{
			if (Temp == 1)
			{
				ChiHuRight |= CHR_SIGUIYI;
			}
			if (Temp == 2)
			{
				ChiHuRight |= CHR_BAGUIYI;
			}
			if (Temp >2)
			{
				ChiHuRight |= CHR_SHIERGUIYI;
			}
		}

		return WIK_ZI_MO;
	}
	if (IsDianPaoPengPeng(cbCardIndexTemp, WeaveItem, cbWeaveCount))
	{
		ChiHuRight |= CHR_DA_QI_DUI;
		if (IsDianPaoZiYiSe(cbCardIndexTemp, WeaveItem, cbWeaveCount))
		{
			ChiHuRight |= CHR_ZI_YISE;
		}
		else if (IsDianPaoQingYiSe(cbCardIndexTemp, WeaveItem, cbWeaveCount))
		{
			ChiHuRight |= CHR_QING_YISE;
		}
		else if (IsDianPaoHunYiSe(cbCardIndexTemp, WeaveItem, cbWeaveCount))
		{
			ChiHuRight |= CHR_HUN_YISE;
		}
		return WIK_ZI_MO;
	}
	if (/*IsTing&&*/IsDianPaoZiYiSe(cbCardIndexTemp, WeaveItem, cbWeaveCount))			//假胡规则修改
	{
		ChiHuRight |= CHR_JIA_HU;
		ChiHuRight |= CHR_ZI_YISE;

		int Temp = IsGUIYI(cbCardIndexTemp, WeaveItem, cbWeaveCount);
		if (Temp)
		{
			if (Temp == 1){ ChiHuRight |= CHR_SIGUIYI; }
			if (Temp == 2){ ChiHuRight |= CHR_BAGUIYI; }
			if (Temp >2){ ChiHuRight |= CHR_SHIERGUIYI; }
		}

		AnalyseCard(m_isZiChengShun,cbCardIndexTemp, WeaveItem, cbWeaveCount, AnalyseItemArray);
		if (AnalyseItemArray.GetCount() > 0)
		{
			ChiHuRight = CHR_ZHEN_HU;
			ChiHuRight |= CHR_ZI_YISE;

			if (Temp)
			{
				if (Temp == 1){ ChiHuRight |= CHR_SIGUIYI; }
				if (Temp == 2){ ChiHuRight |= CHR_BAGUIYI; }
				if (Temp >2){ ChiHuRight |= CHR_SHIERGUIYI; }
			}

			if (IsDianPaoQiXiaoDui(cbCardIndexTemp, WeaveItem, cbWeaveCount))
			{
				ChiHuRight |= CHR_XIAO_QI_DUI;
			}
		}
		if (IsDianPaoQiXing(cbCardIndexTemp, WeaveItem, cbWeaveCount))
			ChiHuRight |= CHR_QIXING;
		return WIK_ZI_MO;
	}
	if (/*IsTing&&*/IsDianPaoQingYiSe(cbCardIndexTemp, WeaveItem, cbWeaveCount))		//假胡规则修改
	{
		ChiHuRight |= CHR_JIA_HU;
		ChiHuRight |= CHR_QING_YISE;

		int Temp = IsGUIYI(cbCardIndexTemp, WeaveItem, cbWeaveCount);
		if (Temp)
		{
			if (Temp == 1){ChiHuRight |= CHR_SIGUIYI;}
			if (Temp == 2){ChiHuRight |= CHR_BAGUIYI;}
			if (Temp >2){ChiHuRight |= CHR_SHIERGUIYI;}
		}

		AnalyseCard(m_isZiChengShun, cbCardIndexTemp, WeaveItem, cbWeaveCount, AnalyseItemArray);
		if (AnalyseItemArray.GetCount() > 0)
		{
			ChiHuRight = CHR_ZHEN_HU;
			ChiHuRight |= CHR_QING_YISE;

			if (Temp)
			{
				if (Temp == 1){ ChiHuRight |= CHR_SIGUIYI; }
				if (Temp == 2){ ChiHuRight |= CHR_BAGUIYI; }
				if (Temp >2){ ChiHuRight |= CHR_SHIERGUIYI; }
			}

			if (IsDianPaoQiXiaoDui(cbCardIndexTemp, WeaveItem, cbWeaveCount))
			{
				ChiHuRight |= CHR_XIAO_QI_DUI;
			}
		}
		return WIK_ZI_MO;
	}
	bool isKanHu = false;
	AnalyseCard(m_isZiChengShun, cbCardIndexTemp, WeaveItem, cbWeaveCount, AnalyseItemArray);
	if (AnalyseItemArray.GetCount() > 0)
	{
		if (IsDianPaoZiYiSe(cbCardIndexTemp, WeaveItem, cbWeaveCount))
		{
			ChiHuRight |= CHR_ZI_YISE;
		}
		else if (IsDianPaoQingYiSe(cbCardIndexTemp, WeaveItem, cbWeaveCount))
		{
			ChiHuRight |= CHR_QING_YISE;
		}
		else if (IsDianPaoHunYiSe(cbCardIndexTemp, WeaveItem, cbWeaveCount))
		{
			ChiHuRight |= CHR_HUN_YISE;
		}
		if (IsDianPaoQiXing(cbCardIndexTemp, WeaveItem, cbWeaveCount))
			ChiHuRight |= CHR_QIXING;
		ChiHuRight |= CHR_PING_HU;

		int Temp = IsGUIYI(cbCardIndexTemp, WeaveItem, cbWeaveCount);
		if (Temp)
		{
			if (Temp == 1)
			{
				ChiHuRight &= ~CHR_PING_HU;
				ChiHuRight = CHR_SIGUIYI;
			}
			if (Temp == 2)
			{
				ChiHuRight &= ~CHR_PING_HU;
				ChiHuRight = CHR_BAGUIYI;
			}
			if (Temp >2)
			{
				ChiHuRight &= ~CHR_PING_HU;
				ChiHuRight = CHR_SHIERGUIYI;
			}
		}

		return WIK_ZI_MO;
	}
	return WIK_NULL;
}

int CGameLogic::AnalyseChiHuCard(const BYTE cbCardIndex[MAX_INDEX], const tagWeaveItem WeaveItem[], BYTE cbWeaveCount, BYTE cbCurrentCard, int &ChiHuRight, BYTE aJingCardData, BYTE bJiangCardData, bool &JingDiao, bool IsZiMo, bool TingNum)
{
	if (!IsZiMo)
	{
		TingNum = false;
	}

	JingDiao = false;
	//变量定义
	int cbChiHuKind = WIK_NULL;
	CAnalyseItemArray AnalyseItemArray;
	//设置变量
	AnalyseItemArray.RemoveAll();

	//构造扑克
	BYTE cbCardIndexTemp[MAX_INDEX];
	CopyMemory(cbCardIndexTemp, cbCardIndex, sizeof(cbCardIndexTemp));
	if (cbCurrentCard != 0)
	{
		cbCardIndexTemp[SwitchToCardIndex(cbCurrentCard)]++;
	}

	int JingNum = cbCardIndexTemp[SwitchToCardIndex(aJingCardData)] + cbCardIndexTemp[SwitchToCardIndex(bJiangCardData)];

	BYTE TempCard = cbCurrentCard;//打过来的这张牌不能当万能牌使用
	if (TempCard == aJingCardData || TempCard == bJiangCardData)
	{
		JingNum--;
	}
	
	//是否十三烂
	if (IsShiSanLan(cbCardIndexTemp, WeaveItem, cbWeaveCount, aJingCardData, bJiangCardData,TempCard))
	{
		ChiHuRight |= CHR_SHISAN_LAN;
		if (IsQiXingShiSanLan(cbCardIndexTemp, WeaveItem, cbWeaveCount, aJingCardData, bJiangCardData, TempCard))//是否七星十三烂
		{
			ChiHuRight |= CHR_QIXING;
			return WIK_ZI_MO;
		}
		else
		{
			//ChiHuRight = CHR_SHISAN_LAN;
			return WIK_ZI_MO;
		}
	}
	if (IsPengPeng(cbCardIndexTemp, WeaveItem, cbWeaveCount, aJingCardData, bJiangCardData, ChiHuRight, JingDiao, TempCard,IsZiMo))
	{
		ChiHuRight |= CHR_DA_QI_DUI;
		if (IsZiYiSe(cbCardIndexTemp, WeaveItem, cbWeaveCount, aJingCardData, bJiangCardData))
		{
			ChiHuRight |= CHR_ZI_YISE;
		}
		else if (IsQingYiSe(cbCardIndexTemp, WeaveItem, cbWeaveCount, aJingCardData, bJiangCardData))
		{
			ChiHuRight |= CHR_QING_YISE;
		}
		else if (IsHunYiSe(cbCardIndexTemp, WeaveItem, cbWeaveCount, aJingCardData, bJiangCardData))
		{
			ChiHuRight |= CHR_HUN_YISE;
		}
		return WIK_ZI_MO;
	}
	if (IsQiXiaoDui(cbCardIndexTemp, WeaveItem, cbWeaveCount, aJingCardData, bJiangCardData, ChiHuRight, JingDiao, TempCard, IsZiMo))
	{
		ChiHuRight |= CHR_XIAO_QI_DUI;
		if (IsQingYiSe(cbCardIndexTemp, WeaveItem, cbWeaveCount, aJingCardData, bJiangCardData))
		{
			ChiHuRight |= CHR_QING_YISE;
		}
		else if (IsZiYiSe(cbCardIndexTemp, WeaveItem, cbWeaveCount, aJingCardData, bJiangCardData))
		{
			ChiHuRight |= CHR_ZI_YISE;
		}
		else if (IsHunYiSe(cbCardIndexTemp, WeaveItem, cbWeaveCount, aJingCardData, bJiangCardData))
		{
			ChiHuRight |= CHR_HUN_YISE;
		}

		return WIK_ZI_MO;
	}

	bool isKanHu = false;
	//AnalyseJingCard(cbCardIndexTemp, aJingCardData, bJiangCardData, WeaveItem, cbWeaveCount, AnalyseItemArray, ChiHuRight, TempCard);
	//平胡不能接万能牌
	//AnalyseCard(cbCardIndexTemp, WeaveItem, cbWeaveCount, AnalyseItemArray);
	/*
	if (AnalyseItemArray.GetCount() > 0)
	{
		if (IsZiYiSe(cbCardIndexTemp, WeaveItem, cbWeaveCount, aJingCardData, bJiangCardData))
		{
			ChiHuRight |= CHR_ZI_YISE;
		}
		else if (IsQingYiSe(cbCardIndexTemp, WeaveItem, cbWeaveCount, aJingCardData, bJiangCardData))
		{
			ChiHuRight |= CHR_QING_YISE;
		}
		else if (IsHunYiSe(cbCardIndexTemp, WeaveItem, cbWeaveCount, aJingCardData, bJiangCardData))
		{
			ChiHuRight |= CHR_HUN_YISE;
		}
		ChiHuRight |= CHR_PING_HU;
		JingDiao = false;
		ChiHuRight |= CHR_WU_JING;

		////精吊 精还原 无精============================================
		//tagAnalyseItem* pData = AnalyseItemArray.GetData();
		//int JingNum = cbCardIndex[SwitchToCardIndex(aJingCardData)] + cbCardIndex[SwitchToCardIndex(bJiangCardData)];
		//if (JingNum)
		//{
		//	//平胡精牌不能做万能牌
		//	for (size_t i = 0; i < 4; i++)
		//	{
		//		if ((pData->cbCardData[i][0] == pData->cbCardData[i][1]) && (pData->cbCardData[i][1] == pData->cbCardData[i][2])) continue;
		//		if ((pData->cbCardData[i][0] + 1 == pData->cbCardData[i][1]) && (pData->cbCardData[i][1] + 1 == pData->cbCardData[i][2])) continue;
		//		JingNum--;
		//	}
		//	if (JingNum == 1)
		//	{
		//		ChiHuRight |= CHR_JING_DIAO;
		//		JingDiao = true;
		//		if (pData->cbCardEye == aJingCardData || pData->cbCardEye == bJiangCardData)
		//		{
		//			ChiHuRight |= CHR_JING_HUANYUAN;
		//		}
		//	}
		//}
		//else
		//{
		//	JingDiao = false;
		//	ChiHuRight |= CHR_WU_JING;
		//}
		////================================================

		return WIK_ZI_MO;
	}
	*/
	if (IsZiYiSe(cbCardIndexTemp, WeaveItem, cbWeaveCount, aJingCardData, bJiangCardData))
	{
		ChiHuRight |= CHR_ZI_YISE;
	}
	else if (IsQingYiSe(cbCardIndexTemp, WeaveItem, cbWeaveCount, aJingCardData, bJiangCardData))
	{
		ChiHuRight |= CHR_QING_YISE;
	}
	else if (IsHunYiSe(cbCardIndexTemp, WeaveItem, cbWeaveCount, aJingCardData, bJiangCardData))
	{
		ChiHuRight |= CHR_HUN_YISE;
	}
	//AnalyseJingCard(cbCardIndexTemp, aJingCardData, bJiangCardData, WeaveItem, cbWeaveCount, AnalyseItemArray, ChiHuRight, TempCard, IsZiMo, JingDiao,TingNum);
	//if (ChiHuRight & (CHR_ZI_YISE | CHR_QING_YISE | CHR_HUN_YISE) || JingDiao) //平胡有精不能胡但是 平胡清一色字一色混一色有精或者平胡精吊成型就能胡了
	if (JingNum)	//平胡有精能胡
	{
		AnalyseJingCard(cbCardIndexTemp, aJingCardData, bJiangCardData, WeaveItem, cbWeaveCount, AnalyseItemArray, ChiHuRight, TempCard, IsZiMo, JingDiao, TingNum);
		if (AnalyseItemArray.GetCount() > 0)
		{
			ChiHuRight |= CHR_PING_HU;
			return WIK_ZI_MO;
		}
		else
		{
			JingDiao = false;
			return WIK_NULL;
		}
	}
	else
	{
		if (!JingNum)
		{
			//AnalyseCard(m_isZiChengShun, cbCardIndexTemp, WeaveItem, cbWeaveCount, AnalyseItemArray);
			if (AnalyseItemArray.GetCount() > 0)
			{
				ChiHuRight |= CHR_PING_HU;
				ChiHuRight |= CHR_WU_JING;
				return WIK_ZI_MO;
			}
		}
		else
		{
			return WIK_NULL;
		}
	}

	/*if (ChiHuRight & (CHR_ZI_YISE | CHR_QING_YISE | CHR_HUN_YISE))
	{
		AnalyseJingCard(cbCardIndexTemp, aJingCardData, bJiangCardData, WeaveItem, cbWeaveCount, AnalyseItemArray, ChiHuRight, TempCard, IsZiMo, JingDiao);
		if (AnalyseItemArray.GetCount() > 0)
		{
			ChiHuRight |= CHR_PING_HU;
			return WIK_ZI_MO;
		}
	}
	else
	{
		if (!JingNum)
		{
			AnalyseCard(cbCardIndexTemp, WeaveItem, cbWeaveCount, AnalyseItemArray);
			if (AnalyseItemArray.GetCount() > 0)
			{
				ChiHuRight |= CHR_PING_HU;
				return WIK_ZI_MO;
			}
		}
		else
		{
			return WIK_NULL;
		}
	}*/
	
	return WIK_NULL;
}

//听牌分析,
bool CGameLogic::AnalyseTingCard(BYTE m_isZiChengShun, const BYTE cbCardIndex[MAX_INDEX], const tagWeaveItem WeaveItem[], BYTE cbWeaveCount, BYTE *m_cbTingPaiData, BYTE *m_cbTingPaiData_Send, int &ChiHuRight, BYTE Gametype, BYTE aJingCardData, BYTE bJiangCardData, bool &JingDiao, bool IsZiMo, bool TingNum)
{
	BYTE cbMaxIndex = MAX_INDEX;

	//复制数据
	BYTE cbCardIndexTemp[MAX_INDEX];
	CopyMemory(cbCardIndexTemp, cbCardIndex, sizeof(cbCardIndexTemp));
	BYTE cbCardCounts = GetCardCount(cbCardIndexTemp);
	if (cbCardCounts > 1 && (cbCardCounts - 1) % 3 != 0)
	{
		ASSERT(false);
		return false;
	}
	bool IsHu = false;
	//if (Gametype == 0)
	//{
		/*for (BYTE i = 0; i < cbMaxIndex; i++)
		{
			BYTE cbCurrentCard = SwitchToCardData(i);
			if (AnalyseChiHuCard(cbCardIndexTemp, WeaveItem, cbWeaveCount, cbCurrentCard, ChiHuRight, aJingCardData, bJiangCardData, JingDiao, true, TingNum))
			{
				m_cbTingPaiData[i] = 1;
				IsHu = true;
			}
			else
			{
				m_cbTingPaiData[i] = 0;
			}
		}*/
		//if (IsZiMo)
		//{
			/*for (BYTE i = 0; i < cbMaxIndex; i++)
			{
				BYTE cbCurrentCard = SwitchToCardData(i);
				if (AnalyseChiHuCard(cbCardIndexTemp, WeaveItem, cbWeaveCount, cbCurrentCard, ChiHuRight, aJingCardData, bJiangCardData, JingDiao, false, TingNum))
				{
					m_cbTingPaiData[i] = 1;	
					IsHu = true;
				}
				else
				{
					m_cbTingPaiData[i] = 0;
				}
			}*/
		//}
		/*else
		{
			for (BYTE i = 0; i < cbMaxIndex; i++)
			{	
				BYTE cbCurrentCard = SwitchToCardData(i);
				if (AnalyseChiHuCard(cbCardIndexTemp, WeaveItem, cbWeaveCount, cbCurrentCard, ChiHuRight, aJingCardData, bJiangCardData, JingDiao, false, TingNum))
				{
					m_cbTingPaiData[i] = 1;
					IsHu = true;
				}
				else
				{
					m_cbTingPaiData[i] = 0;
				}
			}
		}*/

		
		//BYTE m_cbTingPai_Send_Temp[MAX_INDEX] = { 0 };
		////这个是给前端的 点炮和自摸的都算上去
		//for (BYTE i = 0; i < cbMaxIndex; i++)
		//{
		//	BYTE cbCurrentCard = SwitchToCardData(i);
		//	if (AnalyseChiHuCard(cbCardIndexTemp, WeaveItem, cbWeaveCount, cbCurrentCard, ChiHuRight, aJingCardData, bJiangCardData, JingDiao, true, TingNum))
		//	{
		//		m_cbTingPaiData_Send[i] = 1;
		//		IsHu = true;
		//	}
		//	else
		//	{
		//		m_cbTingPaiData_Send[i] = 0;
		//	}

		//	if (AnalyseChiHuCard(cbCardIndexTemp, WeaveItem, cbWeaveCount, cbCurrentCard, ChiHuRight, aJingCardData, bJiangCardData, JingDiao, false, TingNum))
		//	{
		//		m_cbTingPai_Send_Temp[i] = 1;
		//		IsHu = true;
		//	}
		//	else
		//	{
		//		m_cbTingPai_Send_Temp[i] = 0;
		//	}

		//	for (size_t i = 0; i < MAX_INDEX; i++)
		//	{
		//		if (m_cbTingPai_Send_Temp[i]==1)
		//			m_cbTingPaiData_Send[i] = 1;
		//	}
		//}

	//}
	//else
	//{
	for (BYTE i = 0; i < cbMaxIndex; i++)
	{
		BYTE cbCurrentCard = SwitchToCardData(i);
		if (AnalyseDianPaoChiHuCard(m_isZiChengShun,cbCardIndexTemp, WeaveItem, cbWeaveCount, cbCurrentCard, ChiHuRight))
		{
			m_cbTingPaiData[i] = 1;
			m_cbTingPaiData_Send[i] = 1;
			IsHu = true;
		}
		else
		{
			m_cbTingPaiData[i] = 0;
			m_cbTingPaiData_Send[i] = 0;
		}
	}
	//}
	return IsHu;
}

//扑克转换 将牌数据转换为索引
BYTE CGameLogic::SwitchToCardData(BYTE cbCardIndex)
{
	ASSERT(cbCardIndex<MAX_INDEX);
	return ((cbCardIndex / 9) << 4) | (cbCardIndex % 9 + 1);
}

//扑克转换 将索引转换为牌数据
BYTE CGameLogic::SwitchToCardIndex(BYTE cbCardData)
{
	ASSERT(IsValidCard(cbCardData));
	return ((cbCardData&MASK_COLOR) >> 4) * 9 + (cbCardData&MASK_VALUE) - 1;
}

//扑克转换
BYTE CGameLogic::SwitchToCardData(const BYTE cbCardIndex[MAX_INDEX], BYTE cbCardData[MAX_COUNT])
{
	//转换扑克
	BYTE cbMaxIndex = MAX_INDEX;
	BYTE cbPosition = 0;
	for (BYTE i = 0; i < cbMaxIndex; i++)
	{
		if (cbCardIndex[i] != 0)
		{
			for (BYTE j = 0; j < cbCardIndex[i]; j++)
			{
				ASSERT(cbPosition < cbMaxIndex);
				cbCardData[cbPosition++] = SwitchToCardData(i);
			}
		}
	}
	return cbPosition;
}

//扑克转换
BYTE CGameLogic::SwitchToCardIndex(const BYTE cbCardData[], BYTE cbCardCount, BYTE cbCardIndex[MAX_INDEX])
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
bool CGameLogic::AnalyseJingCard(const BYTE cbCardIndex[MAX_INDEX], BYTE aJingCardData, BYTE bJiangCardData, const tagWeaveItem WeaveItem[], BYTE cbWeaveCount, CAnalyseItemArray & AnalyseItemArray, int& chr, BYTE TempCard, bool IsZiMo, bool &JingDiao,bool TingNum)
{

	//计算数目
	BYTE cbMaxIndex = MAX_INDEX;
	BYTE cbCardCounts = GetCardCount(cbCardIndex);

	//效验数目
	if ((cbCardCounts<2) || (cbCardCounts>MAX_COUNT) || ((cbCardCounts - 2) % 3 != 0))
		return false;

	//确定耗子数目
	int HaoZiCount = 0;

	if (aJingCardData)
		HaoZiCount = cbCardIndex[SwitchToCardIndex(aJingCardData)];
	if (bJiangCardData)
		HaoZiCount += cbCardIndex[SwitchToCardIndex(bJiangCardData)];

	if (TempCard == aJingCardData || TempCard == bJiangCardData)//新加的一段代码
	{
		HaoZiCount--;
	}

	bool IsZuhe = false;
	//变量定义
	BYTE cbKindItemCount = 0;
	tagKindItem KindItem[27 * 2 + 7 + 14];
	ZeroMemory(KindItem, sizeof(KindItem));
	//需求判断
	BYTE cbLessKindItem = (cbCardCounts - 2) / 3;
	//单吊判断
	if (cbLessKindItem == 0)
	{
		//牌眼判断
		for (BYTE i = 0; i < cbMaxIndex; i++)
		{
			if (cbCardIndex[i] == 2 || (cbCardIndex[i] == 1 && HaoZiCount ==1))
			{
				if (HaoZiCount /*&& IsZiMo*/ || (chr & (CHR_ZI_YISE | CHR_QING_YISE | CHR_HUN_YISE)))
				{
					if (IsZiMo)
					{
						chr |= CHR_JING_DIAO;
						JingDiao = true;
						IsZuhe = true;
						if (cbCardIndex[i] == 2 && HaoZiCount > 0)
						{
							chr |= CHR_JING_HUANYUAN;
						}
					}
					else
					{
						chr |= CHR_PING_HU;
						IsZuhe = true;
					}
				}
				
				if (IsZuhe)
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
					AnalyseItem.cbCardEye = SwitchToCardData(i);
					//插入结果
					AnalyseItemArray.Add(AnalyseItem);

					return true;
				}
				
			}
		}
		return false;
	}
	//拆分分析，用户手上的临时牌变量
	BYTE cbMagicCardIndex[MAX_INDEX];
	CopyMemory(cbMagicCardIndex, cbCardIndex, sizeof(cbMagicCardIndex));
	if (cbCardCounts >= 3)
	{
		tagAnalyseItem AnalyseItem;
		ZeroMemory(&AnalyseItem, sizeof(AnalyseItem));
		if (aJingCardData)
			cbMagicCardIndex[SwitchToCardIndex(aJingCardData)] = 0;
		if (bJiangCardData)
			cbMagicCardIndex[SwitchToCardIndex(bJiangCardData)] = 0;
		if (TempCard == aJingCardData)
		{
			cbMagicCardIndex[SwitchToCardIndex(aJingCardData)]++;
		}
		if (TempCard == bJiangCardData)
		{
			cbMagicCardIndex[SwitchToCardIndex(bJiangCardData)]++;
		}
		bool result = false;
		result = FindZuHe(cbMagicCardIndex, aJingCardData, bJiangCardData, cbMaxIndex, aJingCardData, HaoZiCount, AnalyseItem, cbWeaveCount, chr, IsZiMo, JingDiao);
		if (result)
		{
			AnalyseItemArray.Add(AnalyseItem);
			return true;
		}
		return false;
	}
	return (AnalyseItemArray.GetCount() > 0);
}



//递归算法
bool CGameLogic::FindZuHe(BYTE cbCardData[MAX_INDEX], BYTE aJingCardData, BYTE bJiangCardData, BYTE cbMaxCardIndex, BYTE HaoZiCard, BYTE  HaoZiCount, tagAnalyseItem & AnalyseItem, BYTE  &cbWeaveCount, int& chr, bool IsZiMo, bool& JingDiao)
{
	BYTE cbMaxIndex = cbMaxCardIndex < MAX_INDEX ? cbMaxCardIndex : MAX_INDEX;
	//变量定义
	BYTE cbKindItemCount = 0;
	tagKindItem KindItem[27 * 2 + 7 + 14];
	ZeroMemory(KindItem, sizeof(KindItem));


	BYTE cbCardCounts = GetCardCount(cbCardData);
	BYTE cbLessKindItem = (cbCardCounts + HaoZiCount - 2) / 3;
	if (cbCardCounts>14) return false;
	//没有数据
	if (cbCardCounts == 0 || HaoZiCount > cbCardCounts)
	{
		AnalyseItem.cbCardEye = HaoZiCard;
		return true;
	}

	//总共剩下两个数据
	if (cbCardCounts + HaoZiCount == 2)
	{
		for (BYTE i = 0; i < cbMaxIndex; i++)
		{
			if (cbCardData[i] == 2 || (cbCardData[i] == 1 && HaoZiCount == 1))
			{
				if (HaoZiCount/*&&IsZiMo*/ || (chr & (CHR_ZI_YISE | CHR_QING_YISE | CHR_HUN_YISE)))
				{
					if (IsZiMo)
					{
						chr |= CHR_JING_DIAO;
						JingDiao = true;
					
						//变量定义;
						//AnalyseItem.cbCardEye = SwitchToCardData(i);

						if (SwitchToCardData(i) == aJingCardData || SwitchToCardData(i) == bJiangCardData)
						{
							chr |= CHR_JING_HUANYUAN;
						}
					}
					else
					{
						chr |= CHR_PING_HU;
					}
					//return true;
				}

				//变量定义;
				AnalyseItem.cbCardEye = SwitchToCardData(i);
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
			KindItem[cbKindItemCount].cbCenterCard = SwitchToCardData(i);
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
						KindItem[cbKindItemCount].cbCenterCard = SwitchToCardData(i);
						CopyMemory(KindItem[cbKindItemCount].cbValidIndex, cbValidIndex, sizeof(cbValidIndex));
						cbKindItemCount++;

					}
					else break;
				}
			}
		}
		if (i == 31 && (cbCardData[i] + cbCardData[i + 1] + cbCardData[i + 2] >= 3))
		{
			int nMagicCountTemp = 0;
			BYTE cbValidIndex[3];
			BYTE cbIndex[3] = { cbCardData[i], cbCardData[i + 1], cbCardData[i + 2] };
			while (nMagicCountTemp + cbIndex[0] + cbIndex[1] + cbIndex[2] >= 3)
			{
				for (BYTE j = 0; j < CountArray(cbIndex); j++)
				{
					if (cbIndex[j] > 0)
					{
						cbIndex[j]--;
						if (j == 0)
							cbValidIndex[j] = i + 0;
						else if (j == 1)
							cbValidIndex[j] = i + 1;
						else if (j == 2)
							cbValidIndex[j] = i + 2;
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
					KindItem[cbKindItemCount].cbWeaveKind = WIK_ESP;
					KindItem[cbKindItemCount].cbCenterCard = SwitchToCardData(i);
					CopyMemory(KindItem[cbKindItemCount].cbValidIndex, cbValidIndex, sizeof(cbValidIndex));
					cbKindItemCount++;
				}
				else break;
			}
		}
		//东南西
		if (i == 27 && (cbCardData[i] + cbCardData[i + 1] + cbCardData[i + 2] >= 3))
		{
			int nMagicCountTemp = 0;
			BYTE cbValidIndex[3];
			BYTE cbIndex[3] = { cbCardData[i], cbCardData[i + 1], cbCardData[i + 2] };
			while (nMagicCountTemp + cbIndex[0] + cbIndex[1] + cbIndex[2] >= 3)
			{
				for (BYTE j = 0; j < CountArray(cbIndex); j++)
				{
					if (cbIndex[j] > 0)
					{
						cbIndex[j]--;
						if (j == 0)
							cbValidIndex[j] = i + 0;
						else if (j == 1)
							cbValidIndex[j] = i + 1;
						else if (j == 2)
							cbValidIndex[j] = i + 2;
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
					KindItem[cbKindItemCount].cbWeaveKind = WIK_ESP;
					KindItem[cbKindItemCount].cbCenterCard = SwitchToCardData(i);
					CopyMemory(KindItem[cbKindItemCount].cbValidIndex, cbValidIndex, sizeof(cbValidIndex));
					cbKindItemCount++;
				}
				else break;
			}
		}
		//东南北
		if (i == 27 && (cbCardData[i] + cbCardData[i + 1] + cbCardData[i + 3] >= 3))
		{
			int nMagicCountTemp = 0;
			BYTE cbValidIndex[3];
			BYTE cbIndex[3] = { cbCardData[i], cbCardData[i + 1], cbCardData[i + 3] };
			while (nMagicCountTemp + cbIndex[0] + cbIndex[1] + cbIndex[2] >= 3)
			{
				for (BYTE j = 0; j < CountArray(cbIndex); j++)
				{
					if (cbIndex[j] > 0)
					{
						cbIndex[j]--;
						if (j == 0)
							cbValidIndex[j] = i + 0;
						else if (j == 1)
							cbValidIndex[j] = i + 1;
						else if (j == 2)
							cbValidIndex[j] = i + 3;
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
					KindItem[cbKindItemCount].cbCardIndex[2] = i + 3;
					KindItem[cbKindItemCount].cbWeaveKind = WIK_ESP;
					KindItem[cbKindItemCount].cbCenterCard = SwitchToCardData(i);
					CopyMemory(KindItem[cbKindItemCount].cbValidIndex, cbValidIndex, sizeof(cbValidIndex));
					cbKindItemCount++;
				}
				else break;
			}
		}
		//东西北
		if (i == 27 && (cbCardData[i] + cbCardData[i + 2] + cbCardData[i + 3] >= 3))
		{
			int nMagicCountTemp = 0;
			BYTE cbValidIndex[3];
			BYTE cbIndex[3] = { cbCardData[i], cbCardData[i + 2], cbCardData[i + 3] };
			while (nMagicCountTemp + cbIndex[0] + cbIndex[1] + cbIndex[2] >= 3)
			{
				for (BYTE j = 0; j < CountArray(cbIndex); j++)
				{
					if (cbIndex[j] > 0)
					{
						cbIndex[j]--;
						if (j == 0)
							cbValidIndex[j] = i + 0;
						else if (j == 1)
							cbValidIndex[j] = i + 2;
						else if (j == 2)
							cbValidIndex[j] = i + 3;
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
					KindItem[cbKindItemCount].cbCardIndex[1] = i + 2;
					KindItem[cbKindItemCount].cbCardIndex[2] = i + 3;
					KindItem[cbKindItemCount].cbWeaveKind = WIK_ESP;
					KindItem[cbKindItemCount].cbCenterCard = SwitchToCardData(i);
					CopyMemory(KindItem[cbKindItemCount].cbValidIndex, cbValidIndex, sizeof(cbValidIndex));
					cbKindItemCount++;
				}
				else break;
			}
		}
		//南西北
		if (i == 28 && (cbCardData[i] + cbCardData[i + 1] + cbCardData[i + 2] >= 3))
		{
			int nMagicCountTemp = 0;
			BYTE cbValidIndex[3];
			BYTE cbIndex[3] = { cbCardData[i], cbCardData[i + 1], cbCardData[i + 2] };
			while (nMagicCountTemp + cbIndex[0] + cbIndex[1] + cbIndex[2] >= 3)
			{
				for (BYTE j = 0; j < CountArray(cbIndex); j++)
				{
					if (cbIndex[j] > 0)
					{
						cbIndex[j]--;
						if (j == 0)
							cbValidIndex[j] = i + 0;
						else if (j == 1)
							cbValidIndex[j] = i + 1;
						else if (j == 2)
							cbValidIndex[j] = i + 2;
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
					KindItem[cbKindItemCount].cbWeaveKind = WIK_ESP;
					KindItem[cbKindItemCount].cbCenterCard = SwitchToCardData(i);
					CopyMemory(KindItem[cbKindItemCount].cbValidIndex, cbValidIndex, sizeof(cbValidIndex));
					cbKindItemCount++;
				}
				else break;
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
				KindItem[cbKindItemCount].cbCenterCard = SwitchToCardData(i);
				KindItem[cbKindItemCount].cbValidIndex[0] = i;
				KindItem[cbKindItemCount].cbValidIndex[1] = i;
				KindItem[cbKindItemCount].cbValidIndex[2] = SwitchToCardIndex(HaoZiCard);
				cbKindItemCount++;
			}

			//连牌判断
			if ((i < (27 - 2)) && ((i % 9) < 7))
			{
				if (cbCardData[i] == 0 && cbCardData[i + 1] && cbCardData[i + 2])
				{
					cbKindItemCount = SetKindItemCount(KindItem, cbKindItemCount, WIK_LEFT, i, cbMaxIndex, HaoZiCard, 0);
				}

				if (cbCardData[i] && cbCardData[i + 1] == 0 && cbCardData[i + 2])
				{
					cbKindItemCount = SetKindItemCount(KindItem, cbKindItemCount, WIK_LEFT, i, cbMaxIndex, HaoZiCard, 1);
				}

				if (cbCardData[i] && cbCardData[i + 1] && cbCardData[i + 2] == 0 && i % 9 == 0)
				{
					cbKindItemCount = SetKindItemCount(KindItem, cbKindItemCount, WIK_LEFT, i, cbMaxIndex, HaoZiCard, 2);
				}
			}
			//中发白
			if (i == 31 && cbCardData[i] == 0 && cbCardData[i + 1] && cbCardData[i + 2])
			{
				cbKindItemCount = SetKindItemCount(KindItem, cbKindItemCount, WIK_ESP, i, cbMaxIndex, HaoZiCard, 0);
			}
			//中发白
			if (i == 31 && cbCardData[i] && cbCardData[i + 1] == 0 && cbCardData[i + 2])
			{
				cbKindItemCount = SetKindItemCount(KindItem, cbKindItemCount, WIK_ESP, i, cbMaxIndex, HaoZiCard, 1);
			}
			//中发白
			if (i == 31 && cbCardData[i] && cbCardData[i + 1] && cbCardData[i + 2] == 0)
			{
				cbKindItemCount = SetKindItemCount(KindItem, cbKindItemCount, WIK_ESP, i, cbMaxIndex, HaoZiCard, 2);
			}
			//东南西
			if (i == 27 && cbCardData[i] == 0 && cbCardData[i + 1] && cbCardData[i + 2])
			{
				cbKindItemCount = SetKindItemCount(KindItem, cbKindItemCount, WIK_ESP, i, cbMaxIndex, HaoZiCard, 0);
			}
			//东南西
			if (i == 27 && cbCardData[i] && cbCardData[i + 1] == 0 && cbCardData[i + 2])
			{
				cbKindItemCount = SetKindItemCount(KindItem, cbKindItemCount, WIK_ESP, i, cbMaxIndex, HaoZiCard, 1);
			}
			//东南西
			if (i == 27 && cbCardData[i] && cbCardData[i + 1] && cbCardData[i + 2] == 0)
			{
				cbKindItemCount = SetKindItemCount(KindItem, cbKindItemCount, WIK_ESP, i, cbMaxIndex, HaoZiCard, 2);
			}
			//南西北
			if (i == 28 && cbCardData[i] == 0 && cbCardData[i + 1] && cbCardData[i + 2])
			{
				cbKindItemCount = SetKindItemCount(KindItem, cbKindItemCount, WIK_ESP, i, cbMaxIndex, HaoZiCard, 0);
			}
			//南西北
			if (i == 28 && cbCardData[i] && cbCardData[i + 1] == 0 && cbCardData[i + 2])
			{
				cbKindItemCount = SetKindItemCount(KindItem, cbKindItemCount, WIK_ESP, i, cbMaxIndex, HaoZiCard, 1);
			}
			//南西北
			if (i == 28 && cbCardData[i] && cbCardData[i + 1] && cbCardData[i + 2] == 0)
			{
				cbKindItemCount = SetKindItemCount(KindItem, cbKindItemCount, WIK_ESP, i, cbMaxIndex, HaoZiCard, 2);
			}
			//东南北
			if (i == 27 && cbCardData[i] == 0 && cbCardData[i + 1] && cbCardData[i + 3])
			{
				KindItem[cbKindItemCount].cbCardIndex[0] = SwitchToCardIndex(HaoZiCard);
				KindItem[cbKindItemCount].cbCardIndex[1] = i + 1;
				KindItem[cbKindItemCount].cbCardIndex[2] = i + 3;
				KindItem[cbKindItemCount].cbWeaveKind = WIK_ESP;
				KindItem[cbKindItemCount].cbCenterCard = SwitchToCardData(i);
				KindItem[cbKindItemCount].cbValidIndex[0] = SwitchToCardIndex(HaoZiCard);
				KindItem[cbKindItemCount].cbValidIndex[1] = i + 1;
				KindItem[cbKindItemCount].cbValidIndex[2] = i + 3;
				cbKindItemCount++;
			}
			//东南北
			if (i == 27 && cbCardData[i] && cbCardData[i + 1] == 0 && cbCardData[i + 3])
			{
				KindItem[cbKindItemCount].cbCardIndex[0] = i;
				KindItem[cbKindItemCount].cbCardIndex[1] = SwitchToCardIndex(HaoZiCard);
				KindItem[cbKindItemCount].cbCardIndex[2] = i + 3;
				KindItem[cbKindItemCount].cbWeaveKind = WIK_ESP;
				KindItem[cbKindItemCount].cbCenterCard = SwitchToCardData(i);
				KindItem[cbKindItemCount].cbValidIndex[0] = i;
				KindItem[cbKindItemCount].cbValidIndex[1] = SwitchToCardIndex(HaoZiCard);
				KindItem[cbKindItemCount].cbValidIndex[2] = i + 3;
				cbKindItemCount++;
			}
			//东南北
			if (i == 27 && cbCardData[i] && cbCardData[i + 1] && cbCardData[i + 3] == 0)
			{
				KindItem[cbKindItemCount].cbCardIndex[0] = i;
				KindItem[cbKindItemCount].cbCardIndex[1] = i + 1;
				KindItem[cbKindItemCount].cbCardIndex[2] = SwitchToCardIndex(HaoZiCard);
				KindItem[cbKindItemCount].cbWeaveKind = WIK_ESP;
				KindItem[cbKindItemCount].cbCenterCard = SwitchToCardData(i);
				KindItem[cbKindItemCount].cbValidIndex[0] = i;
				KindItem[cbKindItemCount].cbValidIndex[1] = i + 1;
				KindItem[cbKindItemCount].cbValidIndex[2] = SwitchToCardIndex(HaoZiCard);
				cbKindItemCount++;
			}
			//东西北
			if (i == 27 && cbCardData[i] == 0 && cbCardData[i + 2] && cbCardData[i + 3])
			{
				KindItem[cbKindItemCount].cbCardIndex[0] = SwitchToCardIndex(HaoZiCard);
				KindItem[cbKindItemCount].cbCardIndex[1] = i + 2;
				KindItem[cbKindItemCount].cbCardIndex[2] = i + 3;
				KindItem[cbKindItemCount].cbWeaveKind = WIK_ESP;
				KindItem[cbKindItemCount].cbCenterCard = SwitchToCardData(i);
				KindItem[cbKindItemCount].cbValidIndex[0] = SwitchToCardIndex(HaoZiCard);
				KindItem[cbKindItemCount].cbValidIndex[1] = i + 2;
				KindItem[cbKindItemCount].cbValidIndex[2] = i + 3;
				cbKindItemCount++;
			}
			//东西北
			if (i == 27 && cbCardData[i] && cbCardData[i + 2] == 0 && cbCardData[i + 3])
			{
				KindItem[cbKindItemCount].cbCardIndex[0] = i;
				KindItem[cbKindItemCount].cbCardIndex[1] = SwitchToCardIndex(HaoZiCard);
				KindItem[cbKindItemCount].cbCardIndex[2] = i + 3;
				KindItem[cbKindItemCount].cbWeaveKind = WIK_ESP;
				KindItem[cbKindItemCount].cbCenterCard = SwitchToCardData(i);
				KindItem[cbKindItemCount].cbValidIndex[0] = i;
				KindItem[cbKindItemCount].cbValidIndex[1] = SwitchToCardIndex(HaoZiCard);
				KindItem[cbKindItemCount].cbValidIndex[2] = i + 3;
				cbKindItemCount++;
			}
			//东西北
			if (i == 27 && cbCardData[i] && cbCardData[i + 2] && cbCardData[i + 3] == 0)
			{
				KindItem[cbKindItemCount].cbCardIndex[0] = i;
				KindItem[cbKindItemCount].cbCardIndex[1] = i + 2;
				KindItem[cbKindItemCount].cbCardIndex[2] = SwitchToCardIndex(HaoZiCard);
				KindItem[cbKindItemCount].cbWeaveKind = WIK_ESP;
				KindItem[cbKindItemCount].cbCenterCard = SwitchToCardData(i);
				KindItem[cbKindItemCount].cbValidIndex[0] = i;
				KindItem[cbKindItemCount].cbValidIndex[1] = i + 2;
				KindItem[cbKindItemCount].cbValidIndex[2] = SwitchToCardIndex(HaoZiCard);
				cbKindItemCount++;
			}
		}
	}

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



			result = FindZuHe(cbMagicCardIndex, aJingCardData, bJiangCardData, cbMaxCardIndex, HaoZiCard, count, AnalyseItem, cbWeaveCount, chr, IsZiMo, JingDiao);
			if (result == true)
			{
				char temp1[10], temp2[10], temp3[10];
				itoa(KindItem[i].cbValidIndex[0], temp1, 10);
				itoa(KindItem[i].cbValidIndex[1], temp2, 10);
				itoa(KindItem[i].cbValidIndex[2], temp3, 10);


				AnalyseItem.cbWeaveKind[cbWeaveCount] = KindItem[i].cbWeaveKind;
				AnalyseItem.cbCenterCard[cbWeaveCount] = KindItem[i].cbCenterCard;
				AnalyseItem.cbCardData[cbWeaveCount][0] = SwitchToCardData(KindItem[i].cbValidIndex[0]);
				AnalyseItem.cbCardData[cbWeaveCount][1] = SwitchToCardData(KindItem[i].cbValidIndex[1]);
				AnalyseItem.cbCardData[cbWeaveCount][2] = SwitchToCardData(KindItem[i].cbValidIndex[2]);
				cbWeaveCount++;
				break;
			}
		}
		return result;
	}
	return false;
}
BYTE CGameLogic::SetKindItemCount(tagKindItem KindItem[], BYTE cbKindItemCount, INT WeaKind, BYTE i, BYTE cbMaxIndex, BYTE HaoZiCard, BYTE bType)
{
	switch (bType)
	{
	case 0:
	{
		KindItem[cbKindItemCount].cbCardIndex[0] = SwitchToCardIndex(HaoZiCard);
		KindItem[cbKindItemCount].cbCardIndex[1] = i + 1;
		KindItem[cbKindItemCount].cbCardIndex[2] = i + 2;
		KindItem[cbKindItemCount].cbWeaveKind = WeaKind;
		KindItem[cbKindItemCount].cbCenterCard = SwitchToCardData(i);
		KindItem[cbKindItemCount].cbValidIndex[0] = SwitchToCardIndex(HaoZiCard);
		KindItem[cbKindItemCount].cbValidIndex[1] = i + 1;
		KindItem[cbKindItemCount].cbValidIndex[2] = i + 2;
		cbKindItemCount++;
		return cbKindItemCount;
	}
	case 1:
	{
		KindItem[cbKindItemCount].cbCardIndex[0] = i;
		KindItem[cbKindItemCount].cbCardIndex[1] = SwitchToCardIndex(HaoZiCard);
		KindItem[cbKindItemCount].cbCardIndex[2] = i + 2;
		KindItem[cbKindItemCount].cbWeaveKind = WeaKind;
		KindItem[cbKindItemCount].cbCenterCard = SwitchToCardData(i);
		KindItem[cbKindItemCount].cbValidIndex[0] = i;
		KindItem[cbKindItemCount].cbValidIndex[1] = SwitchToCardIndex(HaoZiCard);
		KindItem[cbKindItemCount].cbValidIndex[2] = i + 2;
		cbKindItemCount++;
		return cbKindItemCount;
	}
	case 2:
	{
		KindItem[cbKindItemCount].cbCardIndex[0] = i;
		KindItem[cbKindItemCount].cbCardIndex[1] = i + 1;
		KindItem[cbKindItemCount].cbCardIndex[2] = SwitchToCardIndex(HaoZiCard);
		KindItem[cbKindItemCount].cbWeaveKind = WeaKind;
		KindItem[cbKindItemCount].cbCenterCard = SwitchToCardData(i);
		KindItem[cbKindItemCount].cbValidIndex[0] = i;
		KindItem[cbKindItemCount].cbValidIndex[1] = i + 1;
		KindItem[cbKindItemCount].cbValidIndex[2] = SwitchToCardIndex(HaoZiCard);
		cbKindItemCount++;
		return cbKindItemCount;
	}
	default:
		break;
	}
	return cbKindItemCount;
}

//分析扑克
bool CGameLogic::AnalyseCard(BYTE m_isZiChengShun, const BYTE cbCardIndex[MAX_INDEX], const tagWeaveItem WeaveItem[], BYTE cbWeaveCount, CAnalyseItemArray & AnalyseItemArray)
{
	//计算数目
	BYTE cbMaxCount = MAX_INDEX;
	BYTE cbCardCount = GetCardCount(cbCardIndex);

	//效验数目
	if ((cbCardCount<2) || (cbCardCount>MAX_COUNT) || ((cbCardCount - 2) % 3 != 0))
		return false;

	//变量定义
	BYTE cbKindItemCount = 0;
	tagKindItem KindItem[27 * 2 + 7 + 14];
	ZeroMemory(KindItem, sizeof(KindItem));

	//需求判断
	BYTE cbLessKindItem = (cbCardCount - 2) / 3;
	ASSERT((cbLessKindItem + cbWeaveCount) == 4);

	//单吊判断
	if (cbLessKindItem == 0)
	{
		//效验参数
		ASSERT((cbCardCount == 2) && (cbWeaveCount == 4));
		//牌眼判断
		for (BYTE i = 0; i < MAX_INDEX; i++)
		{
			if (cbCardIndex[i] == 2)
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
				AnalyseItem.cbCardEye = SwitchToCardData(i);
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

	if (cbCardCount >= 3)
	{
		for (BYTE i = 0; i < MAX_INDEX; i++)
		{
			//同牌判断
			if (cbMagicCardIndex[i] >= 3)
			{
				ASSERT(cbKindItemCount < CountArray(KindItem));
				KindItem[cbKindItemCount].cbCardIndex[0] = i;
				KindItem[cbKindItemCount].cbCardIndex[1] = i;
				KindItem[cbKindItemCount].cbCardIndex[2] = i;
				KindItem[cbKindItemCount].cbWeaveKind = WIK_PENG;
				KindItem[cbKindItemCount].cbCenterCard = SwitchToCardData(i);
				KindItem[cbKindItemCount].cbValidIndex[0] = i;// cbMagicCardIndex[i] = i;
				KindItem[cbKindItemCount].cbValidIndex[1] = i;// cbMagicCardIndex[i] = i;
				KindItem[cbKindItemCount].cbValidIndex[2] = i;// cbMagicCardIndex[i] = i;
				cbKindItemCount++;
			}
			//连牌判断
			if ((i < (MAX_INDEX1 - 2)) && ((i % 9) < 7))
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
							KindItem[cbKindItemCount].cbCenterCard = SwitchToCardData(i);
							CopyMemory(KindItem[cbKindItemCount].cbValidIndex, cbValidIndex, sizeof(cbValidIndex));
							cbKindItemCount++;
						}
						else break;
					}
				}
			}

			if (!m_isZiChengShun)
			{
				//中发白
				if (i == 31 && (cbMagicCardIndex[i] + cbMagicCardIndex[i + 1] + cbMagicCardIndex[i + 2] >= 3))
				{
					int nMagicCountTemp = 0;
					BYTE cbValidIndex[3];
					BYTE cbIndex[3] = { cbMagicCardIndex[i], cbMagicCardIndex[i + 1], cbMagicCardIndex[i + 2] };
					while (nMagicCountTemp + cbIndex[0] + cbIndex[1] + cbIndex[2] >= 3)
					{
						for (BYTE j = 0; j < CountArray(cbIndex); j++)
						{
							if (cbIndex[j] > 0)
							{
								cbIndex[j]--;
								if (j == 0)
									cbValidIndex[j] = i + 0;
								else if (j == 1)
									cbValidIndex[j] = i + 1;
								else if (j == 2)
									cbValidIndex[j] = i + 2;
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
							KindItem[cbKindItemCount].cbWeaveKind = WIK_ESP;
							KindItem[cbKindItemCount].cbCenterCard = SwitchToCardData(i);
							CopyMemory(KindItem[cbKindItemCount].cbValidIndex, cbValidIndex, sizeof(cbValidIndex));
							cbKindItemCount++;
						}
						else break;
					}
				}

				//东领头 东南西
				if (i == 27 && (cbMagicCardIndex[i] + cbMagicCardIndex[i + 1] + cbMagicCardIndex[i + 2] >= 3))
				{
					int nMagicCountTemp = 0;
					BYTE cbValidIndex[3];
					BYTE cbIndex[3] = { cbMagicCardIndex[i], cbMagicCardIndex[i + 1], cbMagicCardIndex[i + 2] };
					while (nMagicCountTemp + cbIndex[0] + cbIndex[1] + cbIndex[2] >= 3)
					{
						for (BYTE j = 0; j < CountArray(cbIndex); j++)
						{
							if (cbIndex[j] > 0)
							{
								cbIndex[j]--;
								if (j == 0)
									cbValidIndex[j] = i + 0;
								else if (j == 1)
									cbValidIndex[j] = i + 1;
								else if (j == 2)
									cbValidIndex[j] = i + 2;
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
							KindItem[cbKindItemCount].cbWeaveKind = WIK_ESP;
							KindItem[cbKindItemCount].cbCenterCard = SwitchToCardData(i);
							CopyMemory(KindItem[cbKindItemCount].cbValidIndex, cbValidIndex, sizeof(cbValidIndex));
							cbKindItemCount++;
						}
						else break;
					}
				}

				//东领头 东南北
				if (i == 27 && (cbMagicCardIndex[i] + cbMagicCardIndex[i + 1] + cbMagicCardIndex[i + 3] >= 3))
				{
					int nMagicCountTemp = 0;
					BYTE cbValidIndex[3];
					BYTE cbIndex[3] = { cbMagicCardIndex[i], cbMagicCardIndex[i + 1], cbMagicCardIndex[i + 3] };
					while (nMagicCountTemp + cbIndex[0] + cbIndex[1] + cbIndex[2] >= 3)
					{
						for (BYTE j = 0; j < CountArray(cbIndex); j++)
						{
							if (cbIndex[j] > 0)
							{
								cbIndex[j]--;
								if (j == 0)
									cbValidIndex[j] = i + 0;
								else if (j == 1)
									cbValidIndex[j] = i + 1;
								else if (j == 2)
									cbValidIndex[j] = i + 3;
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
							KindItem[cbKindItemCount].cbCardIndex[2] = i + 3;
							KindItem[cbKindItemCount].cbWeaveKind = WIK_ESP;
							KindItem[cbKindItemCount].cbCenterCard = SwitchToCardData(i);
							CopyMemory(KindItem[cbKindItemCount].cbValidIndex, cbValidIndex, sizeof(cbValidIndex));
							cbKindItemCount++;
						}
						else break;
					}
				}

				//东领头 东西北
				if (i == 27 && (cbMagicCardIndex[i] + cbMagicCardIndex[i + 2] + cbMagicCardIndex[i + 3] >= 3))
				{
					int nMagicCountTemp = 0;
					BYTE cbValidIndex[3];
					BYTE cbIndex[3] = { cbMagicCardIndex[i], cbMagicCardIndex[i + 2], cbMagicCardIndex[i + 3] };
					while (nMagicCountTemp + cbIndex[0] + cbIndex[1] + cbIndex[2] >= 3)
					{
						for (BYTE j = 0; j < CountArray(cbIndex); j++)
						{
							if (cbIndex[j] > 0)
							{
								cbIndex[j]--;
								if (j == 0)
									cbValidIndex[j] = i + 0;
								else if (j == 1)
									cbValidIndex[j] = i + 2;
								else if (j == 2)
									cbValidIndex[j] = i + 3;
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
							KindItem[cbKindItemCount].cbCardIndex[1] = i + 2;
							KindItem[cbKindItemCount].cbCardIndex[2] = i + 3;
							KindItem[cbKindItemCount].cbWeaveKind = WIK_ESP;
							KindItem[cbKindItemCount].cbCenterCard = SwitchToCardData(i);
							CopyMemory(KindItem[cbKindItemCount].cbValidIndex, cbValidIndex, sizeof(cbValidIndex));
							cbKindItemCount++;
						}
						else break;
					}
				}
				//南西北
				if (i == 28 && (cbMagicCardIndex[i] + cbMagicCardIndex[i + 1] + cbMagicCardIndex[i + 2] >= 3))
				{
					int nMagicCountTemp = 0;
					BYTE cbValidIndex[3];
					BYTE cbIndex[3] = { cbMagicCardIndex[i], cbMagicCardIndex[i + 1], cbMagicCardIndex[i + 2] };
					while (nMagicCountTemp + cbIndex[0] + cbIndex[1] + cbIndex[2] >= 3)
					{
						for (BYTE j = 0; j < CountArray(cbIndex); j++)
						{
							if (cbIndex[j] > 0)
							{
								cbIndex[j]--;
								if (j == 0)
									cbValidIndex[j] = i + 0;
								else if (j == 1)
									cbValidIndex[j] = i + 1;
								else if (j == 2)
									cbValidIndex[j] = i + 2;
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
							KindItem[cbKindItemCount].cbWeaveKind = WIK_ESP;
							KindItem[cbKindItemCount].cbCenterCard = SwitchToCardData(i);
							CopyMemory(KindItem[cbKindItemCount].cbValidIndex, cbValidIndex, sizeof(cbValidIndex));
							cbKindItemCount++;
						}
						else break;
					}
				}
			}
		}
	}



	//组合分析
	if (cbKindItemCount >= cbLessKindItem)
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
			for (BYTE i = 0; i < cbLessKindItem; i++)
				pKindItem[i] = &KindItem[cbIndex[i]];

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
					cbCardIndexTemp[cbCardIndex]--;
			}

			//胡牌判断
			if (bEnoughCard == true)
			{
				//牌眼判断
				BYTE cbCardEye = 0;
				bool bMagicEye = false;
				for (BYTE i = 0; i < MAX_INDEX; i++)
				{
					if (cbCardIndexTemp[i] == 2)
					{
						cbCardEye = SwitchToCardData(i);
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
						AnalyseItem.cbCardData[cbWeaveCount + i][0] = SwitchToCardData(pKindItem[i]->cbValidIndex[0]);
						AnalyseItem.cbCardData[cbWeaveCount + i][1] = SwitchToCardData(pKindItem[i]->cbValidIndex[1]);
						AnalyseItem.cbCardData[cbWeaveCount + i][2] = SwitchToCardData(pKindItem[i]->cbValidIndex[2]);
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
bool CGameLogic::SortCardList(BYTE cbCardData[MAX_COUNT], BYTE cbCardCount)
{
	//数目过虑
	if (cbCardCount == 0 || cbCardCount>MAX_COUNT) return false;

	//排序操作
	bool bSorted = true;
	BYTE cbSwitchData = 0, cbLast = cbCardCount - 1;
	do
	{
		bSorted = true;
		for (BYTE i = 0; i<cbLast; i++)
		{
			if (cbCardData[i]>cbCardData[i + 1])
			{
				//设置标志
				bSorted = false;

				//扑克数据
				cbSwitchData = cbCardData[i];
				cbCardData[i] = cbCardData[i + 1];
				cbCardData[i + 1] = cbSwitchData;
			}
		}
		cbLast--;
	} while (bSorted == false);

	return true;
}

//编码@yuanjing
WORD CGameLogic::GetValue(BYTE uNum, BYTE uFanShu, WORD PaiZhi)
{
	WORD mcd = PaiZhi | (uFanShu << 6) | (uNum << 13);
	return mcd;
}
//解码
BYTE CGameLogic::DeCodeCard(const WORD cbCardData)
{
	BYTE TempCardData = cbCardData & 0x003F;
	return TempCardData;
}
//解码番数
BYTE CGameLogic::DeCodeFanshu(const WORD cbCardData)
{
	BYTE fanshu = (cbCardData & 0x07C0) >> 6;
	return fanshu;
}

BYTE CGameLogic::GetEndCard(const BYTE cbCardIndex[MAX_INDEX])
{
	BYTE cbMaxIndex = MAX_INDEX;
	for (int i = cbMaxIndex - 1; i >= 0; i--)
	{
		if (cbCardIndex[i] > 0)
		{
			return SwitchToCardData(i);
		}
	}
	ASSERT(false);
	return 1;
}

//七小对牌
bool CGameLogic::IsQiXiaoDui(const BYTE cbCardIndex[MAX_INDEX], const tagWeaveItem WeaveItem[], const BYTE cbWeaveCount, BYTE aJingCardData, BYTE bJiangCardData, int &ChiHuRight, bool &JingDiao, BYTE TempCard, bool IsZiMo)
{
	//组合判断
	if (cbWeaveCount != 0) return false;

	int TempChiHuRight = ChiHuRight;

	int JingNum = cbCardIndex[SwitchToCardIndex(aJingCardData)] + cbCardIndex[SwitchToCardIndex(bJiangCardData)];
	int Temp = 0;
	BYTE cbCardIndexTemp[MAX_INDEX]{0};
	CopyMemory(cbCardIndexTemp, cbCardIndex, MAX_INDEX*sizeof(BYTE));
	if (TempCard == aJingCardData)
	{
		cbCardIndexTemp[SwitchToCardIndex(aJingCardData)] = 1;
		cbCardIndexTemp[SwitchToCardIndex(bJiangCardData)] = 0;
		JingNum--;
	}
	else if (TempCard == bJiangCardData)
	{
		cbCardIndexTemp[SwitchToCardIndex(aJingCardData)] = 0;
		cbCardIndexTemp[SwitchToCardIndex(bJiangCardData)] = 1;
		JingNum--;
	}
	else
	{
		cbCardIndexTemp[SwitchToCardIndex(aJingCardData)] = 0;
		cbCardIndexTemp[SwitchToCardIndex(bJiangCardData)] = 0;
	}
	BYTE bJiang = 0;
	bool ClearJing = false;	//是否消耗精牌
	//计算单牌

	for (size_t i = 0; i < MAX_INDEX; i++)
	{
		if (cbCardIndexTemp[i]>2)
		{
			cbCardIndexTemp[i] -= 2;
		}
	}

	for (BYTE i = 0; i < MAX_INDEX; i++)
	{
		if (cbCardIndexTemp[i] == 1)
		{
			if (JingNum)
			{
				JingNum--;
				ClearJing = true;
				if (IsZiMo)
				{
					ChiHuRight |= CHR_JING_DIAO;
					JingDiao = true;
					bJiang = 1;
					ChiHuRight |= CHR_JING_HUANYUAN;
				}
				
				Temp++;
				continue;
			}
			else
			{
				ChiHuRight = TempChiHuRight;
				return false;
			}
		}
			
		if (cbCardIndexTemp[i] == 3)
		{
			ChiHuRight = TempChiHuRight;
			return false;
		}
			
	}



	if (!JingDiao && !ClearJing)
	{
		ChiHuRight |= CHR_WU_JING;
	}
	return true;
}

//是否碰碰胡
bool CGameLogic::IsPengPeng(const BYTE cbCardIndex[MAX_INDEX], const tagWeaveItem WeaveItem[], const BYTE cbItemCount, BYTE aJingCardData, BYTE bJiangCardData, int &ChiHuRight, bool &JingDiao, BYTE TempCard, bool IsZiMo)
{
	for (BYTE i = 0; i < cbItemCount; i++)
	{
		//if (WeaveItem[i].cbWeaveKind != WIK_PENG)
		if (WeaveItem[i].cbWeaveKind != WIK_PENG &&
			WeaveItem[i].cbWeaveKind != WIK_AN_GANG &&
			WeaveItem[i].cbWeaveKind != WIK_BU_GANG &&
			WeaveItem[i].cbWeaveKind != WIK_MING_GANG)
		{
			return false;
		}
	}
	BYTE cbMaxIndex = MAX_INDEX;
	BYTE cbCardCounts = GetCardCount(cbCardIndex);
	BYTE DanCount = 0;
	BYTE DuiZiCount = 0;
	int TempChiHuRight = ChiHuRight;
	int JingNum = cbCardIndex[SwitchToCardIndex(aJingCardData)] + cbCardIndex[SwitchToCardIndex(bJiangCardData)];
	int Temp = 0;
	BYTE cbCardIndexTemp[MAX_INDEX]{0};
	CopyMemory(cbCardIndexTemp, cbCardIndex, MAX_INDEX*sizeof(BYTE));
	if (TempCard == aJingCardData)
	{
		cbCardIndexTemp[SwitchToCardIndex(aJingCardData)] = 1;
		cbCardIndexTemp[SwitchToCardIndex(bJiangCardData)] = 0;
		JingNum--;
	}
	else if (TempCard == bJiangCardData)
	{
		cbCardIndexTemp[SwitchToCardIndex(aJingCardData)] = 0;
		cbCardIndexTemp[SwitchToCardIndex(bJiangCardData)] = 1;
		JingNum--;
	}
	else
	{
		cbCardIndexTemp[SwitchToCardIndex(aJingCardData)] = 0;
		cbCardIndexTemp[SwitchToCardIndex(bJiangCardData)] = 0;
	}
	BYTE bJiang = 0;
	bool ClearJing = false;	//是否消耗精牌

	for (BYTE i = 0; i < cbMaxIndex; i++)
	{
		if (cbCardIndexTemp[i] == 3)
		{
			DuiZiCount++;
			cbCardIndexTemp[i] = 0;
		}
		if (cbCardIndexTemp[i] == 2 && (bJiang==0))
		{
			DanCount++;
			bJiang = 1;
			cbCardIndexTemp[i] = 0;
		}
	}

	for (BYTE i = 0; i < cbMaxIndex; i++)
	{
		if (cbCardIndexTemp[i] == 1)
		{
			if (bJiang==0)
			{
				if (JingNum)
				{
					JingNum--;
					ClearJing = true;
					DanCount++;
					if (IsZiMo)
					{
						ChiHuRight |= CHR_JING_DIAO;
						JingDiao = true;
						bJiang = 1;
						if ((SwitchToCardData(i) == aJingCardData || SwitchToCardData(i) == bJiangCardData))
						{
							ChiHuRight |= CHR_JING_HUANYUAN;
						}
					}
					
				}
				else
				{
					ChiHuRight = TempChiHuRight;
					return false;
				}
			}
			else
			{
				if (JingNum>1)
				{
					JingNum-=2;
					ClearJing = true;
					DuiZiCount++;
				}
				else
				{
					ChiHuRight = TempChiHuRight;
					return false;
				}
			}
		}
		else if (cbCardIndexTemp[i] == 2)
		{
			if (JingNum)
			{
				if (bJiang)
				{
					JingNum--;
					ClearJing = true;
					DuiZiCount++;
				}
			}
		}
	}

	if (JingNum==0 && !ClearJing)
	{
		ChiHuRight |= CHR_WU_JING;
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
		ChiHuRight = TempChiHuRight;
		return false;
	}
	return false;



	/*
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
	*/
}

//清一色牌
bool CGameLogic::IsQingYiSe(const BYTE cbCardIndex[MAX_INDEX], const tagWeaveItem WeaveItem[], const BYTE cbItemCount, BYTE aJingCardData, BYTE bJiangCardData)
{
	//胡牌判断
	BYTE cbCardColor = 0xFF;
	BYTE cbMaxIndex = MAX_INDEX;
	for (BYTE i = 0; i < cbMaxIndex; i++)
	{
		if (cbCardIndex[i] != 0)
		{
			//花色判断
			if (cbCardColor != 0xFF)
				return false;
			//设置花色
			cbCardColor = (SwitchToCardData(i)&MASK_COLOR);
			//设置索引
			i = (i / 9 + 1) * 9 - 1;

		}
	}
	//组合判断
	for (BYTE i = 0; i < cbItemCount; i++)
	{
		BYTE cbCenterCard = WeaveItem[i].cbCenterCard;
		if ((cbCenterCard&MASK_COLOR) != cbCardColor)	return false;
	}
	return true;
}

//字一色
bool CGameLogic::IsZiYiSe(const BYTE cbCardIndex[MAX_INDEX], const tagWeaveItem WeaveItem[], const BYTE cbItemCount, BYTE aJingCardData, BYTE bJiangCardData)
{
	//胡牌判断
	BYTE cbCardColor = 0xFF;
	BYTE cbMaxIndex = MAX_INDEX;

	BYTE  aJingIndex = SwitchToCardIndex(aJingCardData);
	BYTE  bJingIndex = SwitchToCardIndex(bJiangCardData);

	for (BYTE i = 0; i < cbMaxIndex; i++)
	{
		if (i == aJingIndex || i == bJingIndex)
			continue;

		if (cbCardIndex[i] != 0)
		{
			//花色判断
			if (cbCardColor != 0xFF)
				return false;
			//设置花色
			cbCardColor = (SwitchToCardData(i)&MASK_COLOR);
			if (cbCardColor != 0x30)return false;
			//设置索引
			i = (i / 9 + 1) * 9 - 1;

		}
	}
	//组合判断
	for (BYTE i = 0; i < cbItemCount; i++)
	{
		BYTE cbCenterCard = WeaveItem[i].cbCenterCard;
		if (cbCenterCard == aJingCardData || cbCenterCard == bJiangCardData)
			continue;
		if (cbCenterCard>0x30)
			continue;
		if ((cbCenterCard&MASK_COLOR) != cbCardColor)	return false;
	}
	return true;
}

//混一色
bool CGameLogic::IsHunYiSe(const BYTE cbCardIndex[MAX_INDEX], const tagWeaveItem WeaveItem[], const BYTE cbItemCount, BYTE aJingCardData, BYTE bJiangCardData)
{
	//胡牌判断
	BYTE cbCardColor = 0xFF;
	BYTE cbMaxIndex = 27;

	BYTE  aJingIndex = SwitchToCardIndex(aJingCardData);
	BYTE  bJingIndex = SwitchToCardIndex(bJiangCardData);

	for (BYTE i = 0; i < cbMaxIndex; i++)
	{
		if (i == aJingIndex || i == bJingIndex)
			continue;

		if (cbCardIndex[i] != 0)
		{
			//花色判断
			if (cbCardColor != 0xFF)
				return false;
			//设置花色
			cbCardColor = (SwitchToCardData(i)&MASK_COLOR);
			//设置索引
			i = (i / 9 + 1) * 9 - 1;

		}
	}
	//组合判断
	for (BYTE i = 0; i < cbItemCount; i++)
	{
		BYTE cbCenterCard = WeaveItem[i].cbCenterCard;
		if (cbCenterCard == aJingCardData || cbCenterCard == bJiangCardData)
			continue;
		if (cbCenterCard>0x30)
			continue;
		if ((cbCenterCard&MASK_COLOR) != cbCardColor)	return false;
	}
	return true;
}

//十三烂
bool CGameLogic::IsShiSanLan(const BYTE cbCardIndex[MAX_INDEX], const tagWeaveItem WeaveItem[], const BYTE cbItemCount, BYTE aJingCardData, BYTE bJiangCardData, BYTE TempCard)
{
	BYTE totalCards = 0;
	for (BYTE i = 0; i < MAX_INDEX; i++) 
	{
		totalCards += cbCardIndex[i];
	}
	if (totalCards != 14) return false;	//必须是十四章牌

	if (cbItemCount > 0)return false;


	int JingNum = cbCardIndex[SwitchToCardIndex(aJingCardData)] + cbCardIndex[SwitchToCardIndex(bJiangCardData)];
	int Temp = 0;
	BYTE cbCardIndexTemp[MAX_INDEX]{0};
	CopyMemory(cbCardIndexTemp, cbCardIndex, MAX_INDEX*sizeof(BYTE));
	if (TempCard == aJingCardData)
	{
		cbCardIndexTemp[SwitchToCardIndex(aJingCardData)] = 1;
		cbCardIndexTemp[SwitchToCardIndex(bJiangCardData)] = 0;
		JingNum--;
	}
	else if (TempCard == bJiangCardData)
	{
		cbCardIndexTemp[SwitchToCardIndex(aJingCardData)] = 0;
		cbCardIndexTemp[SwitchToCardIndex(bJiangCardData)] = 1;
		JingNum--;
	}
	else
	{
		cbCardIndexTemp[SwitchToCardIndex(aJingCardData)] = 0;
		cbCardIndexTemp[SwitchToCardIndex(bJiangCardData)] = 0;
	}


	/*
	for (BYTE i = 0; i < MAX_INDEX; i++)
	{
		if (cbCardIndex[i] > 1)return false;
		if ((i + 1) % 9 == 0)continue;
		if ((i + 2) % 9 == 0)continue;
		if (i < 27 && cbCardIndex[i] == 1 && (cbCardIndex[i + 1] > 0 || cbCardIndex[i + 2] > 0))
		{
			return false;
		}
	}
	if (cbCardIndex[7] > 0 && cbCardIndex[8] > 0)return false;
	if (cbCardIndex[16] > 0 && cbCardIndex[17] > 0)return false;
	if (cbCardIndex[25] > 0 && cbCardIndex[26] > 0)return false;
	*/

	for (BYTE i = 0; i < MAX_INDEX; i++)
	{
		if (cbCardIndexTemp[i] > 1)return false;
		if ((i + 1) % 9 == 0)continue;
		if ((i + 2) % 9 == 0)continue;
		if (i < 27 && cbCardIndexTemp[i] == 1 && (cbCardIndexTemp[i + 1] > 0 || cbCardIndexTemp[i + 2] > 0))
		{
			return false;
		}
	}

	if (cbCardIndexTemp[7] > 0 && cbCardIndexTemp[8] >	0)return false;
	if (cbCardIndexTemp[16] > 0 && cbCardIndexTemp[17] > 0)return false;
	if (cbCardIndexTemp[25] > 0 && cbCardIndexTemp[26] > 0)return false;

	return true;
}
//七星十三烂
bool CGameLogic::IsQiXingShiSanLan(const BYTE cbCardIndex[MAX_INDEX], const tagWeaveItem WeaveItem[], const BYTE cbItemCount, BYTE aJingCardData, BYTE bJiangCardData,BYTE TempCard)
{
	int ZiCount = 0;

	int JingNum = cbCardIndex[SwitchToCardIndex(aJingCardData)] + cbCardIndex[SwitchToCardIndex(bJiangCardData)];
	int Temp = 0;
	BYTE cbCardIndexTemp[MAX_INDEX]{0};
	CopyMemory(cbCardIndexTemp, cbCardIndex, MAX_INDEX*sizeof(BYTE));
	if (TempCard == aJingCardData)
	{
		cbCardIndexTemp[SwitchToCardIndex(aJingCardData)] = 1;
		cbCardIndexTemp[SwitchToCardIndex(bJiangCardData)] = 0;
		JingNum--;
	}
	else if (TempCard == bJiangCardData)
	{
		cbCardIndexTemp[SwitchToCardIndex(aJingCardData)] = 0;
		cbCardIndexTemp[SwitchToCardIndex(bJiangCardData)] = 1;
		JingNum--;
	}
	else
	{
		cbCardIndexTemp[SwitchToCardIndex(aJingCardData)] = 0;
		cbCardIndexTemp[SwitchToCardIndex(bJiangCardData)] = 0;
	}
	
	for (BYTE i = 27; i < MAX_INDEX; i++)
	{
		if (cbCardIndexTemp[i] >1) return false;
		if (cbCardIndexTemp[i] == 0)
		{
			if (JingNum > 0)
			{
				JingNum--;
				Temp++;
				continue;
			}
			else
			{
				return false;
			}
		}
		ZiCount += cbCardIndex[i];
	}
	if (ZiCount + Temp == 7)return true;
	return false;
}

//////////////////////////////////////////////////////////////////////////
//七小对牌
bool CGameLogic::IsDianPaoQiXiaoDui(const BYTE cbCardIndex[MAX_INDEX], const tagWeaveItem WeaveItem[], const BYTE cbWeaveCount)
{
	//组合判断
	if (cbWeaveCount != 0) return false;
	//计算单牌
	for (BYTE i = 0; i < MAX_INDEX; i++)
	{
		if (cbCardIndex[i] == 1 || cbCardIndex[i] == 3) return false;
	}
	return true;
}

//是否碰碰胡
bool CGameLogic::IsDianPaoPengPeng(const BYTE cbCardIndex[MAX_INDEX], const tagWeaveItem WeaveItem[], const BYTE cbItemCount)
{
	for (BYTE i = 0; i < cbItemCount; i++)
	{
		//if (WeaveItem[i].cbWeaveKind != WIK_PENG)
		if (WeaveItem[i].cbWeaveKind != WIK_PENG &&
			WeaveItem[i].cbWeaveKind != WIK_AN_GANG &&
			WeaveItem[i].cbWeaveKind != WIK_BU_GANG &&
			WeaveItem[i].cbWeaveKind != WIK_MING_GANG)
		{
			return false;
		}
	}
	BYTE cbMaxIndex = MAX_INDEX;
	BYTE cbCardCounts = GetCardCount(cbCardIndex);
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
bool CGameLogic::IsDianPaoQingYiSe(const BYTE cbCardIndex[MAX_INDEX], const tagWeaveItem WeaveItem[], const BYTE cbItemCount)
{
	//胡牌判断
	BYTE cbCardColor = 0xFF;
	BYTE cbMaxIndex = MAX_INDEX;
	for (BYTE i = 0; i < cbMaxIndex; i++)
	{
		if (cbCardIndex[i] != 0)
		{
			//花色判断
			if (cbCardColor != 0xFF)
				return false;
			//设置花色
			cbCardColor = (SwitchToCardData(i)&MASK_COLOR);
			//设置索引
			i = (i / 9 + 1) * 9 - 1;

		}
	}
	//组合判断
	for (BYTE i = 0; i < cbItemCount; i++)
	{
		BYTE cbCenterCard = WeaveItem[i].cbCenterCard;
		if ((cbCenterCard&MASK_COLOR) != cbCardColor)	return false;
	}
	return true;
}

//字一色
bool CGameLogic::IsDianPaoZiYiSe(const BYTE cbCardIndex[MAX_INDEX], const tagWeaveItem WeaveItem[], const BYTE cbItemCount)
{
	//胡牌判断
	BYTE cbCardColor = 0xFF;
	BYTE cbMaxIndex = MAX_INDEX;
	for (BYTE i = 0; i < cbMaxIndex; i++)
	{
		if (cbCardIndex[i] != 0)
		{
			//花色判断
			if (cbCardColor != 0xFF)
				return false;
			//设置花色
			cbCardColor = (SwitchToCardData(i)&MASK_COLOR);
			if (cbCardColor != 0x30)return false;
			//设置索引
			i = (i / 9 + 1) * 9 - 1;

		}
	}
	//组合判断
	for (BYTE i = 0; i < cbItemCount; i++)
	{
		BYTE cbCenterCard = WeaveItem[i].cbCenterCard;
		if ((cbCenterCard&MASK_COLOR) != cbCardColor)	return false;
	}
	return true;
}

//混一色
bool CGameLogic::IsDianPaoHunYiSe(const BYTE cbCardIndex[MAX_INDEX], const tagWeaveItem WeaveItem[], const BYTE cbItemCount)
{
	//胡牌判断
	BYTE cbCardColor = 0xFF;
	BYTE cbMaxIndex = 27;

	for (BYTE i = 0; i < cbMaxIndex; i++)
	{
		if (cbCardIndex[i] != 0)
		{
			//花色判断
			if (cbCardColor != 0xFF)
				return false;
			//设置花色
			cbCardColor = (SwitchToCardData(i)&MASK_COLOR);
			//设置索引
			i = (i / 9 + 1) * 9 - 1;

		}
	}
	//组合判断
	for (BYTE i = 0; i < cbItemCount; i++)
	{
		BYTE cbCenterCard = WeaveItem[i].cbCenterCard;
		if (cbCenterCard>0x30)
		{
			continue;
		}
		if ((cbCenterCard&MASK_COLOR) != cbCardColor)	return false;
	}
	return true;
}

//十三烂
bool CGameLogic::IsDianPaoShiSanLan(const BYTE cbCardIndex[MAX_INDEX], const tagWeaveItem WeaveItem[], const BYTE cbItemCount)
{
	BYTE totalCards = 0;
	for (BYTE i = 0; i < MAX_INDEX; i++)
	{
		totalCards += cbCardIndex[i];
	}
	if (totalCards != 14) return false;	//必须是十四章牌

	if (cbItemCount > 0)return false;
	for (BYTE i = 0; i < MAX_INDEX; i++)
	{
		if (cbCardIndex[i] > 1)return false;
		if ((i + 1) % 9 == 0)continue;
		if ((i + 2) % 9 == 0)continue;
		if (i < 27 && cbCardIndex[i] == 1 && (cbCardIndex[i + 1] > 0 || cbCardIndex[i + 2] > 0))
		{
			return false;
		}
	}
	if (cbCardIndex[7] > 0 && cbCardIndex[8] > 0)return false;
	if (cbCardIndex[16] > 0 && cbCardIndex[17] > 0)return false;
	if (cbCardIndex[25] > 0 && cbCardIndex[26] > 0)return false;
	return true;
}
//七星十三烂
bool CGameLogic::IsDianPaoQiXingShiSanLan(const BYTE cbCardIndex[MAX_INDEX], const tagWeaveItem WeaveItem[], const BYTE cbItemCount)
{
	int ZiCount = 0;

	for (BYTE i = 27; i < MAX_INDEX; i++)
	{
		if (cbCardIndex[i] != 1)return false;
		ZiCount += cbCardIndex[i];
	}
	if (ZiCount == 7)return true;
	return false;
}
//七星
bool CGameLogic::IsDianPaoQiXing(const BYTE cbCardIndex[MAX_INDEX], const tagWeaveItem WeaveItem[], const BYTE cbItemCount)
{
	int ZiCount = 0;
	for (BYTE i = 27; i < MAX_INDEX; i++)
	{
		if (cbCardIndex[i] > 0)
			ZiCount++;
	}
	//组合判断
	for (BYTE i = 0; i < cbItemCount; i++)
	{
		BYTE cbCenterCard = WeaveItem[i].cbCenterCard;
		if (cbCenterCard > 0x30)ZiCount++;
	}
	if (ZiCount == 7)return true;
	return false;
}

int CGameLogic::IsGUIYI(const BYTE cbCardIndex[MAX_INDEX], const tagWeaveItem WeaveItem[], const BYTE cbItemCount)
{
	int TempNum = 0;
	BYTE cbMaxIndex = MAX_INDEX;
	for (BYTE i = 0; i < cbMaxIndex; i++)
	{
		if (cbCardIndex[i] == 4)
		{
			TempNum++;
		}
	}

	for (BYTE i = 0; i < cbItemCount; i++)
	{
		if (WeaveItem[i].cbWeaveKind == WIK_PENG)
		{
			for (BYTE j = 0; j < cbMaxIndex; j++)
			{
				if (cbCardIndex[j] == 1 && SwitchToCardData(j)==WeaveItem[i].cbCenterCard)
				{
					TempNum++;
				}
			}
		}
	}

	return TempNum;
}

//////////////////////////////////////////////////////////////////////////