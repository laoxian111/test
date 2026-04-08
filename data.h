#ifndef GAME_DATA_HEAD_FILE
#define GAME_DATA_HEAD_FILE
//////////////////////////////////////////////////////////////////////////

#pragma once
#include "Stdafx.h"

//////////////////////////////////////////////////////////////////////////
//麻将类型
#define	 JiuZhou_tuidaohu			0x01								//南城推倒胡
#define	 JiuZhou_guaisanjiao		0x02								//南城拐三角

//////////////////////////////////////////////////////////////////////////
//逻辑掩码

#define	MASK_COLOR					0xF0								//花色掩码
#define	MASK_VALUE					0x0F								//数值掩码

//////////////////////////////////////////////////////////////////////////
//动作定义

//动作标志


#define WIK_ESP						0x00000800								//特殊类型


#define WIK_NULL					0x00000000							//没有类型
#define WIK_LEFT					0x00000001								//左吃类型，不许用
#define WIK_CENTER				    0x00000002							    //中吃类型，不许用
#define WIK_RIGHT					0x00000004								//右吃类型
#define WIK_PENG					0x00000008							//碰牌类型
#define WIK_BU_GANG					0x00000010								//补杠
#define WIK_MING_GANG				0x00000020								//明杠
#define WIK_AN_GANG					0x00000040								//暗杠
#define WIK_CHI_HU					0x00000080								//吃胡类型（放炮）
#define WIK_ZI_MO					0x00000100								//自摸
#define WIK_QIANGGANGHU				0x00000200								//抢杠胡
#define WIK_GANGSHANGKAIHUA			0x00000400								//杠上开花
#define WIK_DUO_PAO					0x00000800								//一炮多响

//////////////////////////////////////////////////////////////////////////
//胡牌定义


//东乡玩法，胡牌牌型
#define CHR_PING_HU									0x0001					                    //平胡
#define CHR_XIAO_QI_DUI								0x0002										//小七对
#define CHR_DA_QI_DUI								0x0004										//大七对碰碰胡
#define CHR_SHISAN_LAN								0x0008										//十三烂
#define CHR_QIXING									0x0010										//七星
#define CHR_QING_YISE	 							0x0020                 						//清一色
#define CHR_ZI_YISE		 							0x0040										//字一色
#define CHR_HUN_YISE	 							0x0080										//混一色
#define CHR_ZHEN_HU 								0x0100										//真胡
#define CHR_JIA_HU	 								0x0200										//假胡
#define CHR_TIAN_HU	 								0x0400                            			//天胡
#define CHR_DI_HU									0x0800                             			//地胡
#define CHR_QIANG_GANG_HU							0x1000										//抢杠胡
#define CHR_GANGSHANG_KAIHUA						0x2000										//杠开
#define CHR_SHUANGANG_DIAO							0x4000										//双杠吊
#define CHR_JING_DIAO								0x8000										//精吊将
#define CHR_WU_JING									0x10000										//无精
#define CHR_JING_HUANYUAN							0x20000										//精还原
#define CHR_SIGUIYI									0x40000										//四归一
#define CHR_BAGUIYI									0x80000										//八归一
#define CHR_SHIERGUIYI								0x100000									//十二归一
//胡牌牌型
#define HU_TYPE_MASK (CHR_PING_HU | CHR_XIAO_QI_DUI | CHR_DA_QI_DUI | \
                     CHR_SHISAN_LAN | CHR_ZHEN_HU | CHR_JIA_HU | \
                     CHR_TIAN_HU | CHR_DI_HU)

//翻倍类型
#define MULTIPLIER_MASK (CHR_QIXING | CHR_QING_YISE | CHR_ZI_YISE | \
                        CHR_HUN_YISE | CHR_GANGSHANG_KAIHUA | \
                        CHR_SHUANGANG_DIAO | CHR_JING_DIAO | \
                        CHR_WU_JING | CHR_JING_HUANYUAN)

