#ifndef __EFFECTLIST_HPP__
#define __EFFECTLIST_HPP__

#include "obj/character/attribute.hpp"
#include "effectbase.hpp"
#include "skill/skilldef.hpp"

class Character;
class EffectHpStore;
class EffectSpecialShield;
class EffectDoubleHurt;
class EffectBomb;
class EffectWudiProtect;
class EffectReboundHurt;
class EffectPose;
class EffectAbsorbHP;
class EffectOtherBuff;
class EffectAttrContainer;
class EffectAttrStore;
class EffectAbsorbHPBeenAttack;
class EffectBianshen;
class Role;

class EffectList
{
public:
	EffectList();
	~EffectList();
	
	void Init(Character *cha, int effect_buff_len, const char *effect_buff);
	void GetInitParam(char *effect_buff, int *effect_buff_len);

	void Effect(unsigned long interval, Character *chara, bool *die);
	void ReEffect();

	void Recalc();
	void ReCalcBaseAttr(CharIntAttrs &base_add, bool is_recalc);

	void Add(EffectBase *new_effect);

	void ClearFightEffect(int clear_reason, bool clear_skill_effect = true, bool clear_scene_skill_effect = true);
	void ClearAllDeBuffEffect();

	// 能否通过函数ClearAllDeBuffEffect来清除buff
	static bool CanClearByFuncClearAllDeBuffEffect(EffectBase *effect);

	bool HasSpecialStateDebuffEffect();

	EffectHpStore * GetEffectHpStore();
	EffectSpecialShield * GetEffectSpecialShield();
	EffectDoubleHurt * GetDoubleHurtEffect();
	EffectAbsorbHP * GetAbsortHPEffect();
	EffectAbsorbHPBeenAttack * GetAbsortHPBeenAttackEffect();
	EffectBianshen* GetBianshenEffect();

	bool IsInWudiProtect();
	int GetReboundHurtPercent();
	int GetRecoverPercentOnAtked();
	bool IsInvisibleCannotHurt();
	bool IsInvisibleButCanHurt();
	bool IsBianshenCannotHurt(short *bianshen_img = NULL);
	bool IsBianshenButCanHurt(short *bianshen_img = NULL);
	
	long long GetSpecialBuffMark() { return m_special_buff_mark; }
	bool HaveSpecialBuff(unsigned char special_effect_buff); 
	bool AddSpecialBuff(unsigned char special_effect_buff);
	bool RemoveSpecialBuff(unsigned char special_effect_buff);

	void SetBianshenAppearance(int bianshen_appearance) {m_bianshen_special_appearence = bianshen_appearance;}
	int GetBianshenAppearance(){return m_bianshen_special_appearence;}

	void ModifyGlobalCD(int *global_cd);

	float GetHurtIncPercent(Character *target);
	float GetHurtDecPercent(Character *target);
	float GetHurtDecFix(Character *target);
	float GetFixHurtPercent(Character *target);

	void OnEffectInfoReq(char effect_type, unsigned int effect_key, Role *role);

	void SendEffectList(Role *role = NULL);

	EffectBomb * FindBomb(unsigned char buff_type);
	EffectOtherBuff * FindOtherEffectBuff(int product_id);
	EffectAttrContainer * FindAttrContainerBuff(int product_id);
	EffectAttrStore * FindAttrStoreBuff(int product_id);
	EffectBase * FindEffectByType(char effect_type, unsigned char buff_type);
	EffectBase * FindEffect(char effect_type, unsigned char buff_type, ObjID deliverer, char product_method = EffectBase::PRODUCT_METHOD_SKILL, UInt16 product_id = 0);

	bool FindAndRemoveEffect(char effect_type, unsigned char buff_type, ObjID deliverer = INVALID_OBJ_ID, char product_method = EffectBase::PRODUCT_METHOD_SKILL, UInt16 product_id = 0);
	bool RemoveByKey(char effect_type, unsigned int effect_key);
	bool RandRemoveFightEffect();

	void OnHurtOther(Character *target, int skill_id, int injure);

	void SetEffectKey(EffectBase *effect);
	void SendEffectInfo(EffectBase *effect, short notify_reason, Role *role = NULL);
	void NotifyEffectRemove(unsigned int effect_key);

	static bool IsControlBuffType(unsigned char buff_type);

	short GetEffectModelSize();

private:
	void AddSkillEffect(EffectBase *new_effect, bool is_init = false);
	void AddEffectToTypeList(EffectBase *new_effect, char effect_type, bool is_init = false);
	void Replace(int exist_index, EffectBase *new_effect, bool is_init = false);
	void Merge(int exist_index, EffectBase *new_effect, bool is_init = false);

	void RemoveEffect(int effect_type, int i);

	unsigned int GenerateKey();
	int CalcExistMethod(EffectBase *curr_effect, EffectBase* new_effect);
	bool GetTypeInfo(char effect_type, int *start_index, int *max_count, int *count);

	void SendEffectInfo(char effect_type, unsigned int effect_key, short notify_reason, Role *role = NULL);

	int SerializeEffectInfo(char *buffer, EffectInfo *effect_info);

	void CheckCtrlEffectReduceTime(EffectBase *effect, bool *remove);

	bool IsValidSpecialBuffType(unsigned char buff_type);

	Character *m_character;
	
	static const int MAX_EFFECT_COUNT = 180;

	EffectBase* m_all_effect_list[MAX_EFFECT_COUNT];
	short m_type_count_list[EffectBase::EFFECT_TYPE_RESERVE + 1];

	unsigned long m_update_interval;
	
	long long m_special_buff_mark;

	int m_bianshen_special_appearence;

	unsigned int m_max_unique_key;

	bool m_first;

	unsigned int m_xuanyun_effect_reduce_end_time;				// 各种眩晕时长衰减的结束时间
	short m_xuanyun_effect_reduce_count;						// 各种眩晕衰减次数

	CharIntAttrs	m_attrs_add;								// 各属性加成数值
};

#endif