//玩法方式
#define CHK_BAO_TING					0x0001										//报听
#define CHK_DAI_FENG					0x0002										//带风
#define CHK_ZHI_MO					    0x0004										//自摸
#define CHK_FENG_HAO					0x0008										//推倒胡风耗子
#define CHK_SAN_REN						0x0010										//扣点点三人
#define CHK_YING_BA					    0x0020										//硬八张
#define CHK_GUA_FENG					0x0040									    //乱刮风
#define CHK_GUA_FENG_BAO				0x0080									    //包胡
#define CHK_YIN_QI_DUI					0x0100									    //硬八张七对
#define CHK_ZHUANG_FEN					0x0200									    //庄加一分//金调将
#define CHK_MENG_SAN					0x0400									    //闷三张
#define CHK_DUI							0x0800									    //堆
#define CHK_YISIQI					    0x1000									    //一四七
#define CHK_EWUBA						0x2000									    //二五八
#define CHK_SANLIUJIU				    0x4000									    //三六九
#define CHK_TWO_PLAYER				    0x8000									    //二人玩法

//////////////////////////////////////////////////////////////////////////
//胡牌牌型，血流
#define CHK_NULL					0x00										//非胡类型
#define CHK_CHI_HU					0x01										//胡类型
#define CHK_PENGPENG				0x02										//碰碰胡
#define CHK_QING_YI_SE				0x04										//清一色
#define CHK_GANG_HUA				0x08										//杠上开花
#define CHK_MEN_QIAN_QING			0x10										//门前清
#define CHK_QI_XIAO_DUI				0x20										//七小对
#define CHK_QIANG_GANG_HU			0x40										//抢杠胡

#define CHR_HUA_ZHU					0x02										//花猪
#define CHR_CHA_JIAO				0x01										//查叫

#define DIAN_PAO		0x01					//点炮
#define CHI_HU			0x02					//吃胡
#define ZI_MO			0x03					//自摸 
#define BEI_ZIMO		0x04					//被自摸
#define CHA_JIAO		0x05					//查叫
#define BEI_CHAJIAO		0x06					//被查叫
#define HUA_ZHU			0x07					//花猪
#define BEI_HUAZHU		0x08					//被花猪
#define GANG			0x09					//杠
#define BEI_GANG		0x0A					//被杠

#define ZI_PAI_COUNT	7

//玩法掩码 (跑得快)
#define GAME_COF_HEITAO				0x0001										// 11张首局先出黑桃6    15 16张出黑桃3
#define GAME_COF_HONGTAO			0x0002										//红桃10翻倍
#define GAME_COF_SANSHAO			0x0004										//三张可少带接完 
#define GAME_COF_SIDAIER			0x0008										//四带二 
#define GAME_COF_SIDAISAN			0x0010										//四带三
#define GAME_COF_ZHADANC			0x0020										//炸弹不可拆
#define GAME_COF_HONGTAOJIA_5		0x0040										//红桃10加5分
#define GAME_COF_YUPAI				0x0080										//显示剩余牌
#define GAME_COF_ZiDongTiShi		0x0100										//自动提示
#define GAME_COF_SANA			    0x0200										//3A算炸
#define GAME_COF_FEISHAO			0x0400										//飞机可少带牌接完

//斗地主（癞子玩法）
#define DOU_COF_RENSAN				0x0001										//任两个三为炸弹
#define DOU_COF_TONGSESAN			0x0002										//同色3为炸弹
#define DOU_COF_KEHUITI				0x0004										//可回踢
#define DOU_COF_SANDAIYI			0x0008										//三带一
#define DOU_COF_SANDAIERSHUANG		0x0010										//三带二双
#define DOU_COF_SANDAIERDAN			0x0020										//三带二单
#define DOU_COF_SIERBIJIAO			0x0040										//s双王四二必叫
#define DOU_COF_LUNZHUANG			0x0080										//轮庄

#pragma pack(1)
//类型子项
struct tagKindItem
{
	INT								cbWeaveKind;						//组合类型
	BYTE							cbCenterCard;						//中心扑克
	BYTE							cbCardIndex[3];						//扑克索引
	BYTE							cbValidIndex[3];					//实际扑克索引
};

//组合子项
struct tagWeaveItem
{
	INT								cbWeaveKind;						//组合类型
	BYTE							cbCenterCard;						//中心扑克
	BYTE							cbPublicCard;						//公开标志
	WORD							wProvideUser;						//供应用户
};

//杠牌结果
struct tagGangCardResult
{
	BYTE							cbCardCount;						//扑克数目
	BYTE							cbCardData[4];						//扑克数据
};

//分析子项
struct tagAnalyseItem 
{
	BYTE							cbCardEye;							//牌眼扑克
	INT								cbWeaveKind[4];						//组合类型
	BYTE							cbCenterCard[4];					//中心扑克
	BYTE                            cbCardData[4][4];                   //实际扑克
};



#pragma pack()

//////////////////////////////////////////////////////////////////////////

#define MASK_CHI_HU_RIGHT			0x0fffffff

/*
//	权位类。
//  注意，在操作仅位时最好只操作单个权位.例如
//  CChiHuRight chr;
//  chr |= (chr_zi_mo|chr_peng_peng)，这样结果是无定义的。
//  只能单个操作:
//  chr |= chr_zi_mo;
//  chr |= chr_peng_peng;
*/
//
//class CChiHuRight
//{
//	//静态变量
//private:
//	static bool						m_bInit;
//	static DWORD					m_dwRightMask[MAX_RIGHT_COUNT];
//
//	//权位变量
//private:
//	DWORD							m_dwRight[MAX_RIGHT_COUNT];
//
//public:
//	//构造函数
//	CChiHuRight();
//
//	//运算符重载
//public:
//	//赋值符
//	CChiHuRight & operator = (DWORD dwRight);
//
//	//与等于
//	CChiHuRight & operator &= (DWORD dwRight);
//	//或等于
//	CChiHuRight & operator |= (DWORD dwRight);
//
//	//与
//	CChiHuRight operator & (DWORD dwRight);
//	CChiHuRight operator & (DWORD dwRight) const;
//
//	//或
//	CChiHuRight operator | (DWORD dwRight);
//	CChiHuRight operator | (DWORD dwRight) const;
//
//	//功能函数
//public:
//	//是否权位为空
//	bool IsEmpty();
//
//	//设置权位为空
//	void SetEmpty();
//
//	//获取权位数值
//	BYTE GetRightData(DWORD dwRight[], BYTE cbMaxCount);
//
//	//设置权位数值
//	bool SetRightData(const DWORD dwRight[], BYTE cbRightCount);
//
//private:
//	//检查权位是否正确
//	bool IsValidRight(DWORD dwRight);
//};

//效验类型
enum enEstimatKind
{
	EstimatKind_OutCard,			//出牌效验
	EstimatKind_GangCard,			//杠牌效验
};

//杠牌得分
struct tagGangScore
{
	BYTE		cbGangCount;							//杠个数
	LONGLONG	lScore[MAX_WEAVE][GAME_PLAYER];			//每个杠得分
};

struct tagChihu
{
	BYTE action;        //点炮，吃胡，自摸，被自摸
	BYTE chr;			//胡的牌型，清一色，碰碰胡,一条龙，七小对
	BYTE Fanshu;		//翻数
	BYTE cbChihuCard;	//胡的牌值
	BYTE wProvideUser;	//关系
	int	 Score;			//胡牌分数
};
struct tagChiCard
{
	BYTE action;         //吃胡，自摸，一炮多向
	BYTE wProvideUser;	 //关系
	BYTE cbChihuCard;	 //胡的牌值
};
struct tagActionLast //当前时，最后一个动作吃胡，自摸，记录最后动作的人，code，card
{
	int	action;         //吃胡，自摸，一炮多向
	BYTE wProvideUser;	//关系
	BYTE cbChihuCard;	//胡的牌值
};
//////////////////////////////////////////////////////////////////////////

//数组说明
typedef CWHArray<tagAnalyseItem, tagAnalyseItem &> CAnalyseItemArray;
#endif